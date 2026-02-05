#include "IMediaSource.h"
#include "USRError.h"
#include <memory.h>
#include <stdio.h>
#include "TcUnsTime.h"
#include "BaseLogger.h"
#include "IMediaConsumer.h"
#include "IRobotMediaSource.h"

IMediaSource::IMediaSource()
    : TcUnsThread("MediaSource")
    , m_Status(ENM_MEDIA_SOURCES_STATUS_IDLE)
    , m_nCheckFrameTimestamp(0)
    , m_nConsumerEmptyTime(0)
    , m_nCheckTime(0)
    , m_bFirstFrame(true)
    , m_nLastFrameTimestamp(0)
    , m_bLogConnectFailed(true)
      //,m_nLastIFrameInterval(0)
      //,m_nRealIFrameInterval(0)
    , m_nConnectIntervalMsec(1000)
    , m_nMediaSensitivity(10)
    , m_nCheckInterval(250)
    , m_nLastStatus(USR_ERR_MEDIA_NO_DATA)
    , m_bStreamKeepingFlag(true)
    , m_bTalkback(false)
    , m_nTalkbackConsumerID(0)
    , m_bEnableRtmp(false)
    , m_bCloseing(false)
    , m_nCloseConsumerID(0)
{
    m_MediaConsumerVec.reserve(MAX_CONSUMER_NUM);
}

IMediaSource::~IMediaSource(void)
{
}

TeMediaSourceStatus IMediaSource::GetStatus()const
{
    return m_Status;
}


void IMediaSource::SetRobotMediaSource(IRobotMediaSource* robotMediaSource)
{
    m_robotMediaSource = robotMediaSource;
}

void IMediaSource::SetMediaSourceID(const TsMediaSourceID& mediaSourceID)
{
    memcpy(&m_MediaSourceID, &mediaSourceID, sizeof(m_MediaSourceID));

    //更新线程名称
    char szThreadName[64] = {0};
    sprintf(szThreadName, "%s/%d/%d", m_MediaSourceID.sRobotID, m_MediaSourceID.nChannelID, m_MediaSourceID.nStreamID);
    TcUnsThread::SetThreadName(szThreadName);
}

const TsMediaSourceID& IMediaSource::GetMediaSourceID()const
{
    return m_MediaSourceID;
}

void IMediaSource::SetMediaSensitivity(ushort sencond)
{
    m_nMediaSensitivity = sencond;
    m_nCheckInterval = m_nMediaSensitivity * 1000 / 40 / 2;
}

void IMediaSource::SetStreamKeeping(bool keepingFlag)
{
    m_bStreamKeepingFlag = keepingFlag;
}

void IMediaSource::EnableRtmp()
{
    m_bEnableRtmp = true;
}

int IMediaSource::GetMediaStatus()
{
    return m_nLastStatus;
}

void IMediaSource::SetConnectInterval(ushort connectIntervalMsec)
{
    m_nConnectIntervalMsec = connectIntervalMsec;
}

int IMediaSource::AddConsumer(const PIMediaConsumer pConsumer)
{
    if (NULL == pConsumer)
        return USR_SUCCESS;

    LOCK_UNSMUTEX(m_mutex);
    if (m_MediaConsumerVec.size() >= MAX_CONSUMER_NUM)
        return USR_ERR_SYS_SERVER_BUSY;
    PIMediaConsumerVec::iterator iter = m_MediaConsumerVec.begin();
    while (iter != m_MediaConsumerVec.end())
    {
        if ((*iter)->GetConsumerID() != pConsumer->GetConsumerID())
        {
            ++iter;
            continue;
        }
        return USR_SUCCESS;
    }
    pConsumer->SetMediaSource(this);
    m_MediaConsumerVec.push_back(pConsumer);
    MediaInfo("[%s] AddConsumer:%d %p, num:%d\n", GetThreadName(), pConsumer->GetConsumerID(), pConsumer, m_MediaConsumerVec.size());

    return USR_SUCCESS;
}
void IMediaSource::DeleteConsumer(const int consumerID)
{
    LOCK_UNSMUTEX(m_mutex);
    PIMediaConsumerVec::iterator iter = m_MediaConsumerVec.begin();
    while ( iter != m_MediaConsumerVec.end())
    {
        if ((*iter)->GetConsumerID() != consumerID)
        {
            ++iter;
            continue;
        }

        int consumerNum = m_MediaConsumerVec.size();
        MediaInfo("[%s] %p DeleteConsumer:%d %p, num=%d\n", GetThreadName(), this, (*iter)->GetConsumerID(), *iter, consumerNum);

        iter = m_MediaConsumerVec.erase(iter);
        consumerNum = m_MediaConsumerVec.size();
        if (0 == consumerNum)
        {
            m_nCheckTime = 0;
            m_nConsumerEmptyTime = TcUnsTime::GetUpTimeMesc();
        }

        break;
    }
}


void IMediaSource::CloseConsumer(const int consumerID)
{
    //LOCK_UNSMUTEX(m_mutex);
    PIMediaConsumerVec::iterator iter = m_MediaConsumerVec.begin();
    while (iter != m_MediaConsumerVec.end())
    {
        if ((*iter)->GetConsumerID() != consumerID)
        {
            ++iter;
            continue;
        }

        (*iter)->StopConsume();
        break;
    }
}

int IMediaSource::StartTalkback(const int consumerID)
{
    LOCK_UNSMUTEX(m_mutex);
    if (m_bTalkback && m_nTalkbackConsumerID != consumerID)
        return USR_ERR_DVS_USED;

    if (!IsBackChannelSupported())
        return USR_ERR_SYS_NOT_SUPPORT;

    PIMediaConsumerVec::iterator iter = m_MediaConsumerVec.begin();
    for ( ; iter != m_MediaConsumerVec.end(); ++iter)
    {
        if ((*iter)->GetConsumerID() != consumerID)
            continue;

        break;
    }
    if (m_MediaConsumerVec.end() == iter)
        return USR_ERR_SYS_NOT_READY;

    BeforeTalkback();

    m_bTalkback = true;
    m_nTalkbackConsumerID = consumerID;
    MediaInfo("[%s] %p %s success\n", GetThreadName(), this, __FUNCTION__);
    return USR_SUCCESS;
}
int IMediaSource::StopTalkback(const int consumerID)
{
    LOCK_UNSMUTEX(m_mutex);
    if (!m_bTalkback)
        return USR_SUCCESS;

    if (m_nTalkbackConsumerID != consumerID)
        return USR_ERR_DVS_USED;

    AfterTalkback();

    m_bTalkback = false;
    m_nTalkbackConsumerID = 0;
    MediaInfo("[%s] %p %s success\n", GetThreadName(), this, __FUNCTION__);
    return USR_SUCCESS;
}

bool IMediaSource::BeforeThreadStart()
{
    if (ENM_MEDIA_SOURCES_STATUS_IDLE != m_Status)
        return true;

    m_Status = ENM_MEDIA_SOURCES_STATUS_CONNECT;
    m_nCheckFrameTimestamp = -1;
    m_bLogConnectFailed = true;
    m_nConnectWaitCnt = 0;
    //	m_pf = NULL;
    MediaInfo("[%s] Start MediaSource\n", GetThreadName());
    return true;
}

bool IMediaSource::AfterThreadStop()
{
    MediaInfo("[%s] Stop MediaSource\n", GetThreadName());
    if (ENM_MEDIA_SOURCES_STATUS_IDLE != m_Status)
        DisconnectIPC();
    m_Status = ENM_MEDIA_SOURCES_STATUS_IDLE;
    m_nLastStatus = USR_ERR_MEDIA_NO_DATA;
    m_bCloseing = false;
    m_MediaConsumerVec.clear();

    // 	if (NULL != m_pf)
    // 	{
    // 		fclose(m_pf);
    // 		m_pf = NULL;
    // 	}
    return true;
}

short IMediaSource::GetBackupMode()
{
    return 0;
}

int IMediaSource::Thread(void)
{
    if (m_bCloseing)
    {
        m_bCloseing = false;

        if (m_nCloseConsumerID != 0)
        {
            CloseConsumer(m_nCloseConsumerID);
            m_nCloseConsumerID = 0;
        }

        return USR_ERR_THREAD_STOP;
    }

    if (ENM_MEDIA_SOURCES_STATUS_CONNECT == m_Status)
    {
        if (m_nConnectWaitCnt > 0)
        {
            m_nConnectWaitCnt--;
            TcUnsTime::Wait(50);
            return USR_SUCCESS;
        }

        int nRet = ConnectIPC();
        if (USR_SUCCESS != nRet)
        {
            if (m_bLogConnectFailed)
                m_bLogConnectFailed = false;
            if (USR_ERR_THREAD_STOP == nRet)
                return nRet;
            if (0 == m_nConnectWaitCnt)
                m_nConnectWaitCnt = m_nConnectIntervalMsec / 50;

            m_nConnectWaitCnt--;
            TcUnsTime::Wait(50);
            return USR_SUCCESS;
        }
        AfterConnectIPC();
    }
    else if (ENM_MEDIA_SOURCES_STATUS_CONNECTED == m_Status)
    {
        int nRet = ReadMediaData();
        if (USR_SUCCESS != nRet)
        {
            DisconnectIPC();
            MediaInfo("[%s] ReadMediaData failed:%d disconnect\n", GetThreadName(), nRet);
            m_Status = ENM_MEDIA_SOURCES_STATUS_CONNECT;
            m_nLastStatus = USR_ERR_MEDIA_NO_DATA;
            return USR_SUCCESS;
        }
        if (RETRIEVAL_MODE_BACKUP == GetBackupMode())
            return USR_SUCCESS;
        /************************************************************************
        10 秒钟检测一次。
        参考帧率为 25，帧间隔 40 毫秒，则 10 秒需要 250 次
        ************************************************************************/
        if (m_nCheckTime < m_nCheckInterval)
        {
            m_nCheckTime++;
            return USR_SUCCESS;
        }

        nRet = CheckMediaSource();
        if ( USR_SUCCESS != nRet)
        {
            DisconnectIPC();
            MediaInfo("[%s] DisconnectIPC. no data 10s.\n", GetThreadName());
            m_Status = ENM_MEDIA_SOURCES_STATUS_CONNECT;
            m_nLastStatus = USR_ERR_MEDIA_NO_DATA;
            return USR_SUCCESS;
        }
    }

    return USR_SUCCESS;
}


int IMediaSource::DisconnectIPC()
{
    m_nLastStatus = USR_ERR_MEDIA_NO_DATA;
    if (NULL != m_robotMediaSource)
        m_robotMediaSource->UpdateMediaStatus(m_MediaSourceID.nChannelID, m_nLastStatus);
    return USR_SUCCESS;
}

void IMediaSource::AfterConnectIPC()
{
    m_bFirstFrame = true;
    m_nCheckTime = 0;
    m_nLastFrameTimestamp = 0;
    m_nCheckFrameTimestamp = -1;
    m_Status = ENM_MEDIA_SOURCES_STATUS_CONNECTED;
    m_TimestampCorrect.initTimeStamp(TcUnsTime::GetMilliseconds());
    m_bLogConnectFailed = true;
    m_nLastStatus = USR_ERR_MEDIA_NO_DATA;
    m_nConnectWaitCnt = 0;
    //m_nRealIFrameInterval = 1;
    //m_nLastIFrameInterval = 1;
    MediaInfo("[%s] connectIPC success\n", GetThreadName());
}

int IMediaSource::ReadMediaData()
{
    TcUnsTime::Wait(40);
    return USR_SUCCESS;
}

int IMediaSource::CheckMediaSource()
{
    LOCK_UNSMUTEX(m_mutex);
    int nStatus = USR_SUCCESS;
    //if (m_nLastFrameTimestamp > 0 && m_nCheckFrameTimestamp == m_nLastFrameTimestamp)
    //解决部分摄像机rtsp连接打开后，一直没有接收到视频数据
    if (m_nCheckFrameTimestamp == m_nLastFrameTimestamp)
        nStatus = USR_ERR_MEDIA_NO_DATA;
    else
        m_nCheckFrameTimestamp = m_nLastFrameTimestamp;

    m_nCheckTime = 0;
    if (m_nLastStatus == nStatus)
        return USR_SUCCESS;

    MediaInfo("[%s] m_nLastStatus:%d, nStatus:%d \n", GetThreadName(), m_nLastStatus, nStatus);
    m_nLastStatus = nStatus;
    if (NULL != m_robotMediaSource)
        m_robotMediaSource->UpdateMediaStatus(m_MediaSourceID.nChannelID, m_nLastStatus);

    return m_nLastStatus;
}

bool IMediaSource::CheckConsumerEmpty()
{
    if (!m_MediaConsumerVec.empty())
        return false;

    INT64 nDeltaTime = TcUnsTime::GetUpTimeMesc() - m_nConsumerEmptyTime;
    if (nDeltaTime > 0 && nDeltaTime < 60000)
        return false;

    DisconnectIPC();
    MediaInfo("[%s] DisconnectIPC. consumer empty.\n", GetThreadName());
    m_Status = ENM_MEDIA_SOURCES_STATUS_IDLE;
    m_nLastStatus = USR_ERR_MEDIA_NO_DATA;
    return true;
}


bool IMediaSource::IsClose()
{
    return m_bCloseing;
}

void IMediaSource::ConsumerMediaFrame(const TsMediaFrame* frame)
{
    LOCK_UNSMUTEX(m_mutex);
    m_nLastFrameTimestamp = frame->tsMediaFrameHead.nTimestamp;

    if (m_bFirstFrame)
    {
        const TsMediaFrameHead& head = frame->tsMediaFrameHead;
        MediaInfo("[%s] FirstFrame encoder:%d type=%d len=%u.\n", GetThreadName(), head.nEncoderType, head.nFrameType, head.nDataLength);
        m_bFirstFrame = false;
    }

    //if (ENM_FRAME_TYPE_I == frame->tsMediaFrameHead.nFrameType)
    //{
    //	if (m_nRealIFrameInterval != m_nLastIFrameInterval)
    //	{
    //		printf("[%s] IFrameInterval:%d --> %d\n", GetThreadName(), m_nLastIFrameInterval, m_nRealIFrameInterval);
    //		m_nLastIFrameInterval = m_nRealIFrameInterval;
    //	}
    //	m_nRealIFrameInterval = 1;
    //}
    //else
    //	m_nRealIFrameInterval++;

    // 	if (NULL != m_pf)
    // 	{
    // 		fwrite(frame->pszData, 1, frame->tsMediaFrameHead.nDataLength, m_pf);
    // 	}
    PIMediaConsumerVec::iterator iter = m_MediaConsumerVec.begin();
    for ( ; iter != m_MediaConsumerVec.end(); ++iter)
        (*iter)->Consume(frame);
}