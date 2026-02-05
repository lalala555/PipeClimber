#include "MockMediaSource.h"
#include "USRError.h"
#include <memory.h>
#include "TcUnsTime.h"
#include "H264Helper.h"
#include "UnsOutputDebug.h"
#include <stdlib.h>

MockMediaSource::MockMediaSource(void)
    : m_pf(NULL)
    , m_nFileLen(0)
    , m_pszFileBuff(NULL)
    , m_nFileBuffSiz(0)
    , m_nDataLen(0)
    , m_nPos(0)
    , m_bParseSps(true)
{
}

MockMediaSource::~MockMediaSource(void)
{
}

void MockMediaSource::SetIPCameraInfo(const TsIPCameraInfo& ipcameraInfo)
{
    memcpy(&m_ipcameraInfo, &ipcameraInfo, sizeof(TsIPCameraInfo));
}

int MockMediaSource::ConnectIPC()
{
    //打开文件
    char szFile[64] = {0};
    sprintf(szFile, "%s.h264", m_ipcameraInfo.sIP);
    m_pf = fopen(szFile, "rb");
    if (NULL == m_pf)
        return USR_ERR_FILE_OPEN_FAILED;

    //获取文件大小
    fseek(m_pf, 0, SEEK_END);
    m_nFileLen = ftell(m_pf);
    fseek(m_pf, 0, SEEK_SET);

    //分配缓存
    if (m_nFileLen > m_nFileBuffSiz)
    {
        if (NULL != m_pszFileBuff)
            delete [] m_pszFileBuff;

        m_pszFileBuff = new unsigned char[m_nFileLen];
        m_nFileBuffSiz = m_nFileLen;
    }

    //读数据
    m_nDataLen = fread(m_pszFileBuff, 1, m_nFileLen, m_pf);
    m_nPos = 0;

    //关闭文件
    fclose(m_pf);
    m_pf = NULL;

    InitFrameHead();
    m_bParseSps = true;
    return USR_SUCCESS;
}

int MockMediaSource::DisconnectIPC()
{
    if (m_pf)
    {
        fclose(m_pf);
        m_pf = NULL;
    }
    return USR_SUCCESS;
}

void MockMediaSource::InitFrameHead()
{
    //1_1080P_25_1s
    int nChannel = 0;
    char szResolution[8] = { 0 };
    int nFrameRate = 0;
    int nIFrameInterval = 0;
    sscanf(m_ipcameraInfo.sIP, "%d_%[^_]_%d_%ds", &nChannel, szResolution, &nFrameRate, &nIFrameInterval);

    m_nIFrameInterval = nIFrameInterval * 1000;
    m_nFrameInterval = 1000 / nFrameRate;

    unsOutputDebug("%s/%d Resolution:%s FrameRate:%d FrameInterval:%u IFrame:%u\n", m_MediaSourceID.sRobotID, m_MediaSourceID.nChannelID,
                   szResolution, nFrameRate, m_nFrameInterval, m_nIFrameInterval);

    TsMediaFrameHead* pFrameHead = &(m_MediaFrame.tsMediaFrameHead);
    strcpy(pFrameHead->sDeviceID, m_MediaSourceID.sRobotID);	//设备ID
    pFrameHead->nChannelID = m_MediaSourceID.nChannelID;					//视频通道号
    pFrameHead->nStreamID = m_MediaSourceID.nStreamID;					//流编号

    pFrameHead->nStreamType = ENM_STREAM_TYPE_VIDEO;				//流类型，TeStreamType
    pFrameHead->nEncoderType = ENM_ENCODER_TYPE_H264;				//编码格式,TeEncoderType
    pFrameHead->nSequenceId = 0;				//数据帧序号
    pFrameHead->nFrameType = ENM_FRAME_TYPE_P;					//数据帧类型,TeFrameType
    pFrameHead->nFrameRate = nFrameRate;					//帧率
    pFrameHead->nBitRate = 0;					//当前码率　
    pFrameHead->nImageWidth = 1920;				//视频宽度
    pFrameHead->nImageHeight = 1080;				//视频高度
    if (0 == strcmp("D1", szResolution))
    {
        pFrameHead->nImageWidth = 704;				//视频宽度
        pFrameHead->nImageHeight = 480;				//视频高度
    }

    pFrameHead->nVideoFormat = 0;				//当前视频制式,TeVideoFormat
    pFrameHead->nTimestamp = 0;					//数据采集时间戳，单位为毫秒
    pFrameHead->nDataLength = 0;				//数据有效长度
}

int MockMediaSource::ReadMediaData()
{
    INT64 nBeginTime = TcUnsTime::GetMilliseconds();
    int nRet = Read(false, 40);
    if (nRet != USR_SUCCESS)
    {
        if (USR_ERR_NETWORKIO_RECV_TIMEOUT != nRet)
            return nRet;
        return USR_SUCCESS;
    }

    TsMediaFrameHead* pHead = &(m_MediaFrame.tsMediaFrameHead);
    if (ENM_FRAME_TYPE_I == pHead->nFrameType)
    {
        if (0 == pHead->nTimestamp)
            pHead->nTimestamp = TcUnsTime::GetMilliseconds();
        else
            pHead->nTimestamp = m_nLastIFrameTimestamp + m_nIFrameInterval;

        m_nLastIFrameTimestamp = pHead->nTimestamp;
    }
    else
        pHead->nTimestamp += m_nFrameInterval;


    //pHead->nTimestamp = m_TimestampCorrect.calculateTimestamp(pHead->nFrameRate, pHead->nTimestamp);
    ConsumerMediaFrame(&m_MediaFrame);

    INT64 nEndTime = TcUnsTime::GetMilliseconds();

    unsigned long uWaitTime = m_nFrameInterval - nEndTime + nBeginTime;
    if (uWaitTime > m_nFrameInterval)
        uWaitTime = m_nFrameInterval;
    TcUnsTime::Wait(uWaitTime);

    return USR_SUCCESS;
}

int MockMediaSource::Read(bool useEpoll, int timeout)
{
    TsMediaFrameHead* pFrameHead = &(m_MediaFrame.tsMediaFrameHead);
    m_MediaFrame.pszData = NULL;
    pFrameHead->nDataLength = 0;

    char head[4] = {0x00, 0x00, 0x00, 0x01};

    unsigned char* pSps = NULL;
    bool bSps = false;
    unsigned int nSpsLen = 0;

    bool bWaitEnd = false;
    for (int i = m_nPos; i < m_nFileLen; ++i)
    {
        if (i == m_nFileLen - 1 && bWaitEnd)
        {
            pFrameHead->nDataLength = i - m_nPos + 1;
            m_nPos = 0;
            bWaitEnd = false;
            break;
        }

        if (0 != memcmp(head, &m_pszFileBuff[i], 4))
            continue;

        if (bWaitEnd)
        {
            pFrameHead->nDataLength = i - m_nPos + 1;
            m_nPos = i;
            bWaitEnd = false;
            break;
        }

        if (NULL == m_MediaFrame.pszData)
            m_MediaFrame.pszData = (char*)&m_pszFileBuff[i];

        char ch = m_pszFileBuff[i + 4];
        if (0x67 == ch || 0x68 == ch || 0x6 == ch || 0x65 == ch)
        {
            if (0x67 == ch)
            {
                pSps = &m_pszFileBuff[i + 4];
                bSps = true;
                i += 4;
                continue;
            }
            if (bSps && m_bParseSps)
            {
                nSpsLen = &m_pszFileBuff[i] - pSps;
                uint width = 0, height = 0, fps = 0;
                bool bRet = h264_decode_sps(pSps, nSpsLen, width, height, fps);
                m_bParseSps = false;
                pFrameHead->nImageWidth = width;
                pFrameHead->nImageHeight = height;
                if (fps > 0)
                    pFrameHead->nFrameRate = fps;
            }

            pFrameHead->nFrameType = ENM_FRAME_TYPE_I;

            if (0x65 == ch)
                bWaitEnd = true;
        }
        else
        {
            pFrameHead->nFrameType = ENM_FRAME_TYPE_P;
            bWaitEnd = true;
        }
    }

    return USR_SUCCESS;
}

