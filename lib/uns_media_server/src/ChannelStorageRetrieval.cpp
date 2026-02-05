#include "ChannelStorageRetrieval.h"
#include "USRError.h"
#include "TsUnsCommand.h"
#include "TcUnsTime.h"
#include "UnsOutputDebug.h"

ChannelStorageRetrieval::ChannelStorageRetrieval(uint cacheBuffSize)
    : m_nChannelID(0)
    , m_Consumer(NULL)
    , m_CacheBuff(cacheBuffSize)
    , m_nCacheErrCode(USR_SUCCESS)
    , m_bConsumeStatusCBFlag(true)
    , m_nPlaybackMode(NextFrame)
    , m_nLastPlayTime(0)
    , m_nFrameRate(25)
    , m_pFrame(NULL)
    , m_bSkipBlankSpace(false)
    , m_nHandleBlankSpaceCount(0)
{
    UNS_ZERO(m_sRobotID);
    m_ProxyThread = new ProxyThread(RunRetrievalFrame, (ulong)this);
}

ChannelStorageRetrieval::~ChannelStorageRetrieval(void)
{
//     CloseSource();
//     StopConsume();
}

void ChannelStorageRetrieval::SetChannelInfo(const char* robotID, ushort channelID)
{
    strcpy(m_sRobotID, robotID);
    m_nChannelID = channelID;
}
ushort ChannelStorageRetrieval::GetChannelID()
{
    return m_nChannelID;
}

void ChannelStorageRetrieval::SetConsumer(PIMediaConsumer consumer)
{
    m_Consumer = consumer;
}
PIMediaConsumer ChannelStorageRetrieval::GetConsumer()
{
    return m_Consumer;
}
void ChannelStorageRetrieval::StopConsume()
{
    if (NULL == m_Consumer)
        return ;

    m_Consumer->StopConsume();
}

void ChannelStorageRetrieval::SetConsumeStatusCBFlag(bool cbFlag)
{
    m_bConsumeStatusCBFlag = cbFlag;
}

void ChannelStorageRetrieval::SetSkipBlankSpace(bool flag)
{
    m_bSkipBlankSpace = flag;
}

int ChannelStorageRetrieval::LocateTime(const INT64 locateTime, INT64& frameTimestamp)
{
    m_ProxyThread->Stop();
    ResetCacheBuff();
    DoLocateTime(locateTime, frameTimestamp);
    m_Consumer->ReConsume();
    m_ProxyThread->Start();
    return USR_SUCCESS;
}

void ChannelStorageRetrieval::SetPlaybackMode(int playbackMode)
{
    m_nPlaybackMode = playbackMode;
}
int ChannelStorageRetrieval::OpenSource(INT64 beginTime, INT64 endTime)
{
    if (m_ProxyThread->IsRunning())
        return USR_SUCCESS;

    if (!m_ProxyThread->Start())
        return USR_ERR_THREAD_START_FAILED;

    return USR_SUCCESS;
}
void ChannelStorageRetrieval::CloseSource()
{
    m_ProxyThread->Stop();
    ResetCacheBuff();
    m_nHandleBlankSpaceCount = 0;
    m_nCacheErrCode = USR_SUCCESS;
}

void ChannelStorageRetrieval::PauseRetrieval()
{
    m_ProxyThread->Stop();
}

int ChannelStorageRetrieval::Display(const int p_nPlayBackMode, const INT64 &p_nCurrPlayTime, INT64& p_nNextFrameTime)
{
    m_bTestConsumeFlag = false;
    //处理在无录像区域进行快进快退转换时，播放下一帧视频画面的现象
    if (m_nPlaybackMode != p_nPlayBackMode)
    {
        if (p_nPlayBackMode == PreviousIFrame || m_nPlaybackMode == PreviousIFrame)
        {
            //处理现有缓冲区
        }
    }

    int nRet = -1;
    while (true)
    {
        nRet = CacheFrame();
        if (USR_SUCCESS != nRet)
        {
            if (USR_ERR_SYS_NOT_READY != nRet)
                return nRet;
            break;
        }

        nRet = playVideo(p_nPlayBackMode, p_nCurrPlayTime, p_nNextFrameTime);
        if (USR_SUCCESS != nRet)
        {
            if (USR_ERR_SYS_TERMINATION == nRet)
                return USR_ERR_SYS_TERMINATION;
            break;
        }

        if (0 != m_nHandleBlankSpaceCount)
            m_nHandleBlankSpaceCount = 0;

//         if (PreviousIFrame == p_nPlayBackMode)
//         {
//             char szTime[32] = {0};
//             INT64 nFrameTimestamp = m_Frame.tsMediaFrameHead.nTimestamp;
//             unsOutputDebug("%s %lld %s\n", __FUNCTION__, nFrameTimestamp, TcUnsTime::longTime2String(szTime, nFrameTimestamp/1000));
//         }
    }

    m_nPlaybackMode = p_nPlayBackMode;
    return USR_SUCCESS;
}

int ChannelStorageRetrieval::CacheFrame()
{
    if (NULL != m_pFrame)
        return USR_SUCCESS;

    char* pszReadBuff = m_CacheBuff.GetReadBuff();
    if (NULL == pszReadBuff)
    {
        //unsOutputDebugMsec("CacheFrame %d %d\n", __LINE__, m_nCacheErrCode);
        if (USR_SUCCESS != m_nCacheErrCode)
        {
            if (USR_ERR_RECORD_AT_BLANK_SPACE != m_nCacheErrCode)
                return m_nCacheErrCode;

            HandleBlankSpace();
        }

        return USR_ERR_SYS_NOT_READY;
    }

    uint nReadLen = m_Frame.tsMediaFrameHead.nDataLength;
    char* pszTmp = (char*)&m_Frame.tsMediaFrameHead;
    memcpy(&m_Frame.tsMediaFrameHead, pszReadBuff, CST_MEDIA_FRAME_HEAD_LEN);
    m_Frame.pszData = pszReadBuff + CST_MEDIA_FRAME_HEAD_LEN;
    m_nFrameRate = m_Frame.tsMediaFrameHead.nFrameRate;

    nReadLen = m_Frame.tsMediaFrameHead.nDataLength;
    nReadLen += CST_MEDIA_FRAME_HEAD_LEN;
    m_pFrame = &m_Frame;

    return USR_SUCCESS;
}

int ChannelStorageRetrieval::GetFrameRate()
{
    return m_nFrameRate;
}

void ChannelStorageRetrieval::ResetCacheBuff()
{
    m_CacheBuff.Reset();
    m_pFrame = NULL;
}

int ChannelStorageRetrieval::playVideo(const int p_nPlayBackMode, const INT64 &p_nCurrPlayTime, INT64& p_nNextFrameTime)
{
    if (NULL == m_pFrame)
        return USR_ERR_SYS_NOT_READY;

    p_nNextFrameTime = m_pFrame->tsMediaFrameHead.nTimestamp;
    if (NextFrame == p_nPlayBackMode || NextIFrame == p_nPlayBackMode)
    {
        if (p_nNextFrameTime > p_nCurrPlayTime)
        {
            if (!m_bSkipBlankSpace && p_nNextFrameTime - p_nCurrPlayTime >= BLANK_SPACE_MSEC)
                HandleBlankSpace();

            if (!m_bTestConsumeFlag)
                unsOutputDebugMsec("playVideo NextFrame:%lld - CurrPlay:%lld=%lld last:%lld\n", p_nNextFrameTime, p_nCurrPlayTime, p_nNextFrameTime - p_nCurrPlayTime, m_nLastPlayTime);
            return USR_ERR_SYS_NOT_READY;
        }
    }
    else
    {
        if (p_nNextFrameTime < p_nCurrPlayTime)
        {
            if (!m_bSkipBlankSpace && p_nNextFrameTime - p_nCurrPlayTime <= -BLANK_SPACE_MSEC)
                HandleBlankSpace();
            return USR_ERR_SYS_NOT_READY;
        }
    }

    m_Consumer->Consume(m_pFrame);
    m_bTestConsumeFlag = true;
    m_CacheBuff.UpdateReadPos(CST_MEDIA_FRAME_HEAD_LEN + m_pFrame->tsMediaFrameHead.nDataLength);
    if (ENM_CONSUMER_READY != m_Consumer->GetStatus())
        return USR_ERR_SYS_TERMINATION;

    m_nLastPlayTime = p_nNextFrameTime;
    m_pFrame = NULL;

    return USR_SUCCESS;
}

int ChannelStorageRetrieval::RunRetrievalFrame(ulong dwUser)
{
    ChannelStorageRetrieval* pObj = (ChannelStorageRetrieval*)dwUser;
    return pObj->RetrievalFrame();
}