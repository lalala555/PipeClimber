#include "ClientMediaSourceMgr.h"
#include "USRError.h"
#include "UnsOutputDebug.h"

ClientMediaSourceMgr::ClientMediaSourceMgr(void)
    :m_session(ENM_MEDIA_CONSUMER)
{
    m_robotMediaSource.SetMediaSensitivity(10);
    m_robotMediaSource.SetStreamKeeping(false);
    m_robotMediaSource.SetConnectInterval(3000);
    m_robotMediaSource.SetCBConnect(&CBConnectIPC, &CBDisconnectIPC, (ulong)this);
    m_session.SetHeartbeatInterval(30);
}

ClientMediaSourceMgr::~ClientMediaSourceMgr(void)
{
}

ClientMediaSourceMgr* ClientMediaSourceMgr::GetInstance()
{
    static ClientMediaSourceMgr mgr;
    return &mgr;
}

bool ClientMediaSourceMgr::AfterThreadStop()
{
    IMediaSourceMgrV2::AfterThreadStop();
    DisconnectSession(true);
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    return true;
}

void ClientMediaSourceMgr::SetMediaSensitivity(ushort sencond)
{
    m_robotMediaSource.SetMediaSensitivity(sencond);
}
void ClientMediaSourceMgr::SetStreamKeeping(bool keepingFlag)
{
    m_robotMediaSource.SetStreamKeeping(keepingFlag);
}

void ClientMediaSourceMgr::SetRobotInfo(const char* robotID, int cameraNum)
{
    m_robotMediaSource.SetRobotInfo(robotID, cameraNum);
}

const char* ClientMediaSourceMgr::GetRobotID()
{
    return m_robotMediaSource.GetRobotID();
}

void ClientMediaSourceMgr::SetMediaStatus(const TsRobotMediaStatus& mediaStatus)
{
    LOCK_UNSMUTEX(m_mutex);
    if (0 != strcmp(m_robotMediaSource.GetRobotID(), mediaStatus.szRobotID))
        return;

    memcpy(&m_mediaStatus, &mediaStatus, sizeof(TsRobotMediaStatus));
}

void ClientMediaSourceMgr::SetUnsAddr(const char* unsIP, const int unsPort)
{
    m_session.SetUnsAddr(unsIP, unsPort);
}

void ClientMediaSourceMgr::SetLoginUser(const char* name, const char* pwd)
{
    m_session.SetLoginUser(name, pwd);
}

void ClientMediaSourceMgr::SetTimeout(int timeout)
{
    m_session.SetTimeout(timeout);
}

void ClientMediaSourceMgr::SetConnectInterval(ushort intervalMsec)
{
    m_robotMediaSource.SetConnectInterval(intervalMsec);
}

int ClientMediaSourceMgr::StartTalkback(int channelID, int streamID)
{
    TsMediaSourceID mediaSourceID;
    UNS_ZERO(mediaSourceID);
    strcpy(mediaSourceID.sRobotID, m_robotMediaSource.GetRobotID());
    mediaSourceID.nChannelID = channelID;
    mediaSourceID.nStreamID = streamID;

    LOCK_UNSMUTEX(m_mutex);
    int nRet = ConnectSession();
    if (USR_SUCCESS != nRet)
        return nRet;

    nRet = m_session.StartTalkback(mediaSourceID, m_robotMediaSource.GetConsumerID(channelID));
    if (USR_SUCCESS != nRet)
        return nRet;

    TcUnsThread::Start();
    return USR_SUCCESS;
}
int ClientMediaSourceMgr::StopTalkback(int channelID, int streamID)
{
    TsMediaSourceID mediaSourceID;
    UNS_ZERO(mediaSourceID);
    strcpy(mediaSourceID.sRobotID, m_robotMediaSource.GetRobotID());
    mediaSourceID.nChannelID = channelID;
    mediaSourceID.nStreamID = streamID;

    LOCK_UNSMUTEX(m_mutex);
    int nRet = ConnectSession();
    if (USR_SUCCESS != nRet)
        return nRet;

    nRet = m_session.StopTalkback(mediaSourceID, m_robotMediaSource.GetConsumerID(channelID));
    if (USR_SUCCESS != nRet)
        return nRet;

    TcUnsThread::Start();
    return USR_SUCCESS;
}

PIRobotMediaSource ClientMediaSourceMgr::GetMediaSource(const char* robotID)
{
    if (NULL == robotID)
        return NULL;

    if (0 != strcmp(robotID, m_robotMediaSource.GetRobotID()))
        return NULL;

    return &m_robotMediaSource;
}

void ClientMediaSourceMgr::CheckMediaSource()
{
    DisconnectSession(false);
}

int ClientMediaSourceMgr::CBConnectIPC(TsMediaSourceID& mediaSourceID, TcUnsSocket& mediaSocket, ushort& consumerID, ulong dwUser)
{
    ClientMediaSourceMgr* pMgr = (ClientMediaSourceMgr*)dwUser;
    return pMgr->ConnectIPC(mediaSourceID, mediaSocket, consumerID);
}
int ClientMediaSourceMgr::CBDisconnectIPC(ushort consumerID, ulong dwUser)
{
    ClientMediaSourceMgr* pMgr = (ClientMediaSourceMgr*)dwUser;
    return pMgr->DisconnectIPC(consumerID);
}

int ClientMediaSourceMgr::ConnectIPC(TsMediaSourceID& mediaSourceID, TcUnsSocket& mediaSocket, ushort& consumerID)
{
    LOCK_UNSMUTEX(m_mutex);
    if (0 != strcmp(m_mediaStatus.szRobotID, mediaSourceID.sRobotID))
        return USR_ERR_DVS_NOT_READY;

    if (USR_SUCCESS != m_mediaStatus.arrStatus[mediaSourceID.nChannelID - 1].nMediaStatus)
        return USR_ERR_DVS_NOT_READY;

    int nRet = ConnectSession();
    if ( USR_SUCCESS != nRet)
    	return nRet;

    unsigned short nDataChannelID = 0;
    nRet = m_session.CreateDataChannel(mediaSocket, nDataChannelID);
    if ( USR_SUCCESS != nRet )
        return nRet;

    nRet = m_session.StartLivePriview(mediaSourceID, nDataChannelID, consumerID);
    if ( USR_SUCCESS != nRet)
    {
        mediaSocket.Close();
    	return nRet;
    }

    return USR_SUCCESS;
}
int ClientMediaSourceMgr::DisconnectIPC(ushort consumerID)
{
    LOCK_UNSMUTEX(m_mutex);
    int nRet = ConnectSession();
    if ( USR_SUCCESS != nRet)
    	return nRet;

    nRet = m_session.StopLivePriview(consumerID);
    if ( USR_SUCCESS != nRet)
    	return nRet;

    return USR_SUCCESS;
}

int ClientMediaSourceMgr::ConnectSession()
{
    if (m_session.IsConnected())
        return USR_SUCCESS;

    return m_session.Open();
}
void ClientMediaSourceMgr::DisconnectSession(bool force)
{
    LOCK_UNSMUTEX(m_mutex);
    if (!m_session.IsConnected())
        return;

    if (!force)
    {
        ushort nCheckCount = 0;
        m_session.Heartbeat(nCheckCount);
        if (nCheckCount < 20)
            return;
        unsOutputDebug("%s %d %s nCheckCount=%d\n", __FILE__, __LINE__, __FUNCTION__, nCheckCount);
    }

    m_session.Close();
}
