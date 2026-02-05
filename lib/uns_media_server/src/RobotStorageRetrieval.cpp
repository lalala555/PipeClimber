#include "RobotStorageRetrieval.h"
#include "USRError.h"
#include "TcUnsTime.h"
#include "UnsOutputDebug.h"

#define MIN_WAIT_TIME   0

RobotStorageRetrieval::RobotStorageRetrieval(bool innerCtrl)
    : m_bIsWorking(false)
    , m_bInnerCtrl(innerCtrl)
    , m_nRecordPlaybackCount(0)
    , m_cbPlaybackStatus(NULL)
    , m_dwUser(0)
    , m_fPlayRate(1.0)
    , m_nFrameIntervalTime(40)
{
    UNS_ZERO(m_sRobotID);
    m_CtrlThread = new ProxyThread(RunCtrl, (ulong)this, "RobotRetrieval_Ctrl");
    m_RetrievalThread = new ProxyThread(RunRetrieval, (ulong)this, "RobotRetrieval_Ctrl");
}

RobotStorageRetrieval::~RobotStorageRetrieval(void)
{
    StopAllPlayback();
    Reset();
}

void RobotStorageRetrieval::SetRobotID(const char* robotID)
{
    strcpy(m_sRobotID, robotID);
    m_bIsWorking = true;
}
const char* RobotStorageRetrieval::GetRobotID()const
{
    return m_sRobotID;
}

bool RobotStorageRetrieval::IsWorking()
{
    return m_bIsWorking;
}

void RobotStorageRetrieval::Reset()
{
    StopCtrl(true);
    StopRetrieval();
    DoReset();
    m_objTimer.reset();
    m_nDelayTime = 0;

    UNS_ZERO(m_sRobotID);
    m_bIsWorking = false;

    m_nPlayBackEmptyTime = 0;
    m_fPlayRate = 1.0;
    m_fBeforeBrowsePlayRate = 1.0;
    m_nMaxFrameRate = 25;
    m_nFrameIntervalTime = 40;
    m_bPause = false;
    m_bSkipBlankSpace = false;

    m_nCurrentPlayTime = 0;
    m_nPlaybackBeginTime = 0;
    m_nPlaybackEndTime = 0;

    m_bBrowse = false;
    while (!m_nBrowseTimeQueue.empty())
        m_nBrowseTimeQueue.pop();

    //m_objTimer;					//回放线程计时器
    m_nWaitWasteTime = 0;
    m_nDelayTime = 0;

    m_cbPlaybackStatus = NULL;
    m_dwUser = 0;
    m_nLastStatus = USR_SUCCESS;
    m_nLastPlayTime = 0;
}

int RobotStorageRetrieval::SetPlaybackTime(uint beginSecond, uint endSecond)
{
    StopCtrl();

    //DoSetPlaybackTime(beginSecond, endSecond);

    LOCK_UNSMUTEX(m_RetrievalMutex);

    m_nPlaybackBeginTime = (INT64)beginSecond * Sec_2_Millisec;
    m_nPlaybackEndTime = (INT64)endSecond * Sec_2_Millisec;
    m_nCurrentPlayTime = m_nPlaybackBeginTime;
    //     if (m_bInnerCtrl)
    //         m_nCurrentPlayTime += 200;

    PChannelStorageRetrievalMap::iterator iter = m_ReadRetrievalMap.begin();
    while (iter != m_ReadRetrievalMap.end())
    {
        INT64 nNextFrameTimestamp = 0;
        int nRet = iter->second->LocateTime(beginSecond, nNextFrameTimestamp);
        if (USR_SUCCESS != nRet)
        {
            LOCK_UNSMUTEX(m_CtrlMutex);
            iter->second->CloseSource();
            m_OpenRetrievalMap.insert(std::make_pair(iter->first, iter->second));
            m_ReadRetrievalMap.erase(iter++);
            continue;
        }
        ++iter;
    }
    StartCtrl();
    return USR_SUCCESS;
}

int RobotStorageRetrieval::SetSkipBlankSpaceFlag(bool flag)
{
    DoSetSkipBlankSpaceFlag(flag);

    LOCK_UNSMUTEX(m_RetrievalMutex);
    m_bSkipBlankSpace = flag;

    return USR_SUCCESS;
}

int RobotStorageRetrieval::SetRate(float rate, INT64& frameTimestamp)
{
    DoSetRate(rate, frameTimestamp);

    //LOCK_UNSMUTEX(m_RetrievalMutex);
    //if ((m_fPlayRate >= 0.0 && rate < 0.0) || (m_fPlayRate < 0.0 && rate >= 0.0))
    //{
    //    int nPlaybackMode = GetPlaybackMode(rate);

    //    PChannelStorageRetrievalMap::iterator iter = m_ReadRetrievalMap.begin();
    //    while (iter != m_ReadRetrievalMap.end())
    //    {
    //        iter->second->PauseRetrieval();
    //        ++iter;
    //    }

    //    iter = m_ReadRetrievalMap.begin();
    //    while (iter != m_ReadRetrievalMap.end())
    //    {
    //        iter->second->SetPlaybackMode(nPlaybackMode);
    //        int nRet = iter->second->LocateTime(m_nCurrentPlayTime, frameTimestamp);
    //        if (USR_SUCCESS != nRet)
    //        {
    //            LOCK_UNSMUTEX(m_CtrlMutex);
    //            iter->second->CloseSource();
    //            m_OpenRetrievalMap.insert(std::make_pair(iter->first, iter->second));
    //            m_ReadRetrievalMap.erase(iter++);
    //            continue;
    //        }
    //        ++iter;
    //    }
    //}

    //1、从单帧播放切换到其他播放状态，打开播放线程
    //2、播放到结束时间，重新播放时，打开播放线程
    if (0.0 == m_fPlayRate && 0.0 != rate)
        StartRetrieval();

    m_fPlayRate = rate;
    m_bPause = false;

    return USR_SUCCESS;
}

int RobotStorageRetrieval::AddPlayback(int channelID, PIMediaConsumer consumer)
{
    if (channelID > MAX_IPC_NUM)
        return USR_ERR_SYS_BAD_PARAM;

    TsMediaSourceID mediaSourceID;
    strcpy(mediaSourceID.sRobotID, m_sRobotID);
    mediaSourceID.nChannelID = channelID;
    mediaSourceID.nStreamID = 0;
    consumer->SetMediaSourceID(mediaSourceID);

    PChannelStorageRetrieval pChRetrieval = GetChannelStorageRetrieval(channelID);
    pChRetrieval->SetChannelInfo(m_sRobotID, channelID);
    pChRetrieval->SetConsumer(consumer);

    LOCK_UNSMUTEX(m_CtrlMutex);
    m_OpenRetrievalMap.insert(std::make_pair(channelID, pChRetrieval));
    m_nRecordPlaybackCount++;

    int nRet = StartCtrl();
    if (USR_SUCCESS != nRet)
        return nRet;

    return USR_SUCCESS;
}
int RobotStorageRetrieval::StopPlayback(int channelID)
{
    //printf("%d %s\n", __LINE__, __FUNCTION__);
    int nRet = DoStopPlayback(channelID);

    //printf("%d %s\n", __LINE__, __FUNCTION__);
    StopCtrl();

    //printf("%d %s\n", __LINE__, __FUNCTION__);
    bool bFind = false;
    {
        LOCK_UNSMUTEX(m_RetrievalMutex);
        PChannelStorageRetrievalMap::iterator iterRead = m_ReadRetrievalMap.find(channelID);
        if (m_ReadRetrievalMap.end() != iterRead)
        {
            iterRead->second->CloseSource();
            iterRead->second->ReleaseConsumer();
            m_ReadRetrievalMap.erase(iterRead);
            m_nRecordPlaybackCount--;
            bFind = true;
        }
    }

    //printf("%d %s\n", __LINE__, __FUNCTION__);
    if (!bFind)
    {
        LOCK_UNSMUTEX(m_CtrlMutex);
        PChannelStorageRetrievalMap::iterator iterOpen = m_OpenRetrievalMap.find(channelID);
        if (m_OpenRetrievalMap.end() == iterOpen)
            return USR_ERR_SYS_NOT_FOUND;
        iterOpen->second->CloseSource();
        iterOpen->second->ReleaseConsumer();
        m_OpenRetrievalMap.erase(iterOpen);
        m_nRecordPlaybackCount--;
    }

    //printf("%d %s\n", __LINE__, __FUNCTION__);
    StartCtrl();
    return USR_SUCCESS;
}
int RobotStorageRetrieval::StopAllPlayback()
{
    DoStopAllPlayback();

    StopCtrl();
    StopRetrieval();
    {
        LOCK_UNSMUTEX(m_RetrievalMutex);
        PChannelStorageRetrievalMap::iterator iterRead = m_ReadRetrievalMap.begin();
        for ( ; iterRead != m_ReadRetrievalMap.end(); ++iterRead)
        {
            iterRead->second->CloseSource();
            iterRead->second->ReleaseConsumer();
        }
        m_ReadRetrievalMap.clear();
    }

    {
        LOCK_UNSMUTEX(m_CtrlMutex);
        PChannelStorageRetrievalMap::iterator iterOpen = m_OpenRetrievalMap.begin();
        for ( ; iterOpen != m_OpenRetrievalMap.end(); ++iterOpen)
        {
            iterOpen->second->CloseSource();
            iterOpen->second->ReleaseConsumer();
        }
        m_OpenRetrievalMap.clear();
    }
    m_nRecordPlaybackCount = 0;
    m_bIsWorking = false;
    m_nDelayTime = 0;
    m_objTimer.reset();
    return USR_SUCCESS;
}

int RobotStorageRetrieval::LocateTime(uint second, TsRetrievalLocateTime& retrievalLocteTime)
{
    if (!m_CtrlThread->IsRunning())
        return USR_SUCCESS;

    INT64 nLocateTime = (INT64)second * Sec_2_Millisec;
    if (m_nPlaybackBeginTime > 0 && m_nPlaybackEndTime > 0)
    {
        if (nLocateTime < m_nPlaybackBeginTime || nLocateTime > m_nPlaybackEndTime)
            return USR_ERR_SYS_BAD_PARAM;
    }

    StopCtrl();
    LOCK_UNSMUTEX(m_RetrievalMutex);
    PChannelStorageRetrievalMap::iterator iter = m_ReadRetrievalMap.begin();
    while (iter != m_ReadRetrievalMap.end())
    {
        iter->second->PauseRetrieval();
        ++iter;
    }

    DoLocateTime(second, retrievalLocteTime);
    m_nCurrentPlayTime = nLocateTime;

    iter = m_ReadRetrievalMap.begin();
    while (iter != m_ReadRetrievalMap.end())
    {
        int nChannelID = iter->second->GetChannelID();
        INT64 &frameTimestamp = retrievalLocteTime.arrFrameTimestamp[nChannelID - 1];
        int nRet = iter->second->LocateTime(nLocateTime, frameTimestamp);
        if (USR_SUCCESS != nRet)
        {
            LOCK_UNSMUTEX(m_CtrlMutex);
            iter->second->CloseSource();
            m_OpenRetrievalMap.insert(std::make_pair(iter->first, iter->second));
            m_ReadRetrievalMap.erase(iter++);
            continue;
        }
        ++iter;
    }

    StartCtrl();
    return USR_SUCCESS;
}

int RobotStorageRetrieval::Pause()
{
    DoPause();

    LOCK_UNSMUTEX(m_RetrievalMutex);
    m_bPause = true;
    return USR_SUCCESS;
}

int	RobotStorageRetrieval::PlayNextFrame()
{
    DoPlayNextFrame();

    LOCK_UNSMUTEX(m_RetrievalMutex);
    m_fPlayRate = 0.0;
    int nRet = StartRetrieval();
    if (USR_SUCCESS != nRet)
        return nRet;

    return USR_SUCCESS;
}

int RobotStorageRetrieval::BeginBrowse()
{
    DoBeginBrowse();

    LOCK_UNSMUTEX(m_RetrievalMutex);
    m_bBrowse = true;
    m_fBeforeBrowsePlayRate = m_fPlayRate;
    while (!m_nBrowseTimeQueue.empty())
        m_nBrowseTimeQueue.pop();

    return USR_SUCCESS;
}
int RobotStorageRetrieval::Browse(uint browseSecond)
{
    DoBrowse(browseSecond);

    if (!m_bBrowse)
        return USR_SUCCESS;

    LOCK_UNSMUTEX(m_RetrievalMutex);
    while (m_nBrowseTimeQueue.size() >= BROWSE_QUEUE_MAX_SIZE)
        m_nBrowseTimeQueue.pop();

    m_nBrowseTimeQueue.push(browseSecond);
    return USR_SUCCESS;
}
int RobotStorageRetrieval::EndBrowse()
{
    DoEndBrowse();
    unsigned long lTime = 0;
    {
        LOCK_UNSMUTEX(m_RetrievalMutex);
        m_fPlayRate = m_fBeforeBrowsePlayRate;
        if (!m_nBrowseTimeQueue.empty())
        {
            lTime = m_nBrowseTimeQueue.back();
            while (!m_nBrowseTimeQueue.empty())
                m_nBrowseTimeQueue.pop();
        }
    }

    if (lTime > 0)
        SetPlaybackTime(lTime, m_nPlaybackEndTime);

    m_bBrowse = false;
    return USR_SUCCESS;
}

int RobotStorageRetrieval::StartCtrl()
{
    if (m_bInnerCtrl)
        return USR_SUCCESS;

    return DoStartCtrl();
}
int RobotStorageRetrieval::DoStartCtrl()
{
    if (m_CtrlThread->IsRunning())
        return USR_SUCCESS;

    bool bRet = m_CtrlThread->Start();
    if (!bRet)
        return USR_ERR_THREAD_START_FAILED;

    return USR_SUCCESS;
}
void RobotStorageRetrieval::StopCtrl(bool forceFlag)
{
    if (m_bInnerCtrl && !forceFlag)
        return ;

    DoStopCtrl();
}
void RobotStorageRetrieval::DoStopCtrl()
{
    if (!m_CtrlThread->IsRunning())
        return ;

    m_CtrlThread->Stop();
}
int RobotStorageRetrieval::RunCtrl(ulong dwUser)
{
    PRobotStorageRetrieval pRetrieval = (PRobotStorageRetrieval)dwUser;
    if (NULL == pRetrieval)
        return USR_ERR_SYS_NULL_POINTER;

    return pRetrieval->RunCtrl();
}
int RobotStorageRetrieval::RunCtrl()
{
    int nRet = DoRunCtrl();
    if ( USR_SUCCESS != nRet)
    {
        StopAllPlayback();
        return nRet;
    }

    //这个临时列表是为了避免占用Open锁后再占用read锁引发的死锁问题
    PChannelStorageRetrievalMap objWaitReadRetrievalMap;

    {
        int nPlaybackMode = GetPlaybackMode(m_fPlayRate);

        LOCK_UNSMUTEX(m_CtrlMutex);
        PChannelStorageRetrievalMap::iterator iter = m_OpenRetrievalMap.begin();
        while (iter != m_OpenRetrievalMap.end())
        {
            int nRet = DoAddPlayback(iter->first);
            if ( USR_SUCCESS != nRet)
            {
                //这里需要判断是否需要停止
                return USR_SUCCESS;
            }

            iter->second->SetPlaybackMode(nPlaybackMode);
            iter->second->SetSkipBlankSpace(m_bSkipBlankSpace);
            //             unsigned long nCurrPlayTime = (unsigned long)(m_nCurrentPlayTime / Sec_2_Millisec);
            //             unsigned long nPlayEndTime = (unsigned long)(m_nPlaybackEndTime / Sec_2_Millisec);
            nRet = iter->second->OpenSource(m_nCurrentPlayTime, m_nPlaybackEndTime);
            if (USR_SUCCESS != nRet)
            {
                ++iter;
                DoStopPlayback(iter->first);
                continue;
            }

            objWaitReadRetrievalMap.insert(std::make_pair(iter->first, iter->second));
            m_OpenRetrievalMap.erase(iter++);
        }
    }

    if (!objWaitReadRetrievalMap.empty())
    {
        LOCK_UNSMUTEX(m_RetrievalMutex);
        PChannelStorageRetrievalMap::iterator iter = objWaitReadRetrievalMap.begin();
        for ( ; iter != objWaitReadRetrievalMap.end(); ++iter)
            m_ReadRetrievalMap.insert(std::make_pair(iter->first, iter->second));
        StartRetrieval();
    }

    //TcUnsTime::Wait(1000); //线程停1秒
    return USR_SUCCESS;
}

int RobotStorageRetrieval::StartRetrieval()
{
    if (m_RetrievalThread->IsRunning())
        return USR_SUCCESS;

    bool bRet = m_RetrievalThread->Start();
    if (!bRet)
        return USR_ERR_THREAD_START_FAILED;

    return USR_SUCCESS;
}
void RobotStorageRetrieval::StopRetrieval()
{
    if (!m_RetrievalThread->IsRunning())
        return ;

    m_RetrievalThread->Stop();
}
int RobotStorageRetrieval::RunRetrieval(ulong dwUser)
{
    PRobotStorageRetrieval pRetrieval = (PRobotStorageRetrieval)dwUser;
    if (NULL == pRetrieval)
        return USR_ERR_SYS_NULL_POINTER;

    return pRetrieval->RunRetrieval();
}
int RobotStorageRetrieval::RunRetrieval()
{
    //回放任务为空，超过10秒时，线程自动停止。这样是为了避免频繁添删任务导致线程频繁启停
    m_objTimer.init();
    if (0 >= m_nRecordPlaybackCount)
    {
        m_objTimer.reset();

        //         INT64 nCurrSecond = TcUnsTime::GetSeconds();
        //         if (0 == m_nPlayBackEmptyTime)
        //             m_nPlayBackEmptyTime = nCurrSecond;

        //        if (nCurrSecond - m_nPlayBackEmptyTime > 10 || nCurrSecond - m_nPlayBackEmptyTime < 10)
        return USR_ERR_THREAD_STOP;

        TcUnsTime::Wait(40);
        return USR_SUCCESS;
    }

    //暂停状态允许拖动
    if (m_bPause && 0.0 != m_fPlayRate && !m_bBrowse)
    {
        //暂停时，线程每40毫秒运行一次(单帧播放的情况除外)
        m_objTimer.reset();
        TcUnsTime::Wait(40);
        return USR_SUCCESS;
    }
    else
    {
        int nMaxFrameRate = m_nMaxFrameRate;
        INT64 nNextFrameTime = 0;
        Display(nMaxFrameRate, nNextFrameTime);

        CalcPlayTime(nMaxFrameRate, nNextFrameTime);

        NotifyPlaybackStatus(USR_SUCCESS);

        if (0.0 == m_fPlayRate)//单帧播放时，退出线程
        {
            m_objTimer.reset();
            return USR_ERR_THREAD_STOP;
        }

        if (m_nPlaybackEndTime > 0 && (m_nCurrentPlayTime <= m_nPlaybackBeginTime || m_nCurrentPlayTime >= m_nPlaybackEndTime) )//播放结束
        {
            TcUnsTime::Wait(40);
            StopCtrl();

            CloseAllVideoPlayer();
            m_objTimer.reset();
            return USR_ERR_THREAD_STOP;
        }
    }

    //待确认：这里需要看一下 m_objTimer 返回时间的单位
    INT64 nWastTime = m_objTimer.record();
    INT64 nWaitTime = m_nFrameIntervalTime - nWastTime - m_nWaitWasteTime;

    //unsOutputDebug("%s %d Wast:%lld Wait:%lld delay:%lld\n", __FUNCTION__, __LINE__, nWastTime, nWaitTime, m_nDelayTime);

    //printf("%s %d wast:%lld  wait:%lld WaitWasteTime:%lld, nextTime:%lld\n\n", __FUNCTION__, __LINE__, nWastTime, nWaitTime, m_nWaitWasteTime, m_nCurrentPlayTime);
    //下面两行的逻辑是为了防止等待时间过小或者过大，防止在修改系统时间时发生异常
    if (nWaitTime < MIN_WAIT_TIME)
    {
        m_nDelayTime += MIN_WAIT_TIME - nWaitTime;
        nWaitTime = MIN_WAIT_TIME;
    }
    else
    {
        if (m_nDelayTime > 0)
        {
            INT64 nDeltaTime = nWaitTime - m_nDelayTime;
            if (nDeltaTime >= MIN_WAIT_TIME)
            {
                nWaitTime -= m_nDelayTime;
                m_nDelayTime = 0;
            }
            else
            {
                m_nDelayTime -= nWaitTime - MIN_WAIT_TIME;
                nWaitTime = MIN_WAIT_TIME;
            }
        }
    }
    nWaitTime = (nWaitTime > m_nFrameIntervalTime) ? m_nFrameIntervalTime : nWaitTime;

    TcUnsTime::Wait((uint)nWaitTime);

    m_nWaitWasteTime = m_objTimer.record() - nWaitTime;

    return USR_SUCCESS;
}

void RobotStorageRetrieval::Display(int& p_nMaxFrameRate, INT64& p_nNextFrameTime)
{
    LOCK_UNSMUTEX(m_RetrievalMutex);

    //播所有的数据帧：单帧播放(m_fPlayRate == 0.0), 慢播(0.0 < m_fPlayRate < 1.0), 正常(m_fPlayRate == 1.0)
    int nPlayBackMode = GetPlaybackMode(m_fPlayRate);

    int nRet = -1;
    p_nMaxFrameRate = 0;
    int nFrameRate = 0;
    PChannelStorageRetrievalMap::iterator iter = m_ReadRetrievalMap.begin();
    while ( iter != m_ReadRetrievalMap.end() )
    {
        if (m_bBrowse)
            iter->second->SetConsumeStatusCBFlag(false);
        else
            iter->second->SetConsumeStatusCBFlag(true);

        nRet = iter->second->Display(nPlayBackMode, m_nCurrentPlayTime, p_nNextFrameTime);
        if (USR_SUCCESS != nRet)
        {
            //消费出错，将回放任务移出
            if (USR_ERR_SYS_TERMINATION == nRet)
            {
                iter->second->CloseSource();
                iter->second->ReleaseConsumer();
                m_ReadRetrievalMap.erase(iter++);
                m_nRecordPlaybackCount--;
                continue;
            }
            LOCK_UNSMUTEX(m_CtrlMutex);
            iter->second->CloseSource();
            m_OpenRetrievalMap.insert(std::make_pair(iter->first, iter->second) );
            m_ReadRetrievalMap.erase(iter++);
            continue;
        }

        nFrameRate = iter->second->GetFrameRate();
        if (p_nMaxFrameRate < nFrameRate)
            p_nMaxFrameRate = nFrameRate;

        //         if (p_nNextFrameTime > 0 && !m_bSkipBlankSpace)
        //         {
        //             //处理无录像段数据时，关掉播放器
        //             if (ChannelStorageRetrieval::PreviousIFrame == nPlayBackMode)
        //             {
        //                  if (p_nNextFrameTime - m_nCurrentPlayTime <= -BlankSpaceTime)
        //                  {
        //                      iter->second->StopConsume();
        //                  }
        //             }
        //             else
        //             {
        //                  if (p_nNextFrameTime - m_nCurrentPlayTime >=  BlankSpaceTime)
        //                  {
        //                      iter->second->StopConsume();
        //                  }
        //             }
        //         }

        ++iter;
    }
}

int RobotStorageRetrieval::GetPlaybackMode(float rate)
{
    int nPlayBackMode = ChannelStorageRetrieval::NextFrame;
    if (1.0 < m_fPlayRate)//快进，只播I帧
        nPlayBackMode = ChannelStorageRetrieval::NextIFrame;
    else if (0.0 > m_fPlayRate)//快退，只播I帧
        nPlayBackMode = ChannelStorageRetrieval::PreviousIFrame;
    return nPlayBackMode;
}

void RobotStorageRetrieval::CalcPlayTime(const int& p_nMaxFrameRate, const INT64& p_nNextFrameTime)
{
    //如果最大帧率发生改变，重新计算运行间隔
    if (p_nMaxFrameRate > 0 && p_nMaxFrameRate != m_nMaxFrameRate)
    {
        m_nMaxFrameRate = p_nMaxFrameRate;
        m_nFrameIntervalTime = Sec_2_Millisec / m_nMaxFrameRate;

        if (m_nFrameIntervalTime < 10 )
            m_nFrameIntervalTime = 10;//防止运行间隔太小导致过度占用资源
    }

    if (!m_bBrowse)
    {
        if (0.0 == m_fPlayRate)
            m_nCurrentPlayTime += m_nFrameIntervalTime;
        else
            m_nCurrentPlayTime += (INT64)(m_nFrameIntervalTime * m_fPlayRate);

        //如果是设置跳过空白，下一帧时间大于当前播放时间5秒以上
        if (!m_bSkipBlankSpace)
            return ;

        if (p_nNextFrameTime <= 0)
            return ;

        int nPlayBackMode = GetPlaybackMode(m_fPlayRate);
        //处理无录像段数据时，关掉播放器
        if (ChannelStorageRetrieval::PreviousIFrame == nPlayBackMode)
        {
            if (p_nNextFrameTime - m_nCurrentPlayTime <= -BLANK_SPACE_MSEC)
                m_nCurrentPlayTime = p_nNextFrameTime;
        }
        else
        {
            if (p_nNextFrameTime - m_nCurrentPlayTime >=  BLANK_SPACE_MSEC)
                m_nCurrentPlayTime = p_nNextFrameTime;
        }
    }
    else
    {
        INT64 lPlayTime = 0;
        {
            LOCK_UNSMUTEX(m_RetrievalMutex);
            if (m_nBrowseTimeQueue.empty())
                return ;

            lPlayTime = (INT64)m_nBrowseTimeQueue.front() * Sec_2_Millisec;
            m_nBrowseTimeQueue.pop();

            m_fPlayRate = (lPlayTime >= m_nCurrentPlayTime) ? 16.0 : -16.0;
        }

        INT64 lDeltaTime = lPlayTime - m_nCurrentPlayTime;
        if (lDeltaTime > BLANK_SPACE_MSEC || lDeltaTime < -BLANK_SPACE_MSEC)
            SetPlaybackTime(lPlayTime / Sec_2_Millisec, m_nPlaybackEndTime / Sec_2_Millisec);
        else
            m_nCurrentPlayTime = lPlayTime;
    }
}

void RobotStorageRetrieval::NotifyPlaybackStatus(int status)
{
    if (NULL == m_cbPlaybackStatus)
        return ;

    if (USR_SUCCESS != status && status == m_nLastStatus)
        return ;

    if (USR_SUCCESS == status)
    {
        uint nCurrPlayTime = (uint)(m_nCurrentPlayTime / Sec_2_Millisec);
        INT64 nCheck = m_nCurrentPlayTime * 10 / Sec_2_Millisec; //这里用double或者unsigned long会越界
        if (nCheck % 10 >= 5)
            nCurrPlayTime += 1;

        if (m_nLastPlayTime == nCurrPlayTime)
            return ;

        m_nLastPlayTime = nCurrPlayTime;
        if (m_bBrowse)//拖动时不用返回播放时间
            return ;

        //         char szTime[32] = {0};
        //         unsOutputDebug("%s\n", TcUnsTime::longTime2String(szTime, m_nLastPlayTime));
    }

    (*m_cbPlaybackStatus)(status, 0, m_nLastPlayTime, m_dwUser);
}

void RobotStorageRetrieval::CloseAllVideoPlayer()
{
    {
        LOCK_UNSMUTEX(m_RetrievalMutex);
        PChannelStorageRetrievalMap::iterator iter = m_ReadRetrievalMap.begin();
        while (iter != m_ReadRetrievalMap.end())
        {
            iter->second->CloseSource();
            iter->second->ReleaseConsumer();
            ++iter;
        }
    }

    {
        LOCK_UNSMUTEX(m_CtrlMutex);
        PChannelStorageRetrievalMap::iterator iter = m_OpenRetrievalMap.begin();
        while (iter != m_OpenRetrievalMap.end())
        {
            iter->second->CloseSource();
            iter->second->ReleaseConsumer();
            ++iter;
        }
    }
}

void RobotStorageRetrieval::SetCBPlaybackStatus(funcCBPlaybackStatus cbFunc, ulong dwUser)
{
    m_cbPlaybackStatus = cbFunc;
    m_dwUser = dwUser;
}
