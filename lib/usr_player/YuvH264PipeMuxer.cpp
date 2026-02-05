#include "YuvH264PipeMuxer.h"
extern "C" {
#include "libavformat/avformat.h"
#include "libavutil/opt.h"
#include "libavutil/imgutils.h"
#include "libavutil/error.h"
#include "libavutil/hwcontext.h"
#include "libavutil/mem.h"
}
#include "UnsOutputDebug.h"
#include "USRError.h"
#include "TcUnsTime.h"
#include "iconv.h"
#include "BaseLogger.h"
#include "UnsSerializationTool.h"

YuvH264PipeMuxer::YuvH264PipeMuxer(void)
    : TcUnsThread("YuvH264PipeMuxer")
{
    m_nRecordFlag = 0;
    UNS_ZERO(m_szRecordFile);
    m_nFrameRate = 0;
}

YuvH264PipeMuxer::~YuvH264PipeMuxer(void)
{
    if (m_nPictureSize > 0)
    {
        delete [] m_szPictureBuf;
        m_nPictureSize = 0;
    }
}

void YuvH264PipeMuxer::SetRecordFlag(int recordFlag)
{
    m_nRecordFlag = recordFlag;
}
int YuvH264PipeMuxer::GetRecordFlag()
{
    return m_nRecordFlag;
}

void YuvH264PipeMuxer::SetRecordFile(const char* recordFile)
{
    strcpy(m_szRecordFile, recordFile);
}
const char* YuvH264PipeMuxer::GetRecordFile()
{
    return m_szRecordFile;
}

void YuvH264PipeMuxer::SetCBRecordStatus(funcCBRecordStatus cbFunc, ulong dwUser)
{
    m_cbRecordStatus = cbFunc;
    m_dwUser = dwUser;
}

int YuvH264PipeMuxer::StartRecordPipe()
{
    int nRet = m_recorPipeClient.StartRecordPipeServer(m_szRecordFile);
    if ( USR_SUCCESS != nRet)
    {
        //LogFileDebug("record.log", "[%p] ConnectToRecordPipeServer failed:%d\n", this, nRet);
        return nRet;
    }

    //在此处连接管道，录像会卡顿
    //int nTryCnt = 0;
    //INT64 beginTime = TcUnsTime::GetMilliseconds();
    //do
    //{
    //    if (nTryCnt++ > 20)
    //        break;

    //    nRet = m_recorPipeClient.ConnectToRecordPipeServer();
    //    if (USR_SUCCESS != nRet)
    //    {
    //    	TcUnsTime::Wait(100);
    //        continue;
    //    }
    //    break;
    //}
    //while (1);

    //INT64 endTime = TcUnsTime::GetMilliseconds();
    //unsOutputDebug("%s %d waste:%lld nRet:%d\n", __FUNCTION__, __LINE__, endTime - beginTime, nRet);

    //if (USR_SUCCESS != nRet)
    //    LogFileDebug("record.log", "[%p] ConnectToRecordPipeServer failed:%d\n", this, nRet);

    return USR_SUCCESS;
}

int YuvH264PipeMuxer::init(AVFrame* frameYUV, int framerate)
{
    if (0 >= framerate)
        return -1;
    m_nFrameRate = framerate;

    if (TcUnsThread::IsRunning())
        return USR_ERR_SYS_SERVER_BUSY;

    memcpy(&m_frameYUV, frameYUV, sizeof(AVFrame));
    m_nFrameDataLen = frameYUV->width * frameYUV->height * 1.5;
    int nNum = 40;
    int nMallocSize = m_nFrameDataLen * nNum;
    if (m_nPictureSize < nMallocSize)
    {
        if (0 != m_nPictureSize)
            delete[] m_szPictureBuf;

        m_szPictureBuf = new uchar[nMallocSize];
        m_nPictureSize = nMallocSize;

        for (int i = 0; i < nNum; ++i)
            m_wBuffQueue.push(m_szPictureBuf + m_nFrameDataLen * i);
    }

    m_bMuxing = true;
    m_bSendFrame = true;
    m_nWCnt = 0;
    m_nRSeq = 0;
    m_nRecordStatus = 0;
    m_nRecordBlankCnt = 0;
    m_bDropFrame = false;
    TcUnsThread::Start();
    LogFileDebug("record.log", "YuvH264Muxing[%p] Start\n", this);

    return USR_SUCCESS;
}

void YuvH264PipeMuxer::WriteFrame(AVFrame* frameYUV)
{
    m_nWCnt++;
    uint8_t* pBuff = NULL;
    {
        LOCK_UNSMUTEX(m_mutex);
        if (m_wBuffQueue.empty())
        {
            if (!m_bDropFrame)
            {
                LogFileDebug("record.log", "[%p] Record muxer drop frame seq:%lld, wBuff:%d rBuff:%d begin\n", this, m_nWCnt, m_wBuffQueue.size(), m_rBuffQueue.size());
                m_bDropFrame = true;
            }
            return;
        }
        pBuff = m_wBuffQueue.front();
        m_wBuffQueue.pop();
    }

    int YLen = m_frameYUV.width * m_frameYUV.height;
    int ULen = m_frameYUV.width * m_frameYUV.height / 4;
    int VLen = m_frameYUV.width * m_frameYUV.height / 4;

    memcpy(pBuff, frameYUV->data[0], YLen);
    memcpy(pBuff + YLen, frameYUV->data[1], VLen);
    memcpy(pBuff + YLen + ULen, frameYUV->data[2], ULen);
    if (m_bDropFrame)
    {
        LogFileDebug("record.log", "[%p] Record muxer drop frame seq:%lld, wBuff:%d rBuff:%d end\n", this, m_nWCnt, m_wBuffQueue.size(), m_rBuffQueue.size());
        m_bDropFrame = false;
    }

    {
        LOCK_UNSMUTEX(m_mutex);
        m_rBuffQueue.push(pBuff);
    }
}

void YuvH264PipeMuxer::CloseMp4()
{
    m_bMuxing = false;
}

bool YuvH264PipeMuxer::BeforeThreadStart()
{
    m_nPipeWaitCnt = 0;
    //LogFileDebug("record.log", "[%p] Record ready, %s\n", this, m_szRecordFile);
    return true;
}
bool YuvH264PipeMuxer::AfterThreadStop()
{
    //LogFileDebug("record.log", "[%p] Record stop\n", this);
    return true;
}

int YuvH264PipeMuxer::Thread()
{
    //连接管道
    if (m_bSendFrame)
    {
        TcUnsTime::Wait(100);

        //连接管道
        int nRet = m_recorPipeClient.ConnectToRecordPipeServer();
        if (USR_SUCCESS != nRet)
        {
            bool bRunning = m_recorPipeClient.IsProcessRunning();
            if (!bRunning)
            {
                m_nRecordFlag = 0;
                NotifyRecordStatus(USR_ERR_RECORD_FAILED, __FUNCTION__, __LINE__);
                LogFileDebug("record.log", "[%p] ConnectToRecordPipeServer failed:%d, Running:%d\n", this, nRet, bRunning);
                return USR_ERR_RECORD_FAILED;
            }
            if (++m_nPipeWaitCnt > 10)
            {
                m_recorPipeClient.DisconnectRecordPipeServer();
                m_recorPipeClient.StopRecordPipeServer();
                m_nRecordFlag = 0;
                NotifyRecordStatus(USR_ERR_RECORD_FAILED, __FUNCTION__, __LINE__);
                return USR_ERR_RECORD_FAILED;
            }

            return USR_SUCCESS;
        }
        LogFileDebug("record.log", "[%p] ConnectToRecordPipeServer success, try:%d\n", this, nRet, ++m_nPipeWaitCnt);

        //发送AVFrame基本信息
        nRet = m_recorPipeClient.SendDataToPipeServer(RecordPipeClient::DATA_FRAME, (const char*)&m_frameYUV, sizeof(AVFrame), m_nFrameRate);
        if ( USR_SUCCESS != nRet)
        {
            m_nRecordFlag = 0;
            NotifyRecordStatus(USR_ERR_RECORD_FAILED, __FUNCTION__, __LINE__);
            return nRet;
        }

        LogFileDebug("record.log", "[%p] Send AVFrame success\n", this);
        m_bSendFrame = false;
    }

    int nRet = USR_SUCCESS;
    if (m_bMuxing)
    {
        //发送录像数据
        nRet = Muxing();
        if (USR_ERR_SYS_NOT_READY == nRet)
        {
            TcUnsTime::Wait(40);
            nRet = USR_SUCCESS;
        }
    }
    else
    {
        //结束录像
        nRet = MuxingEnd();
    }

    if ( USR_SUCCESS != nRet)
        return nRet;
    return nRet;
}

int YuvH264PipeMuxer::Muxing()
{
    uint8_t* pBuff = NULL;
    {
        LOCK_UNSMUTEX(m_mutex);
        int rBuffSize = m_rBuffQueue.size();
        if (0 == rBuffSize)
        {
            if (2 != m_nRecordFlag && m_nRecordBlankCnt++ > 600)
                NotifyRecordStatus(USR_ERR_RECORD_AT_BLANK_SPACE, __FUNCTION__, __LINE__);
            return USR_ERR_SYS_NOT_READY;
        }

        pBuff = m_rBuffQueue.front();
        m_rBuffQueue.pop();
        m_nRSeq++;
        if (0 != m_nRecordBlankCnt)
            m_nRecordBlankCnt = 0;
    }
    int nRet = m_recorPipeClient.SendDataToPipeServer(RecordPipeClient::DATA_YUV, (const char*)pBuff, m_nFrameDataLen, m_nFrameRate);
    if ( USR_SUCCESS != nRet)
    {
        m_nRecordFlag = 0;
        NotifyRecordStatus(USR_ERR_RECORD_FAILED, __FUNCTION__, __LINE__);
        return nRet;
    }

    NotifyRecordStatus(USR_ERR_RECORD_BEGIN, __FUNCTION__, __LINE__);
    LOCK_UNSMUTEX(m_mutex);
    m_wBuffQueue.push(pBuff);

    return USR_SUCCESS;
}

int YuvH264PipeMuxer::MuxingEnd()
{
    //发送剩余数据
    int nRet = Muxing();
    if ( USR_SUCCESS == nRet)
        return USR_SUCCESS;

    //TODO:SendEnd
    m_recorPipeClient.SendDataToPipeServer(RecordPipeClient::DATA_END, NULL, 0, m_nFrameRate);

    //CheckProgress is Running
    NotifyRecordStatus(USR_ERR_RECORD_STOP, __FUNCTION__, __LINE__);
    m_nRecordFlag = 0;
    return USR_ERR_THREAD_STOP;
}

void YuvH264PipeMuxer::NotifyRecordStatus(int status, const char* func, int line)
{
    if (NULL == m_cbRecordStatus)
        return;

    if (status == m_nRecordStatus)
        return;

    m_cbRecordStatus(status, m_dwUser);
    m_nRecordStatus = status;
    LogFileDebug("record.log", "[%p] NotifyRecordStatus:%s %s() line:%d\n", this, UnsStringError(status), func, line);
}