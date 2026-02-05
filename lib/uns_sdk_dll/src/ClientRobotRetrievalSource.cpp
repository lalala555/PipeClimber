#include "ClientRobotRetrievalSource.h"
#include "USRError.h"
#include "TcUnsTime.h"
#include "UnsOutputDebug.h"
#include "BaseLogger.h"
#include "UnsSerializationTool.h"

#define MIN_WAIT_MSEC   0

ClientRobotRetrievalSource::ClientRobotRetrievalSource(void)
    : m_Session(ENM_MEDIA_CONSUMER)
    , m_nConnectInterval(5000)
    , m_cbPlaybackStatus(NULL)
    , m_dwUser(0)
    , m_nPlaybackBeginTime(0)
    , m_nPlaybackEndTime(0)
    , m_fPlayRate(1.0)
    , m_bPause(false)
    , m_nFrameIntervalTime(40)
    , m_bIsWorking(false)
    , m_nPlaybackMode(RETRIEVAL_MODE_PLAYBACK)
    , m_nCurrentPlayTime(0)
{
    UNS_ZERO(m_sRobotID);
    m_CtrlThread = new ProxyThread(CtrlThread, (ulong)this, "RobotRetrievalCtrl");

    for (int i = 0; i < MAX_IPC_NUM; ++i)
    {
        m_arrChannelSource[i].SetRobotSource(this);
        m_nLastStatus[i] = 0;
        m_nLastPlayTime[i] = 0;
        m_nCurrentBackupTime[i] = 0;
    }
}
ClientRobotRetrievalSource::~ClientRobotRetrievalSource(void)
{
}

void ClientRobotRetrievalSource::SetRobotID(const char* robotID)
{
    strcpy(m_sRobotID, robotID);
    m_bIsWorking = true;
}

bool ClientRobotRetrievalSource::IsWorking()
{
    return m_bIsWorking;
}

void ClientRobotRetrievalSource::SetUnsAddr(const char* unsIP, const int unsPort)
{
    m_Session.SetUnsAddr(unsIP, unsPort);
}

void ClientRobotRetrievalSource::SetLoginUser(const char* name, const char* pwd)
{
    m_Session.SetLoginUser(name, pwd);
}

void ClientRobotRetrievalSource::SetTimeout(int timeoutMsec)
{
    m_Session.SetTimeout(timeoutMsec);
}

void ClientRobotRetrievalSource::SetConnectInterval(int intervalMsec)
{
    m_nConnectInterval = intervalMsec;
}

void ClientRobotRetrievalSource::SetCBPlaybackStatus(funcCBPlaybackStatus cbFunc, INT64 dwUser)
{
    m_cbPlaybackStatus = cbFunc;
    m_dwUser = dwUser;
}

int ClientRobotRetrievalSource::SetPlaybackTime(uint beginSecond, uint endSecond)
{
    m_nPlaybackBeginTime = (INT64)beginSecond * Sec_2_Millisec;
    m_nPlaybackEndTime = (INT64)endSecond * Sec_2_Millisec;
    m_nCurrentPlayTime = m_nPlaybackBeginTime;
    MediaInfo("%s m_nPlaybackBeginTime: %lld m_nPlaybackEndTime: %lld\n", __FUNCTION__, m_nPlaybackBeginTime, m_nPlaybackEndTime);
    return USR_SUCCESS;
}

int ClientRobotRetrievalSource::SetSkipBlankSpaceFlag(bool flag)
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrChannelSource[i].SetSkipBlankSpace(flag);
    return USR_SUCCESS;
}

int ClientRobotRetrievalSource::SetRate(float rate)
{
    if (m_Session.IsConnected())
    {
        //正反向回放切换，通知远程
        if ((m_fPlayRate >= 0 && rate < 0) || (m_fPlayRate < 0 && rate >= 0))
        {
            //通知服务器

            int nRet = m_Session.SetRetrievalRate(rate, m_nCurrentPlayTime);
            if ( USR_SUCCESS != nRet)
                return nRet;
        }
    }
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrChannelSource[i].SetDisplayRate(rate);

    m_fPlayRate = rate;
    m_bPause = false;

    return USR_SUCCESS;
}

void ClientRobotRetrievalSource::SetPlayBackmode(ushort playbackmode)
{
    m_nPlaybackMode = playbackmode;
    if (playbackmode)
        m_nFrameIntervalTime = 0;
    else
        m_nFrameIntervalTime = 40;
}

int ClientRobotRetrievalSource::AddPlayback(int channelID, PClientConsumer consumer)
{
    if (channelID <= 0 || channelID > MAX_IPC_NUM)
        return USR_ERR_SYS_BAD_PARAM;

    PClientChannelRetrievalSource pChannelSource = &m_arrChannelSource[channelID - 1];
    int nRet = StartSession();
    if (USR_SUCCESS != nRet)
        return nRet;

    TsMediaSourceID mediaSourceID;
    strcpy(mediaSourceID.sRobotID, m_sRobotID);
    mediaSourceID.nChannelID = channelID;
    mediaSourceID.nStreamID = 0;
    consumer->SetMediaSourceID(mediaSourceID);
    pChannelSource->SetMediaSourceID(mediaSourceID);

    pChannelSource->SetConsumer(consumer);
    if (RETRIEVAL_MODE_BACKUP == m_nPlaybackMode)
        pChannelSource->SetBackupMode(RETRIEVAL_MODE_BACKUP);
    pChannelSource->Start();
    return USR_SUCCESS;
}

int ClientRobotRetrievalSource::StopPlayback(int channelID)
{
    if (channelID <= 0 || channelID > MAX_IPC_NUM)
        return USR_ERR_SYS_BAD_PARAM;

    PClientChannelRetrievalSource pChannelSource = &m_arrChannelSource[channelID - 1];

    pChannelSource->ReleaseConsumer();
    pChannelSource->StopChannel();
    TcUnsTime::Wait(100);

    int nChannelStopCnt = 0;
    for (int i = 0; i < MAX_IPC_NUM; ++i)
    {
        PClientChannelRetrievalSource pChannelSource = &m_arrChannelSource[i];
        if (pChannelSource->IsClose())
            continue;

        nChannelStopCnt++;
    }

    if (nChannelStopCnt == MAX_IPC_NUM)
    {
        m_CtrlThread->Stop();
        DoStopAllPlayback();
        m_objTimer.reset();
    }

    return USR_SUCCESS;
}

int ClientRobotRetrievalSource::StopAllPlayback()
{
    m_CtrlThread->Stop();

    DoStopAllPlayback();
    m_objTimer.reset();
    for (int i = 0; i < MAX_IPC_NUM; ++i)
    {
        PClientChannelRetrievalSource pChannelSource = &m_arrChannelSource[i];
        pChannelSource->ReleaseConsumer();
        pChannelSource->StopChannel();
    }
    m_bIsWorking = false;
    return USR_SUCCESS;
}

int ClientRobotRetrievalSource::LocateTime(uint second)
{
    if (!m_CtrlThread->IsRunning())
        return USR_SUCCESS;

    LOCK_UNSMUTEX(m_CtrlMutex);

    INT64 nLocateTime = (INT64)second * Sec_2_Millisec;
    if (m_nPlaybackBeginTime > 0 && m_nPlaybackEndTime > 0)
    {
        //超出预设的回放区间
        if (nLocateTime < m_nPlaybackBeginTime || nLocateTime > m_nPlaybackEndTime)
            return USR_ERR_SYS_BAD_PARAM;
    }

    TsRetrievalLocateTime retrievalLocteTime;
    DoLocateTime(second, retrievalLocteTime);
    m_nCurrentPlayTime = nLocateTime;
    for (int i = 0; i < MAX_IPC_NUM; ++i)
    {
        if (0 >= retrievalLocteTime.arrFrameTimestamp[i])
            continue;

        m_arrChannelSource[i].SetLocateTimestamp(retrievalLocteTime.arrFrameTimestamp[i]);
    }

    return USR_SUCCESS;
}

int ClientRobotRetrievalSource::Pause()
{
    LOCK_UNSMUTEX(m_CtrlMutex);
    m_bPause = true;
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrChannelSource[i].Pause();
    return USR_SUCCESS;
}

int	ClientRobotRetrievalSource::PlayNextFrame()
{
    LOCK_UNSMUTEX(m_CtrlMutex);
    if (0.0 != m_fPlayRate)
        m_fPlayRate = 0.0;

    m_nCurrentPlayTime += 40;

    return USR_SUCCESS;
}

/**********************************************************************************************************************/
void ClientRobotRetrievalSource::Reset()
{
    //     StopCtrl(true);
    //     StopRetrieval();
    //     DoReset();
    //     m_objTimer.reset();
    //     m_nDelayTime = 0;

    UNS_ZERO(m_sRobotID);
    m_bIsWorking = false;

    //m_nPlayBackEmptyTime = 0;
    //m_fPlayRate = 1.0;
    //m_fBeforeBrowsePlayRate = 1.0;
    //m_nMaxFrameRate = 25;
    //m_nFrameIntervalTime = 40;

    //m_bBrowse = false;
    //while (!m_nBrowseTimeQueue.empty())
    //    m_nBrowseTimeQueue.pop();

    ////m_objTimer;					//回放线程计时器
    //m_nWaitWasteTime = 0;
    //m_nDelayTime = 0;

    m_cbPlaybackStatus = NULL;
    m_dwUser = 0;

    m_nCurrentPlayTime = 0;
    m_nPlaybackBeginTime = 0;
    m_nPlaybackEndTime = 0;
    m_fPlayRate = 1.0;
    m_bPause = false;
    //m_nLastStatus = USR_SUCCESS;
    //m_nLastPlayTime = 0;

    m_nConnectInterval = 5000;
}

int ClientRobotRetrievalSource::CtrlThread(ulong dwUser)
{
    if (0 == dwUser)
        return USR_ERR_SYS_NULL_POINTER;

    ClientRobotRetrievalSource* pRobotRetrieval = (ClientRobotRetrievalSource*)dwUser;
    return pRobotRetrieval->CtrlThread();
}

int ClientRobotRetrievalSource::CtrlThread()
{
    //回放任务为空，超过10秒时，线程自动停止。这样是为了避免频繁添删任务导致线程频繁启停
    m_objTimer.init();

    int nRet = -1;
    if (RETRIEVAL_MODE_PLAYBACK == m_nPlaybackMode)
        nRet = CtrlPlayback();
    else
        nRet = CtrlBackup();

    if (USR_SUCCESS != nRet)
    {
        m_bIsWorking = false;
        return nRet;
    }

    nRet = m_Session.Heartbeat();
    if (USR_SUCCESS != nRet)
    {
        MediaInfo("%s %d Heartbeat failed:%d\n", __FUNCTION__, __LINE__, nRet);
        m_Session.Close();
        return nRet;
    }

    //待确认：这里需要看一下 m_objTimer 返回时间的单位
    INT64 nWastTime = m_objTimer.record();
    INT64 nWaitTime = m_nFrameIntervalTime - nWastTime - m_nWaitWasteTime;

    //下面两行的逻辑是为了防止等待时间过小或者过大，防止在修改系统时间时发生异常
    if (nWaitTime < MIN_WAIT_MSEC)
    {
        m_nDelayTime += MIN_WAIT_MSEC - nWaitTime;
        nWaitTime = MIN_WAIT_MSEC;
    }
    else
    {
        if (m_nDelayTime > 0)
        {
            INT64 nDeltaTime = nWaitTime - m_nDelayTime;
            if (nDeltaTime >= MIN_WAIT_MSEC)
            {
                nWaitTime -= m_nDelayTime;
                m_nDelayTime = 0;
            }
            else
            {
                m_nDelayTime -= nWaitTime - MIN_WAIT_MSEC;
                nWaitTime = MIN_WAIT_MSEC;
            }
        }
    }
    nWaitTime = (nWaitTime > m_nFrameIntervalTime) ? m_nFrameIntervalTime : nWaitTime;
    TcUnsTime::Wait((uint)nWaitTime);

    m_nWaitWasteTime = m_objTimer.record() - nWaitTime;
    return USR_SUCCESS;
}

int ClientRobotRetrievalSource::CtrlPlayback()
{

    //暂停状态允许拖动
    if (m_bPause && 0.0 != m_fPlayRate)
    {
        //暂停时，线程每40毫秒运行一次(单帧播放的情况除外)
        m_objTimer.reset();
        return USR_SUCCESS;
    }

    Display();
    NotifyPlaybackStatus(USR_SUCCESS, 0);
    CalcPlayTime();

    if (m_nPlaybackEndTime > 0 && (m_nCurrentPlayTime <= m_nPlaybackBeginTime || m_nCurrentPlayTime >= m_nPlaybackEndTime))//播放结束
    {
        for (int i = 0; i < MAX_IPC_NUM; ++i)
            m_arrChannelSource[i].StopChannel();

        m_objTimer.reset();
        return USR_ERR_THREAD_STOP;
    }
    return USR_SUCCESS;
}

int ClientRobotRetrievalSource::CtrlBackup()
{
    int nCnt = 0;
    ushort nBackupChannel = 0;
    for (int i = 0; i < MAX_IPC_NUM; ++i)
    {
        ClientChannelRetrievalSource* pChannelSource = &m_arrChannelSource[i];
        if (RETRIEVAL_MODE_BACKUP != pChannelSource->GetBackupMode())
            continue;

        nBackupChannel = i + 1;
        if (!pChannelSource->IsBackupOver())
        {
            nCnt++;
            m_nCurrentBackupTime[i] = pChannelSource->GetBackupTime();
            NotifyPlaybackStatus(USR_SUCCESS, nBackupChannel);
        }
        else
        {
            m_nCurrentBackupTime[i] = m_nPlaybackEndTime;
            NotifyPlaybackStatus(USR_SUCCESS, nBackupChannel);
            pChannelSource->ReleaseConsumer();
            pChannelSource->StopChannel();
            m_nCurrentBackupTime[i] = 0;
            m_nLastPlayTime[i] = 0;
        }
        continue;
    }

    if (0 == nCnt)
    {
        MediaInfo("%s %d USR_ERR_THREAD_STOP\n", __FUNCTION__, __LINE__);
        DoStopAllPlayback();
        m_objTimer.reset();
        for (int i = 0; i < MAX_IPC_NUM; ++i)
        {
            PClientChannelRetrievalSource pChannelSource = &m_arrChannelSource[i];
            pChannelSource->ReleaseConsumer();
            pChannelSource->StopChannel();
        }
        m_bIsWorking = false;
        return USR_ERR_THREAD_STOP;
    }

    return USR_SUCCESS;
}

void ClientRobotRetrievalSource::Display()
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrChannelSource[i].SetDisplayTimestamp(m_nCurrentPlayTime);
}

void ClientRobotRetrievalSource::CalcPlayTime()
{
    m_nCurrentPlayTime += (INT64)(40 * m_fPlayRate);
}

void ClientRobotRetrievalSource::NotifyPlaybackStatus(int status, ushort channelID)
{
    if (NULL == m_cbPlaybackStatus)
        return;

    short index;
    if (0 >= channelID)
        index = 0;
    else
        index = channelID - 1;

    if (RETRIEVAL_MODE_PLAYBACK == m_nPlaybackMode)
    {
        if (USR_SUCCESS != status && status == m_nLastStatus[index])
            return;
    }

    m_nLastStatus[index] = status;
    if (USR_SUCCESS == status)
    {
        uint nCurrPlayTime = 0;
        INT64 nCheck = 0;
        if (0 == channelID)
        {
            nCurrPlayTime = (uint)(m_nCurrentPlayTime / Sec_2_Millisec);
            nCheck = m_nCurrentPlayTime * 10 / Sec_2_Millisec; //这里用double或者unsigned long会越界
            if (nCheck % 10 >= 5)
                nCurrPlayTime += 1;

            if (m_nLastPlayTime[index] == nCurrPlayTime)
                return;
        }
        else
        {
            nCurrPlayTime = (uint)(m_nCurrentBackupTime[index] / Sec_2_Millisec);
            nCheck = m_nCurrentBackupTime[index] * 10 / Sec_2_Millisec;
            if (nCheck % 10 >= 5)
                nCurrPlayTime += 1;

            if (m_nLastPlayTime[index] >= nCurrPlayTime)
                return;
        }
        m_nLastPlayTime[index] = nCurrPlayTime;
    }
    (*m_cbPlaybackStatus)(status, channelID, m_nLastPlayTime[index], m_dwUser);
    //char szSeconds[32] = { 0 };
    //unsOutputDebug("%s %lld %s\n", __FUNCTION__, m_nLastPlayTime, TcUnsTime::longTime2String(szSeconds, m_nLastPlayTime));
}

int ClientRobotRetrievalSource::DoAddPlayback(int channelID, TcUnsSocket& mediaSocket)
{
    ushort nDataChannel = 0;
    int nRet = m_Session.CreateDataChannel(mediaSocket, nDataChannel);
    if ( USR_SUCCESS != nRet)
        return nRet;

    uint nBeginTime = (uint)(m_nCurrentPlayTime / Sec_2_Millisec);
    uint nEndTime = (uint)(m_nPlaybackEndTime / Sec_2_Millisec);
    if (RETRIEVAL_MODE_BACKUP == m_nPlaybackMode)
        nRet = m_Session.StartChannelMedia(channelID, nDataChannel, m_nPlaybackBeginTime, m_nPlaybackEndTime);
    else
        nRet = m_Session.StartChannelMedia(channelID, nDataChannel, m_nCurrentPlayTime, m_nPlaybackEndTime);


    if ( USR_SUCCESS != nRet)
    {
        MediaInfo("%s StartChannelMedia %s/%d mode:%d failed:%s\n",
                  __FUNCTION__, m_sRobotID, channelID, m_nPlaybackMode, UnsStringError(nRet));
        if (RETRIEVAL_MODE_BACKUP == m_nPlaybackMode && USR_ERR_MEDIA_NO_DATA == nRet)
        {
            ClientChannelRetrievalSource* pChannelSource = &m_arrChannelSource[channelID - 1];
            pChannelSource->ReleaseConsumer();
            mediaSocket.Close();
            DoStopPlayback(channelID);
            m_CtrlThread->Start();
            return USR_ERR_THREAD_STOP;
        }
        mediaSocket.Close();
        return nRet;
    }
    m_CtrlThread->Start();
    return USR_SUCCESS;
}

int ClientRobotRetrievalSource::DoStopPlayback(int channelID)
{
    return m_Session.StopChannelMedia(channelID);
}
int ClientRobotRetrievalSource::DoStopAllPlayback()
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
    {
        m_nLastStatus[i] = 0;
        m_nLastPlayTime[i] = 0;
        m_nCurrentBackupTime[i] = 0;
    }
    m_Session.StopStorageRetrieval();
    m_Session.Close();
    return USR_SUCCESS;
}
int ClientRobotRetrievalSource::DoLocateTime(uint second, TsRetrievalLocateTime & retrievalLocteTime)
{
    int nRet = m_Session.LocateTime(second, retrievalLocteTime);
    if ( USR_SUCCESS != nRet)
        return nRet;

    return USR_SUCCESS;
}

int ClientRobotRetrievalSource::StartSession()
{
    if (m_Session.IsConnected())
        return USR_SUCCESS;

    int nRet = USR_SUCCESS;
    do
    {
        nRet = m_Session.Open();
        if ( USR_SUCCESS != nRet)
            break;

        nRet = m_Session.StartStorageRetrieval(m_sRobotID);
        if ( USR_SUCCESS != nRet)
            break;

        INT64 nFrameTimestamp = 0;
        nRet = m_Session.SetRetrievalRate(m_fPlayRate, nFrameTimestamp);
        if (USR_SUCCESS != nRet)
            break;
    }
    while (0);

    if (USR_SUCCESS != nRet)
        m_Session.Close();

    return nRet;
}