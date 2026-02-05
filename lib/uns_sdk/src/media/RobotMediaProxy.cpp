#include "RobotMediaProxy.h"
#include "TcUnsTime.h"
#include "USRError.h"
#include "CommandConst.h"

RobotMediaProxy* RobotMediaProxy::GetInstance()
{
    static RobotMediaProxy mgr;
    return &mgr;
}

RobotMediaProxy::RobotMediaProxy(void)
    : m_nTimeOut(5000)
    , m_nConnectInterval(5000)
    , m_nSeq(0)
    , m_pszFrameData(NULL)
    , m_nBuffSize(0)
    , m_bOpen(false)
{
    memset(&m_LoginInfo, 0, sizeof(TsLoginInfo));
}

RobotMediaProxy::~RobotMediaProxy(void)
{
    if (m_pszFrameData != NULL)
        delete[] m_pszFrameData;
}

void RobotMediaProxy::SetUnsAddr(const char* unsIP, const int unsPort)
{
    m_AccessAddr.SetIP(unsIP);
    m_AccessAddr.SetPORT(unsPort);

    m_MediaAddr.SetIP(unsIP);
}
void RobotMediaProxy::SetUserInfo(const char* userID, const char* pwd, const char* robotID)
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

void RobotMediaProxy::SetTimeout(int timeout)
{
    m_nTimeOut = timeout;
}

int RobotMediaProxy::Login()
{
    int nRet = m_Socket.Open();
    if ( USR_SUCCESS != nRet)
        return nRet;

    nRet = m_Socket.Connect(m_AccessAddr.GetIP(), m_AccessAddr.GetPORT(), m_nTimeOut);
    if ( USR_SUCCESS != nRet)
    {
        m_Socket.Close();
        return nRet;
    }

    TsLoginRequestCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(m_LoginInfo);

    TsLoginResponseCmd respCmd(0);
    m_CmdProxy.SetSocket(&m_Socket);
    nRet = m_CmdProxy.SendAndRecvSimple((const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
    {
        m_Socket.Close();
        return nRet;
    }

    m_MediaAddr.SetPORT(respCmd.nMediaPort);
    return USR_SUCCESS;
}
int RobotMediaProxy::Logout()
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_LOGOUT, m_nSeq++);

    TsSimpleResponseCmd respCmd;
    m_CmdProxy.SetSocket(&m_Socket);
    int nRet = m_CmdProxy.SendAndRecvSimple((const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd));
    m_Socket.Close();
    return USR_SUCCESS;
}

int RobotMediaProxy::StartMediaProxy()
{
    int nRet = Login();
    if (USR_SUCCESS != nRet)
        return nRet;
    TsStartMediaProxyCmd reqCmd(m_nSeq++);
    TsSimpleResponseCmd reqseCmd;
    reqCmd.SetCmdParam(m_MediaChannelInfo);
    m_CmdProxy.SendAndRecvSimple((const char*)&reqCmd, sizeof(reqCmd), (char*)&reqseCmd, sizeof(reqseCmd), 100);
    Logout();
    m_bOpen = true;
    return USR_SUCCESS;
}
int RobotMediaProxy::StopMediaProxy()
{
    int nRet = Login();
    if (USR_SUCCESS != nRet)
        return nRet;
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_STOP_MEDIE_PROXY, m_nSeq++);
    TsSimpleResponseCmd reqseCmd;
    m_CmdProxy.SendAndRecvSimple((const char* )&reqCmd, sizeof(reqCmd), (char* )&reqseCmd, sizeof(reqseCmd), 100);
    Logout();
    m_bOpen = false;
    return USR_SUCCESS;
}

int RobotMediaProxy::Snapshot(ushort channelID, ushort streamID, TsMediaFrame& mediaFrame, unsigned short timeout)
{
    int nRet = Login();
    if (USR_SUCCESS != nRet)
        return nRet;
    TsSnapshotCtrlCmd reqCmd(m_nSeq++);
    TsMediaSourceID mdiadSourID;
    mdiadSourID.nChannelID = channelID;
    memcpy(&mdiadSourID.sRobotID, m_MediaChannelInfo.sRobotID, sizeof(mdiadSourID.sRobotID));
    mdiadSourID.nStreamID = streamID;
    reqCmd.SetCmdParam(mdiadSourID, ENM_START_SNAPSHOT, NULL);

    TsSnapshotResponseCmd respCmd(0);

    //接收数据帧头信息
    nRet = m_CmdProxy.SendData((const char* )&reqCmd, sizeof(reqCmd), timeout * 1000);
    if (nRet != USR_SUCCESS)
        return nRet;

    nRet = m_CmdProxy.RecvData((char*)&respCmd, sizeof(TsSnapshotResponseCmd), sizeof(TsSnapshotResponseCmd), timeout * 1000);
    if ( USR_SUCCESS != nRet)
        return nRet;

    LOCK_UNSMUTEX(m_mutex);
    uint nDataLength = respCmd.tsMediaFrameHead.nDataLength;
    if (nDataLength > m_nBuffSize)
    {
        if (NULL != m_pszFrameData)
            delete [] m_pszFrameData;

        m_nBuffSize = (nDataLength / CACHE_512K + 1) * CACHE_512K;
        m_pszFrameData = new char[m_nBuffSize];
    }

    nRet = m_CmdProxy.RecvData(m_pszFrameData, m_nBuffSize, nDataLength, timeout * 1000);
    if (nRet != USR_SUCCESS)
        return nRet;

    memcpy(&mediaFrame.tsMediaFrameHead, &respCmd.tsMediaFrameHead, CST_MEDIA_FRAME_HEAD_LEN);
    mediaFrame.pszData = m_pszFrameData;

    Logout();
    return USR_SUCCESS;
}

void RobotMediaProxy::SetMediaChannel(const TsMediaChannelInfo& channelInfo)
{
    memcpy(&m_MediaChannelInfo, &channelInfo, sizeof(channelInfo));
}

bool RobotMediaProxy::IsOpen()
{
    return m_bOpen;
}