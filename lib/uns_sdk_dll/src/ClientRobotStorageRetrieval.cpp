#include "ClientRobotStorageRetrieval.h"
#include "USRError.h"
#include "TcUnsTime.h"

ClientRobotStorageRetrieval::ClientRobotStorageRetrieval(void)
    :RobotStorageRetrieval(false)
    ,m_nConnectInterval(5000)
    ,m_Session(ENM_MEDIA_CONSUMER)
{
}
ClientRobotStorageRetrieval::~ClientRobotStorageRetrieval(void)
{
}

ChannelStorageRetrieval* ClientRobotStorageRetrieval::GetChannelStorageRetrieval(int channelID)
{
    if (channelID <= 0 || channelID > MAX_IPC_NUM)
        return NULL;

    return &m_arrChannelStorageRetrieval[channelID -1];
}


void ClientRobotStorageRetrieval::SetUnsAddr(const char* unsIP, const int unsPort)
{
    m_Session.SetUnsAddr(unsIP, unsPort);
}

void ClientRobotStorageRetrieval::SetLoginUser(const char* name, const char* pwd)
{
    m_Session.SetLoginUser(name, pwd);
}

void ClientRobotStorageRetrieval::SetTimeout(int timeout)
{
    m_Session.SetTimeout(timeout);
}

void ClientRobotStorageRetrieval::SetConnectInterval(int interval)
{
    m_nConnectInterval = interval;
}

int ClientRobotStorageRetrieval::DoSetRate(float rate, INT64& frameTimestamp)
{
    return m_Session.SetRetrievalRate(rate, frameTimestamp);
}

int ClientRobotStorageRetrieval::DoAddPlayback(int channelID)
{
    TcUnsSocket mediaSocket;
    ushort nDataChannel = 0;
    int nRet = m_Session.CreateDataChannel(mediaSocket, nDataChannel);
    if ( USR_SUCCESS != nRet)
    	return nRet;

    uint nBeginTime = (uint)(m_nCurrentPlayTime / Sec_2_Millisec);
    uint nEndTime = (uint)(m_nPlaybackEndTime / Sec_2_Millisec);
    nRet = m_Session.StartChannelMedia(channelID, nDataChannel, nBeginTime, nEndTime);
    if ( USR_SUCCESS != nRet)
    {
        mediaSocket.Close();
    	return nRet;
    }

    PClientChannelStorageRetrieval pChRetrieval = (PClientChannelStorageRetrieval)GetChannelStorageRetrieval(channelID);
    pChRetrieval->SetSocket(mediaSocket);
    //pChRetrieval->OpenSource(m_nCurrentPlayTime, m_nPlaybackEndTime);
    //TcUnsTime::Wait(500);
    return USR_SUCCESS;
}
int ClientRobotStorageRetrieval::DoStopPlayback(int channelID)
{
    return m_Session.StopChannelMedia(channelID);
}
int ClientRobotStorageRetrieval::DoStopAllPlayback()
{
    m_Session.StopStorageRetrieval();
    m_Session.Close();
    return USR_SUCCESS;
}
int ClientRobotStorageRetrieval::DoLocateTime(uint second, TsRetrievalLocateTime& retrievalLocteTime)
{
    int nRet = m_Session.LocateTime(second, retrievalLocteTime);
    if ( USR_SUCCESS != nRet)
    	return nRet;

    //TcUnsTime::Wait(500);
    return USR_SUCCESS;
}
int ClientRobotStorageRetrieval::DoPause()
{
    return m_Session.Pause();
}
int ClientRobotStorageRetrieval::DoPlayNextFrame()
{
    return m_Session.PlayNextFrame();
}

int ClientRobotStorageRetrieval::DoBeginBrowse()
{
    return m_Session.BeginBrowse();
}
int ClientRobotStorageRetrieval::DoBrowse(uint browseSecond)
{
    return m_Session.Browse(browseSecond);
}
int ClientRobotStorageRetrieval::DoEndBrowse()
{
    return m_Session.EndBrowse();
}
int ClientRobotStorageRetrieval::DoReset()
{
    return 0;
}

int ClientRobotStorageRetrieval::DoStartCtrl()
{
    m_CtrlThread->SetRunInterval(1000);
    return RobotStorageRetrieval::DoStartCtrl();
}

int ClientRobotStorageRetrieval::DoRunCtrl()
{
    if (m_Session.IsConnected())
    {
        m_Session.Heartbeat();
        return USR_SUCCESS;
    }

    int nRet = USR_SUCCESS;
    do 
    {
        int nRet = m_Session.Open();
        if ( USR_SUCCESS != nRet)
            break;

        nRet = m_Session.StartStorageRetrieval(m_sRobotID);
        if ( USR_SUCCESS != nRet)
            break;

        uint nBeginTime = (uint)(m_nPlaybackBeginTime/Sec_2_Millisec);
        uint nEndTime = (uint)(m_nPlaybackEndTime/Sec_2_Millisec);

        nRet = m_Session.SetRetrievalTime(nBeginTime, nEndTime);
        if ( USR_SUCCESS != nRet)
            break;

        INT64 beginTime = (INT64)nBeginTime * 1000;
        printf("%s %d SetRetrievalTime:%lld\n", __FUNCTION__, __LINE__, beginTime);
        nRet = m_Session.SetSkipBlankSpaceFlag(m_bSkipBlankSpace);
        if ( USR_SUCCESS != nRet)
            break;

        INT64 nFrameTimestamp = 0;
        nRet = m_Session.SetRetrievalRate(m_fPlayRate, nFrameTimestamp);
        if ( USR_SUCCESS != nRet)
            break;
    } while (0);

    if (USR_SUCCESS != nRet)
    {
        NotifyPlaybackStatus(nRet);
        m_Session.Close();
        TcUnsTime::Wait(m_nConnectInterval);
    }

    return nRet;
}
