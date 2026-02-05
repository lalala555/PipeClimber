#include "ClientChannelRetrievalSource.h"
#include "ClientRobotRetrievalSource.h"
#include "USRError.h"
#include "UnsOutputDebug.h"
#include "TcUnsTime.h"
#include "BaseLogger.h"
ClientChannelRetrievalSource::ClientChannelRetrievalSource(void)
    : m_displayTimestamp(0)
    , m_displayRate(0.0)
    , m_bSkipBlankSpace(false)
    , m_clientConsumer(NULL)
    , m_bHaveData(false)
    , m_nRecordMode(RETRIEVAL_MODE_PLAYBACK)
    , m_nBackupOver(false)
    , m_bPause(false)
{
    UnsMediaSource::m_bEnableTimestampCorrect = false;
}

ClientChannelRetrievalSource::~ClientChannelRetrievalSource(void)
{
}

void ClientChannelRetrievalSource::SetRobotSource(ClientRobotRetrievalSource* robotSource)
{
    m_robotSource = robotSource;
}

void ClientChannelRetrievalSource::SetDisplayTimestamp(const INT64& msec)
{
    m_displayTimestamp = msec;
}

void ClientChannelRetrievalSource::SetDisplayRate(float rate)
{
    m_displayRate = rate;
    m_bPause = false;
}

void ClientChannelRetrievalSource::Pause()
{
    m_bPause = true;
}

void ClientChannelRetrievalSource::SetSkipBlankSpace(bool skipBlankSpace)
{
    m_bSkipBlankSpace = skipBlankSpace;
}

void ClientChannelRetrievalSource::SetBackupMode(short mode)
{
    m_nRecordMode = mode;
}

short ClientChannelRetrievalSource::GetBackupMode()
{
    return m_nRecordMode;
}

bool ClientChannelRetrievalSource::IsBackupOver()
{
    return m_nBackupOver;
}

INT64 ClientChannelRetrievalSource::GetBackupTime()
{
    return m_displayTimestamp;
}

void ClientChannelRetrievalSource::StopChannel()
{
    if (!m_bCloseing)
        m_bCloseing = true;
}

void ClientChannelRetrievalSource::SetConsumer(PClientConsumer consumer)
{
    if (NULL != m_clientConsumer)
        return;
    m_clientConsumer = consumer;
	m_bCloseing = false;
    IMediaSource::AddConsumer(consumer);
}

void ClientChannelRetrievalSource::ReleaseConsumer()
{
    if (NULL == m_clientConsumer)
        return;
    if (RETRIEVAL_MODE_BACKUP == m_nRecordMode)
    {
        m_displayTimestamp = 0;
        m_clientConsumer->CloseBackup();
        m_nRecordMode = RETRIEVAL_MODE_PLAYBACK;
        m_nBackupOver = false;
    }
    // m_clientConsumer->StopConsume();
    m_nCloseConsumerID = m_clientConsumer->GetConsumerID();
    m_clientConsumer = NULL;
}

void ClientChannelRetrievalSource::SetLocateTimestamp(const INT64& locateMsec)
{
    m_bLocate = true;
    m_nLocateMsec = locateMsec;
    unsOutputDebugMsec("%p %s %lld\n", this, __FUNCTION__, locateMsec);
}

int ClientChannelRetrievalSource::ConnectIPC()
{
    memset(&m_MediaFrame, 0, sizeof(TsMediaFrame));
    TcUnsSocket mediaSocket;
    int nRet = m_robotSource->DoAddPlayback(m_MediaSourceID.nChannelID, mediaSocket);
    if ( USR_SUCCESS != nRet)
        return nRet;
    UnsMediaSource::SetDataChannel(mediaSocket);
    return UnsMediaSource::ConnectIPC();
}
int ClientChannelRetrievalSource::DisconnectIPC()
{
    m_robotSource->DoStopPlayback(m_MediaSourceID.nChannelID);
    return UnsMediaSource::DisconnectIPC();
}

int ClientChannelRetrievalSource::ReadMediaData()
{
    if (m_bPause == true || m_bCloseing == true)
    {
        TcUnsTime::Wait(40);
        return USR_SUCCESS;
    }

    if (m_bHaveData)
    {
        //unsOutputDebugMsec("%s frame:%lld\n", __FUNCTION__, m_MediaFrame.tsMediaFrameHead.nTimestamp);
        ConsumerMediaFrame(&m_MediaFrame);
        return USR_SUCCESS;
    }

    do
    {
        int nRet = UnsMediaSource::ReadMediaData();
        if (nRet != USR_SUCCESS)
        {
            if (USR_ERR_NETWORKIO_RECV_TIMEOUT != nRet)
                return nRet;
            return USR_SUCCESS;
        }
    }
    while (m_bLocate);

    return USR_SUCCESS;
}

void ClientChannelRetrievalSource::ConsumerMediaFrame(const TsMediaFrame* frame)
{
    if (RETRIEVAL_MODE_PLAYBACK == m_nRecordMode)
    {
        m_bHaveData = false;
        //丢帧到定位点
        if (m_bLocate)
        {
            //丢帧
            //if ((m_displayRate >= 0 && m_nLocateMsec > frame->tsMediaFrameHead.nTimestamp)
            //        || (m_displayRate < 0 && m_nLocateMsec < frame->tsMediaFrameHead.nTimestamp))
            if (m_nLocateMsec != frame->tsMediaFrameHead.nTimestamp)
            {
                //unsOutputDebug("%p %s locate:%lld frame:%lld\n", this, __FUNCTION__, m_nLocateMsec, frame->tsMediaFrameHead.nTimestamp);
                return;
            }

            m_bLocate = false;
            m_bHaveData = true;
            m_nCheckTime = 0;
            return; //这里返回后，下一次所有数据源都有数据后再开始回放，避免定位之后一个画面动一下后停住
        }
        //超出播放时间
        if ((m_displayRate >= 0 && m_displayTimestamp < frame->tsMediaFrameHead.nTimestamp)
                || (m_displayRate < 0 && m_displayTimestamp > frame->tsMediaFrameHead.nTimestamp))
        {
            //空白时间内关闭播放器
            INT64 nDeltaTimestamp = frame->tsMediaFrameHead.nTimestamp - m_displayTimestamp;
            if ((m_displayRate >= 0 && nDeltaTimestamp > BLANK_SPACE_MSEC)
                    || (m_displayRate < 0 && nDeltaTimestamp < -BLANK_SPACE_MSEC))
            {
                if (m_clientConsumer != NULL)
                    m_clientConsumer->StopConsume();
            }

            m_bHaveData = true;
            m_nCheckTime = 0;
            TcUnsTime::Wait(40);
            return;
        }
    }
    else
    {
        if (0 == frame->tsMediaFrameHead.nTimestamp)
        {
            m_nBackupOver = true;
            return ;
        }
        m_displayTimestamp = frame->tsMediaFrameHead.nTimestamp;
    }
    //TODO:遇到播放空白时需要关闭播放器
    IMediaSource::ConsumerMediaFrame(frame);
    //char szDateTime[32] = { 0 };
    //unsOutputDebugMsec("%p %s consumer:%lld %s\n", this, __FUNCTION__, frame->tsMediaFrameHead.nTimestamp,
    //    TcUnsTime::longTime2String(frame->tsMediaFrameHead.nTimestamp, szDateTime));
}