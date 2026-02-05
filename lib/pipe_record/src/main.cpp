// NamePipeServer.cpp : 定义控制台应用程序的入口点。
//

#include "windows.h"
#include "YuvToH264ToMp4.h"
#include "UnsIconv.h"
#include "BaseLogger.h"
#include "UnsOutputDebug.h"
#include "USRError.h"
#include "RecordXML.h"
#include "main.h"

using namespace std;

char ch = BaseLogger::SetEnableConsole(1);

void main(int argc, char* argv[])
{
    do
    {
        for (int i = 0; i < argc; ++i)
            cout << "param" << i << ": " << argv[i] << " len:" << strlen(argv[i]) << endl;

        //初始化参数
        int nPos = 1;
        int nSpaceLen = strlen(CHAR_SPACE);
        const char* pipeName = argv[nPos++];
        std::string recFileSrc = argv[nPos];
        SpaceSwitch(recFileSrc, SPACE_REPLACE, CHAR_SPACE);
        int nFileLen = recFileSrc.length();
        char szFileUtf8[1024] = { 0 };
        UnsIconv::GB2312ToUTF8(recFileSrc.c_str(), szFileUtf8);

        char* recFile = szFileUtf8;
        //视频分辨率默认为1080p
        int nHeight = 1080;
        int nWidth = 1920;

        DWORD nOutBufferSize = nWidth * nHeight * 1.5 * 20;
        DWORD nInBufferSize = nOutBufferSize;

        //创建命名管道
        HANDLE hPipe = CreateNamedPipe(pipeName, PIPE_ACCESS_DUPLEX, PIPE_TYPE_BYTE | PIPE_READMODE_BYTE, 1, nOutBufferSize, nInBufferSize, 1000, NULL);
        if (hPipe == INVALID_HANDLE_VALUE)
        {
            LogFileDebug("recordPipe.log", "Create pipe{%s} failed:%d, %s\n", pipeName, GetLastError(), recFile);
            cout << "创建命名管道失败！" << endl;
            CloseHandle(hPipe);
            break;
        }
        cout << "创建命名管道成功" << endl;
        LogFileDebug("recordPipe.log", "Create pipe{%s} success, %s\n", pipeName, recFile);

        /*
        ConnectNamedPipe()方法的注释说明
        If a client connects before the function is called, the function returns zero and GetLastError returns ERROR_PIPE_CONNECTED. This can happen if a client connects in the interval between the call to CreateNamedPipe and the call to ConnectNamedPipe. In this situation, there is a good connection between client and server, even though the function returns zero.
        */
        if (ConnectNamedPipe(hPipe, NULL) == FALSE)
        {
            DWORD err = GetLastError();
            if (ERROR_PIPE_CONNECTED != err)
            {
                LogFileDebug("recordPipe.log", "Client connected failed:%d\n", err);
                cout << "与客户机连接失败！" << endl;
                CloseHandle(hPipe);
                break;
            }
            LogFileDebug("recordPipe.log", "Client connected ahead, %d\n", err);
        }
        cout << "与客户机连接成功！" << endl;
        LogFileDebug("recordPipe.log", "Client connected success\n");

        //数据接收
        bool bReadPacketHead = true;
        PipePacketHead packetHead;
        memset(&packetHead, 0, PACKET_HEAD_LEN);

        int yuvBuffSize = nWidth * nHeight * 2; //YUV420 只需要 * 1.5的空间
        char* yuvBuff = new char[yuvBuffSize];


        char* buffer = NULL;
        int bufferSize = 0;
        DWORD ReadNum = 0;
        YuvToH264ToMp4 objYuvToH264ToMp4;
        QsvCodec m_Qsv;
        RecordXML m_RecordCfg;
        m_RecordCfg.LoadFile("./RecordConfig.xml");
        m_RecordCfg.GetFrameRate(nConfigRate);
        while (1)
        {
            if (NULL == buffer)
            {
                if (bReadPacketHead)
                {
                    buffer = (char*)&packetHead;
                    bufferSize = PACKET_HEAD_LEN;
                }
                else
                {
                    if (NULL == yuvBuff)
                        yuvBuff = new char[yuvBuffSize];

                    if (packetHead.nPayloadLen > yuvBuffSize)
                    {
                        cout << "数据长度错误" << endl;
                        LogFileDebug("recordPipe.log", "PayloadLen:%d more than the max expected Len:%d\n", packetHead.nPayloadLen, yuvBuffSize);
                        break;
                    }
                    buffer = yuvBuff;
                    bufferSize = packetHead.nPayloadLen;
                }
            }
            if (0 == bufferSize)
            {
                /*if (nLastFramerate != packetHead.nFrameRate)
                {
                    nLastFramerate = packetHead.nFrameRate;
                    nSameRatecnt = 1;
                }
                if (nSameRatecnt > 0)
                    nSameRatecnt++;*/
                if (0 == nConfigRate)
                    AdaptiveFrameRate(packetHead.nFrameRate);
                else
                    nAdapterRate = nConfigRate;

                if (bReadPacketHead)
                {
                    //cout << "PipePacketHead type:" << packetHead.nType << " payloadLen:" << packetHead.nPayloadLen << endl;
                    bReadPacketHead = false;
                    buffer = NULL;
                    continue;
                }

                if (DATA_FRAME == packetHead.nType)
                {
                    //TODO: 初始化编码器
                    int nRet;
                    AVFrame* pFrame = (AVFrame*)yuvBuff;
                    if (10 > nAdapterRate || 30 < nAdapterRate)
                        nAdapterRate = 25;
                    m_RecordCfg.GetEncordType(nEncodeType);
                    nRet = m_RecordCfg.GetEnableQSV(bQSVflag);
                    if (bQSVflag)
                        nRet = m_Qsv.InitQsvCodec(pFrame, recFile, nAdapterRate, nEncodeType);
                    else
                        nRet = objYuvToH264ToMp4.init(pFrame, recFile, nAdapterRate, nEncodeType);
                    LogFileDebug("recordPipe.log", "Start Record, init Mp4:%d\n", nRet);
                    cout << "initcodec:" << nRet << endl;
                    if ( USR_SUCCESS != nRet)
                        break;
                }
                else if (DATA_YUV == packetHead.nType)
                {
                    //TODO:录像
                    if (nSameRatecnt > 10)
                    {
                        nSameRatecnt = 0;
                        nAdapterRate = FindFramerate(packetHead.nFrameRate);
                        if (bQSVflag)
                            m_Qsv.ChangeFramerate(nAdapterRate);
                        else
                            objYuvToH264ToMp4.ChangeFramerate(nAdapterRate);
                        //continue;
                    }
                    if (bQSVflag)
                        m_Qsv.EnecodeData(yuvBuff);
                    else
                        objYuvToH264ToMp4.WriteFrame(yuvBuff);
                }
                else
                {
                    LogFileDebug("recordPipe.log", "Stop Record\n");
                    nSameRatecnt = 0;
                    cout << "结束录像" << endl;
                    break;
                    //TODO:结束录像
                }
                buffer = NULL;
                bReadPacketHead = true;
            }
            else
            {
                if (ReadFile(hPipe, buffer, bufferSize, &ReadNum, NULL) == FALSE)
                {
                    LogFileDebug("recordPipe.log", "read failed:%d\n", GetLastError());
                    cout << "读取数据失败！" << endl;
                    break;
                }
                buffer += ReadNum;
                bufferSize -= ReadNum;
                //cout << "ReadFile:" << ReadNum << endl;
                if (bufferSize > 0)
                    continue;
            }
        }
        //TODO:结束录像
        if (bQSVflag)
            m_Qsv.CloseQsvCodec();
        else
            objYuvToH264ToMp4.CloseMp4();
        nEncodeType = 0;
        nSameRatecnt = 0;
        m_nLastTdiff = 0;
        nAdapterRate = 0;
        bQSVflag = false;
        CloseHandle(hPipe);
        cout << "关闭管道！" << endl;
        LogFileDebug("recordPipe.log", "close recordPipe\n");
    }
    while (0);
    //system("pause");
}

void SpaceSwitch(std::string &dststr, const char* oldstr, const char* newstr)
{
    int len = strlen(oldstr);
    do
    {
        int nPos = dststr.find_first_of(oldstr);
        if (std::string::npos == nPos)
            break;

        dststr.replace(nPos, len, newstr);
    }
    while (1);
}

int AdaptiveFrameRate(int stampdiff)
{
    if (0 >= stampdiff)
        return -1;

    if (0 == nAdapterRate)
    {
        nAdapterRate = FindFramerate(stampdiff);
        return 0;
    }
    if (0 == m_nLastTdiff)
    {
        m_nLastTdiff = stampdiff;
        return 0;
    }
    int nDiffDelta = abs(stampdiff - m_nLastTdiff);
    if (3 >= nDiffDelta)
    {
        if (nSameRatecnt > 0)
            nSameRatecnt++;
    }
    else
    {
        LogFileDebug("recordPipe.log", "The frame rate changes stampdiff: %d, nSameRatecnt: %d\n", stampdiff, nSameRatecnt);
        nSameRatecnt = 1;
    }
    m_nLastTdiff = stampdiff;
    return 0;
}

int FindFramerate(int diff)
{
    int DefFrameRate = 25;
    if (diff >= 90 && diff <= 110)
        DefFrameRate = 10;
    else if (diff >= 89 && diff <= 89)
        DefFrameRate = 11;
    else if (diff >= 80 && diff <= 88)
        DefFrameRate = 12;
    else if (diff >= 75 && diff <= 78)
        DefFrameRate = 13;
    else if (diff >= 70 && diff <= 72)
        DefFrameRate = 14;
    else if (diff >= 65 && diff <= 67)
        DefFrameRate = 15;
    else if (diff >= 61 && diff <= 64)
        DefFrameRate = 16;
    else if (diff >= 57 && diff <= 60)
        DefFrameRate = 17;
    else if (diff >= 54 && diff <= 56)
        DefFrameRate = 18;
    else if (diff >= 52 && diff <= 53)
        DefFrameRate = 19;
    else if (diff >= 49 && diff <= 51)
        DefFrameRate = 20;
    else if (diff >= 47 && diff <= 48)
        DefFrameRate = 21;
    else if (diff >= 45 && diff <= 46)
        DefFrameRate = 22;
    else if (diff >= 43 && diff <= 44)
        DefFrameRate = 23;
    else if (diff >= 41 && diff <= 42)
        DefFrameRate = 24;
    else if (diff >= 39 && diff <= 40)
        DefFrameRate = 25;
    else if (diff == 38)
        DefFrameRate = 26;
    else if (diff == 37)
        DefFrameRate = 27;
    else if (diff >= 35 && diff <= 36)
        DefFrameRate = 28;
    else if (diff == 34)
        DefFrameRate = 29;
    else if (diff >= 32 && diff <= 33)
        DefFrameRate = 30;

    LogFileDebug("recordPipe.log", "%s %d DefFrameRate: %d diff: %d\n", __FUNCTION__, __LINE__, DefFrameRate, diff);
    return DefFrameRate;
}