#include "RobotRemoteConsumerMgr.h"
//#include "RobotMediaSourceMgr.h"
#include "RtspMediaSourceMgrV2.h"
#include "TcUnsTime.h"
#include "USRError.h"
#include "BaseLogger.h"

RobotRemoteConsumerMgr* RobotRemoteConsumerMgr::GetInstance()
{
    static RobotRemoteConsumerMgr mgr;
    return &mgr;
}

RobotRemoteConsumerMgr::RobotRemoteConsumerMgr(void)
    : TcUnsThread("RobotRemoteConsumerMgr")
    , m_nTimeOut(5000)
    , m_nConnectInterval(5000)
    , m_bLogin(false)
    , m_nCameraNum(0)
    , m_nSeq(0)
{
    memset(&m_LoginInfo, 0, sizeof(TsLoginInfo));
    memset(&m_sRobotID, 0, ROBOT_ID_LEN);

    //m_pMediaSourceMgr = RobotMediaSourceMgr::GetInstance();
    m_pMediaSourceMgr = RtspMediaSourceMgrV2::GetInstance();
}

RobotRemoteConsumerMgr::~RobotRemoteConsumerMgr(void)
{
}

void RobotRemoteConsumerMgr::SetUnsAddr(const char* unsIP, const int unsPort)
{
    m_AccessAddr.SetIP(unsIP);
    m_AccessAddr.SetPORT(unsPort);

    m_MediaAddr.SetIP(unsIP);
}
void RobotRemoteConsumerMgr::SetUserInfo(const char* userID, const char* pwd, const char* robotID)
{
    if (NULL == userID || NULL == pwd)
        return ;

    if (strlen(userID) >= MAX_USER_ID_LEN || strlen(pwd) >= MAX_PWD_LEN || strlen(robotID) >= ROBOT_ID_LEN)
        return ;

    strcpy(m_LoginInfo.sUser, userID);
    strcpy(m_LoginInfo.sPwd, pwd);
    strcpy(m_LoginInfo.sDvsID, robotID);
    m_LoginInfo.nDvsType = ENM_MEDIA_PRODUCER;
}
void RobotRemoteConsumerMgr::SetRobotInfo(const char* robotID, unsigned short cameraNum)
{
    strcpy(m_sRobotID, robotID);
    m_nCameraNum = cameraNum;
}

void RobotRemoteConsumerMgr::SetTimeout(int timeout)
{
    m_nTimeOut = timeout;
}

void RobotRemoteConsumerMgr::SetConnectInterval(int interval)
{
    m_nConnectInterval = interval;
}

void RobotRemoteConsumerMgr::SetMediaSourceMgr(PIMediaSourceMgrV2 pMediaSourceMgr)
{
    m_pMediaSourceMgr = pMediaSourceMgr;
}

bool RobotRemoteConsumerMgr::BeforeThreadStart()
{
    m_pMediaSourceMgr->SetStreamKeeping(true);

    TsMediaSourceID mediaSourceID;
    strcpy(mediaSourceID.sRobotID, m_sRobotID);
    mediaSourceID.nChannelID = 0;
    mediaSourceID.nStreamID = 0;

    for (int i = 1; i <= m_nCameraNum; ++i)
    {
        mediaSourceID.nChannelID = i;
        m_pMediaSourceMgr->InitMedia(mediaSourceID, NULL);
    }

    return TcUnsThread::BeforeThreadStart();
}
bool RobotRemoteConsumerMgr::AfterThreadStop()
{
    int nRet = Login();

    for (int i = 0; i < m_nCameraNum; ++i)
    {
        RemoteConsumer* pConsumer = &m_arrConsumer[i];
        if (ENM_CONSUMER_IDLE == pConsumer->GetStatus())
            continue;

        //注销消费者
        m_pMediaSourceMgr->UninitMedia(pConsumer->GetMediaSourceID(), pConsumer->GetConsumerID());

        //登录成功后注销
        if (USR_SUCCESS == nRet)
        {
            TsStopLivePreviewCmd reqCmd(m_nSeq++);
            reqCmd.nConsumerID = 0;
            memcpy(&reqCmd.tsMediaSourceID, &(pConsumer->GetMediaSourceID()), sizeof(reqCmd.tsMediaSourceID));

            TsSimpleResponseCmd respCmd;
            CmdCommunicating(m_Socket, (const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd));
        }
        pConsumer->Reset();
    }

    Logout();
   // uns_printf("RobotRemoteConsumerMgr Stop\n");
    return TcUnsThread::AfterThreadStop();
}

int RobotRemoteConsumerMgr::Thread()
{
    TsRobotMediaStatus mediaStatus;
    m_pMediaSourceMgr->GetMediaStatus(m_sRobotID, mediaStatus);

    int nCnt = 0;
    for (int i = 0; i < m_nCameraNum; ++i)
    {
        //视频通道断流
        if (USR_SUCCESS == mediaStatus.arrStatus[i].nMediaStatus)
            continue;

        nCnt++;

        ushort nChannelID = mediaStatus.arrStatus[i].nChannelID;

//        uns_printf("stop channid:%d cnt:%d\n", nChannelID, nCnt);

        //视频正在消费
        if (ENM_CONSUMER_IDLE == m_arrConsumer[nChannelID - 1].GetStatus())
            continue;

        //关闭远程
        TsMediaSourceID mediaSourceID;
        strcpy(mediaSourceID.sRobotID, m_sRobotID);
        mediaSourceID.nChannelID = nChannelID;
        mediaSourceID.nStreamID = 0;
        int nRet = Login();
        if (USR_SUCCESS != nRet)
            continue;

        StopLivePreview(mediaSourceID);
        m_pMediaSourceMgr->UninitMedia(mediaSourceID, m_arrConsumer[nChannelID - 1].GetConsumerID());
        m_arrConsumer[nChannelID - 1].Reset();
    }
    if (nCnt == m_nCameraNum)
    {
        Logout();
        TcUnsTime::Wait(m_nTimeOut);
        return USR_SUCCESS;
    }
    nCnt = 0;
    for (int i = 0; i < m_nCameraNum; ++i)
    {
        //视频通道断流
        if (USR_SUCCESS != mediaStatus.arrStatus[i].nMediaStatus)
            continue;

        ushort nChannelID = mediaStatus.arrStatus[i].nChannelID;
        if (ENM_CONSUMER_READY == m_arrConsumer[nChannelID - 1].GetStatus())
        {
            nCnt++;
            continue;
        }

        TsMediaSourceID mediaSourceID;
        strcpy(mediaSourceID.sRobotID, m_sRobotID);
        mediaSourceID.nChannelID = nChannelID;
        mediaSourceID.nStreamID = 0;
        if (ENM_CONSUMER_IDLE != m_arrConsumer[nChannelID - 1].GetStatus())
        {
            m_pMediaSourceMgr->UninitMedia(mediaSourceID, m_arrConsumer[nChannelID - 1].GetConsumerID());
            m_arrConsumer[nChannelID - 1].Reset();
        }

        int nRet = Login();
        if (USR_SUCCESS != nRet)
        {
            TcUnsTime::Wait(1000);
            return USR_SUCCESS;
        }

        TcUnsSocket mediaSocket;
        unsigned short nDataChannel = 0;
        nRet = CreateDataChannel(mediaSocket, m_MediaAddr, nDataChannel);
      //  uns_printf("CreateDataChannel  nRet:%d nDataChannel:%d\n", nRet, nDataChannel);
        if (USR_SUCCESS != nRet)
            continue;

        nRet = StartLivePreview(mediaSourceID, nDataChannel);
        if (USR_SUCCESS != nRet)
        {
            nCnt++;
            uns_printf("StartLivePreview failed nRet:%d nDataChannel:%d\n", nRet, nDataChannel);
            mediaSocket.Close();
            continue;
        }

        RemoteConsumer* pConsumer = &m_arrConsumer[nChannelID - 1];
        pConsumer->SetSocket(mediaSocket);
        pConsumer->SetMediaSourceID(mediaSourceID);
        nRet = m_pMediaSourceMgr->InitMedia(mediaSourceID, pConsumer);
        if (USR_SUCCESS != nRet)
        {
            mediaSocket.Close();
            continue;
        }
        nCnt++;
    //    uns_printf("start channid:%d cnt:%d\n", nChannelID, nCnt);
    }
    if (nCnt == m_nCameraNum)
    {
        Logout();
        TcUnsTime::Wait(m_nTimeOut);
        return USR_SUCCESS;
    }

    TcUnsTime::Wait(1000);
    return USR_SUCCESS;
}

int RobotRemoteConsumerMgr::Login()
{
    if (m_bLogin)
        return USR_SUCCESS;

    int nRet = m_Socket.Open();
    if ( USR_SUCCESS != nRet)
        return nRet;

    nRet = m_Socket.Connect(m_AccessAddr.GetIP(), m_AccessAddr.GetPORT(), m_nTimeOut);
    if ( USR_SUCCESS != nRet)
    {
        m_Socket.Close();
        return nRet;
    }
    m_CmdProxy.SetSocket(&m_Socket);

    TsLoginRequestCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(m_LoginInfo);

    TsLoginResponseCmd respCmd(0);
    nRet = CmdCommunicating(m_Socket, (const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
    {
        m_Socket.Close();
        return nRet;
    }

    m_MediaAddr.SetPORT(respCmd.nMediaPort);
    m_bLogin = true;
    return USR_SUCCESS;
}
int RobotRemoteConsumerMgr::Logout()
{
    if (!m_bLogin)
        return USR_SUCCESS;

    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_LOGOUT, m_nSeq++);

    TsSimpleResponseCmd respCmd;
    int nRet = CmdCommunicating(m_Socket, (const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd));
    m_Socket.Close();
    m_bLogin = false;

    return USR_SUCCESS;
}

int RobotRemoteConsumerMgr::CmdCommunicating(TcUnsSocket& p_socket, const char* reqCmd, unsigned short reqCmdLen, char* respCmd, unsigned short respCmdSize)
{
    m_CmdProxy.SetSocket(&p_socket);
    return m_CmdProxy.SendAndRecvSimple(reqCmd, reqCmdLen, respCmd, respCmdSize, m_nTimeOut);
}

int RobotRemoteConsumerMgr::CreateDataChannel(TcUnsSocket& mediaSocket, const TcInetAddr& mediaServerAddr, unsigned short& dataChannelID)
{
    int nRet = mediaSocket.Open();
    if ( USR_SUCCESS != nRet)
        return nRet;

    nRet = mediaSocket.Connect(mediaServerAddr.GetIP(), mediaServerAddr.GetPORT(), m_nTimeOut);
    if ( USR_SUCCESS != nRet)
    {
        mediaSocket.Close();
        return nRet;
    }

    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_CREATE_DATA_CHANNEL, m_nSeq++);

    TsCreateDataChannelResponseCmd respCmd(0);
    nRet = CmdCommunicating(mediaSocket, (const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
    {
        mediaSocket.Close();
        return nRet;
    }
    dataChannelID = respCmd.nDataChannelID;
    mediaSocket.SetRecvBuffSize(CACHE_1M);

    return USR_SUCCESS;
}
int RobotRemoteConsumerMgr::StartLivePreview(const TsMediaSourceID& mediaSourceID, unsigned short dataChannelID)
{
    TsStartLivePreviewCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(mediaSourceID, dataChannelID);

    TsStartLivePreviewResponseCmd respCmd(0);
    int nRet = CmdCommunicating(m_Socket, (const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;
    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    return USR_SUCCESS;
}
int RobotRemoteConsumerMgr::StopLivePreview(const TsMediaSourceID& mediaSourceID)
{
    TsStopLivePreviewCmd reqCmd(m_nSeq++);
    reqCmd.nConsumerID = 0;
    memcpy(&reqCmd.tsMediaSourceID, &mediaSourceID, sizeof(mediaSourceID));

    TsSimpleResponseCmd respCmd;
    int nRet = CmdCommunicating(m_Socket, (const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    return USR_SUCCESS;
}

int RobotRemoteConsumerMgr::StartTalkback(int channelID)
{
    RemoteConsumer* pConsumer = NULL;
    for (int i = 0; i < MAX_IPC_NUM; ++i)
    {
        pConsumer = &m_arrConsumer[i];
        if (pConsumer->GetMediaSourceID().nChannelID != channelID)
            continue;

        if (ENM_CONSUMER_READY != pConsumer->GetStatus())
            return USR_ERR_SYS_NOT_READY;

        return pConsumer->StartTalkback();
    }

    return USR_ERR_SYS_NOT_FOUND;
}
int RobotRemoteConsumerMgr::StopTalkback(int channelID)
{
    RemoteConsumer* pConsumer = NULL;
    for (int i = 0; i < MAX_IPC_NUM; ++i)
    {
        pConsumer = &m_arrConsumer[i];
        if (pConsumer->GetMediaSourceID().nChannelID != channelID)
            continue;

        if (ENM_CONSUMER_READY != pConsumer->GetStatus())
            return USR_SUCCESS;

        return pConsumer->StopTalkback();
    }

    return USR_ERR_SYS_NOT_FOUND;
}
