#include "ClientSdkSession.h"
#include "USRError.h"
#include "TsUnsCommand.h"
#include <string.h>
#include "CommandConst.h"
#include "TcUnsTime.h"
#include "UnsOutputDebug.h"
#include "UnsVersionTool.h"
#include "UnsSerializationTool.h"
#include "BaseLogger.h"
#include "cJSON.h"
ClientSdkSession::ClientSdkSession(const TeDvsType dvsType)
    : m_nTimeOut(5000)
      //,m_nConnectInterval(5000)
    , m_ConnectStatus(ENM_CONNECT_IDLE)
    , m_nMediaPort(0)
    , m_nHeartbeatInterval(10)
    , m_MsgHandler(NULL)
    , m_DownloadTourReportSession(NULL)
    , m_nSeq(0)
    , m_nLanguegeType(0)
{
    memset(&m_LoginInfo, 0, sizeof(TsLoginInfo));
    m_LoginInfo.nDvsType = dvsType;
    if (ENM_DVS_CLIENT == dvsType)
    {
        m_MsgHandler = new TcClientMsgHandler();
        m_DownloadTourReportSession = new DownloadTourReportSession();
    }
}

ClientSdkSession::~ClientSdkSession(void)
{
    if (NULL != m_MsgHandler)
    {
        m_MsgHandler->Stop();
        delete m_MsgHandler;
        m_MsgHandler = NULL;
    }

    if (NULL != m_DownloadTourReportSession)
    {
        m_DownloadTourReportSession->Stop();
        delete m_DownloadTourReportSession;
        m_DownloadTourReportSession = NULL;
    }
}
void ClientSdkSession::SetUnsAddr(const char* unsIP, const int unsPort)
{
    m_AccessAddr.SetIP(unsIP);
    m_AccessAddr.SetPORT(unsPort);
}
void ClientSdkSession::SetLoginUser(const char* userID, const char* pwd)
{
    if (NULL == userID || NULL == pwd)
        return ;

    if (strlen(userID) >= MAX_USER_ID_LEN || strlen(pwd) >= MAX_PWD_LEN)
        return ;

    strcpy(m_LoginInfo.sUser, userID);
    strcpy(m_LoginInfo.sPwd, pwd);
    //m_LoginInfo.nDvsType = dvsType;
    memset(m_LoginInfo.sDvsID, 0, ROBOT_ID_LEN);
}

void ClientSdkSession::SetTimeout(int timeout)
{
    m_nTimeOut = timeout;
}

void ClientSdkSession::SetHeartbeatInterval(ushort interval)
{
    m_nHeartbeatInterval = interval;
}

void ClientSdkSession::SetCallbackHandleMessage(funcCallbackHandleMessage cbFunc, unsigned long dwUser)
{
    if (NULL == m_MsgHandler)
        return ;
    m_MsgHandler->SetCallbackHandleMessage(cbFunc, dwUser);
}

int ClientSdkSession::Open()
{
    return Login();
}
void ClientSdkSession::Close()
{
    if (ENM_CONNECTED != m_ConnectStatus)
        return ;

    StopMsgTransmit();
    Logout();
    m_ConnectStatus = ENM_CONNECT_IDLE;
}

int ClientSdkSession::Login()
{
    LOCK_UNSMUTEX(m_mutex);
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
    nRet = m_CmdProxy.SendAndRecvSimple((const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd), m_nTimeOut);
    if (USR_SUCCESS != nRet)
    {
        m_Socket.Close();
        return nRet;
    }

    m_nMediaPort = respCmd.nMediaPort;
    m_ConnectStatus = ENM_CONNECTED;
    unsOutputDebug("Login %s:%d success\n", m_AccessAddr.GetIP(), m_AccessAddr.GetPORT());
    return USR_SUCCESS;
}

int ClientSdkSession::Logout()
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_LOGOUT, m_nSeq++);

    AddSimpleJob(&reqCmd, sizeof(reqCmd));
    m_Socket.Close();
    unsOutputDebug("Logout %s:%d success\n", m_AccessAddr.GetIP(), m_AccessAddr.GetPORT());
    return USR_SUCCESS;
}

bool ClientSdkSession::IsConnected()
{
    if (ENM_CONNECTED != m_ConnectStatus)
        return false;

    return true;
}

int ClientSdkSession::AddRoleInfo(const TsRoleInfo& roleInfo, uint& roleID)
{
    TsAddRoleInfoCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(roleInfo);

    TsAddRoleInfoResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    roleID = respCmd.nRoleID;
    return USR_SUCCESS;
}
int ClientSdkSession::GetRoleInfo(uint roleID, TsRoleInfo& roleInfo)
{
    TsGetRoleInfoCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_SELECTED;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    uint* pRoleID = (uint*)(reqCmd.tsQueryCondition.arrQueryParam);
    *pRoleID = roleID;

    TsGetRoleInfoResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    if (0 == respCmd.tsQueryResult.nNum)
        return USR_ERR_SYS_NOT_FOUND;

    memcpy(&roleInfo, respCmd.tsQueryResult.arrRoleInfo, sizeof(TsRoleInfo));
    return USR_SUCCESS;
}
int ClientSdkSession::GetRoleInfo(ushort queryPos, TsRoleInfoQueryResult& queryResult)
{
    TsGetRoleInfoCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = queryPos;

    TsGetRoleInfoResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &(respCmd.tsQueryResult), sizeof(TsRoleInfoQueryResult));
    return USR_SUCCESS;
}
int ClientSdkSession::SetRoleInfo(const TsRoleInfo& roleInfo)
{
    TsSetRoleInfoCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(roleInfo);
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::DeleteRoleInfo(uint roleID)
{
    TsDeleteRoleInfoCmd reqCmd(m_nSeq++);
    reqCmd.nRoleID = roleID;
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::SetRolePrivilege(const TsRolePrivilege& rolePrivilege)
{
    TsSetRolePrivilegeCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(rolePrivilege);
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::GetRolePrivilege(uint roleID, TsRolePrivilege& rolePrivilege)
{
    TsGetRolePrivilegeCmd reqCmd(m_nSeq++);
    reqCmd.nRoleID = roleID;

    TsGetRolePrivilegeResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&rolePrivilege, &respCmd.tsRolePrivilege, sizeof(TsRolePrivilege));
    return USR_SUCCESS;
}

int ClientSdkSession::IsUserExisted(const char* userID, uchar& existedFlag)
{
    TsCheckUserExistedCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(userID);

    TsCheckUserExistedResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    existedFlag = respCmd.nExistedFlag;
    return USR_SUCCESS;
}
int ClientSdkSession::AddUserInfo(const TsUserInfo& userInfo)
{
    TsAddUserInfoCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(userInfo);
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::GetUserInfo(const char* userID, TsUserInfo& userInfo)
{
    TsGetUserInfoCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_SELECTED;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    char* pszName = (char*)(reqCmd.tsQueryCondition.arrQueryParam);
    strcpy(pszName, userID);

    TsGetUserInfoResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    if (0 == respCmd.tsQueryResult.nNum)
        return USR_ERR_SYS_NOT_FOUND;

    memcpy(&userInfo, respCmd.tsQueryResult.arrUserInfo, sizeof(TsUserInfo));
    return USR_SUCCESS;
}
int ClientSdkSession::GetUserInfo(ushort queryPos, TsUserInfoQueryResult& queryResult)
{
    TsGetUserInfoCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = queryPos;

    TsGetUserInfoResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsUserInfoQueryResult));
    return USR_SUCCESS;
}
int ClientSdkSession::SetUserInfo(const TsUserInfo& userInfo)
{
    TsSetUserInfoCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(userInfo);
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::DeleteUserInfo(const char* userID)
{
    TsDeleteUserInfoCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(userID);
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::GetVersion(char* unsVersion, int size)
{
    return GetRobotVersion("", unsVersion, size);
}

int ClientSdkSession::GetRobotVersion(const char* robotID, char* version, int size)
{
    TsRobotSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_GET_VERSION, m_nSeq++, robotID);

    TsGetVersionResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    int nLen = strlen(respCmd.szVersion);
    if (nLen > size)
        nLen = size - 1;

    strncpy(version, respCmd.szVersion, nLen);
    version[nLen] = '\0';
    return USR_SUCCESS;
}

int ClientSdkSession::GetRobotInfo(unsigned short queryPos, TsRobotInfoQueryResult& queryResult)
{
    TsGetRobotInfoCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = queryPos;

    TsGetRobotInfoResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsRobotInfoQueryResult));
    return USR_SUCCESS;
}
int ClientSdkSession::GetRobotInfo(const char* robotID, TsRobotInfo& robotInfo)
{
    TsGetRobotInfoCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_SELECTED;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    char* pRobotID = (char*)(reqCmd.tsQueryCondition.arrQueryParam);
    strcpy(pRobotID, robotID);

    TsGetRobotInfoResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&robotInfo, &respCmd.tsQueryResult.arrRobotInfo[0], sizeof(TsRobotInfo));
    return USR_SUCCESS;
}

int ClientSdkSession::GetRobotStatus(unsigned short queryPos, TsRobotStatusQueryResult& queryResult)
{
    TsGetRobotStatusCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = queryPos;

    TsGetRobotStatusResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsRobotStatusQueryResult));
    return USR_SUCCESS;
}
int ClientSdkSession::GetRobotStatus(const char* robotID, TsRobotStatus& robotStatus)
{
    TsGetRobotStatusCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_SELECTED;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    char* pRobotID = (char*)(reqCmd.tsQueryCondition.arrQueryParam);
    strcpy(pRobotID, robotID);

    TsGetRobotStatusResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&robotStatus, &respCmd.tsQueryResult.arrRobotStatus[0], sizeof(TsRobotStatus));
    return USR_SUCCESS;
}

int ClientSdkSession::GetRobotMediaStatus(const char* robotID, TsRobotMediaStatus& mediaStatus)
{
    TsRobotSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_GET_LIVE_MEDIA_STATUS, m_nSeq++, robotID);

    TsGetRobotMediaStatusResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    memcpy(&mediaStatus, &respCmd.mediaStatus, sizeof(TsRobotMediaStatus));
    return USR_SUCCESS;
}

int ClientSdkSession::GetMediaChannelSummaryInfo(const char* robotID, TsMediaSummaryInfo& summaryInfo)
{
    TsRobotSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_GET_MEDIA_SUMMARY_INFO, m_nSeq++, robotID);

    TsGetMediaSummaryInfoResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&summaryInfo, &respCmd.tsSummaryInfo, sizeof(TsMediaSummaryInfo));
    return USR_SUCCESS;
}
int ClientSdkSession::GetLiveMediaUrl(const char* robotID, int channelID, int protocol, char* url, int size)
{
    if (protocol)
    {
        //rtmp://192.168.1.186:1935/live/mhl0001_1_0
        sprintf(url, "rtmp://%s:1935/live/%s_%d_0", m_AccessAddr.GetIP(), robotID, channelID);
    }
    else
    {
        //http://192.168.1.186/hls/mhl0001_1_0/index.m3u8
        sprintf(url, "http://%s/hls/%s_%d_0/index.m3u8", m_AccessAddr.GetIP(), robotID, channelID);
    }
    return USR_SUCCESS;
}
int ClientSdkSession::SetRobotName(const char* robotID, const char* name)
{
    TsSetRobotNameCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(robotID, name);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::DelRobot(const char* robotID)
{
    TsRobotSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_DEL_ROBOT, m_nSeq++, robotID);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::GetUnsDateTime(unsigned int& seconds)
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_GET_UNS_DATE_TIME, m_nSeq++);

    TsGetUnsDateTimeResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    seconds = respCmd.nSeconds;
    return USR_SUCCESS;
}

int ClientSdkSession::SetRecordPolicy(const TsRecordPolicy& recordPolicy)
{
    TsSetRecordPolicyCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(recordPolicy);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::GetRecordPolicy(const char* robotID, TsRecordPolicy& recordPolicy)
{
    TsGetRecordPolicyCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(robotID);

    TsGetRecordPolicyResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(TsGetRecordPolicyCmd), &respCmd, sizeof(TsGetRecordPolicyResponseCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    if (respCmd.nCount > 0)
        memcpy(&recordPolicy, &(respCmd.arrRecordPolicy[0]), sizeof(recordPolicy));
    else
        return USR_ERR_SYS_BAD_PARAM;

    return USR_SUCCESS;
}

int ClientSdkSession::GetRecordPolicy(TsRecordPolicy* arrRecordPolicy, const int size)
{
    TsGetRecordPolicyCmd reqCmd(m_nSeq++);

    TsGetRecordPolicyResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(TsGetRecordPolicyCmd), &respCmd, sizeof(TsGetRecordPolicyResponseCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    int nCount = respCmd.nCount > size ? size : respCmd.nCount;
    memcpy(arrRecordPolicy, respCmd.arrRecordPolicy, nCount * sizeof(TsRecordPolicy));

    return USR_SUCCESS;
}

int ClientSdkSession::GetRecordStatus(const char* robotID, TsRobotMediaStatus& recordStatus)
{
    TsRobotSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_GET_RECORD_STATUS, m_nSeq++, robotID);

    TsGetRecordStatusResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    memcpy(&recordStatus, &respCmd.tsStatus, sizeof(recordStatus));

    return USR_SUCCESS;
}

int ClientSdkSession::GetRecordExpireTime(unsigned int& expireTime)
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_GET_RECORD_EXPIRE_TIME, m_nSeq++);

    TsGetRecordExpireTimeResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    expireTime = respCmd.nExpireTime;

    return USR_SUCCESS;
}

int ClientSdkSession::SetRecordExpireTime(unsigned int expireTime)
{
    TsSetRecordExpireTimeCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(expireTime);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::GetRecordRobotInfo(unsigned short queryPos, TsRobotInfoQueryResult& queryResult)
{
    TsGetRobotInfoCmd reqCmd(m_nSeq++);
    reqCmd.tsHead.nCommandID = CST_CMD_GET_RECORD_ROBOT_INFO;
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = queryPos;

    TsGetRobotInfoResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsRobotInfoQueryResult));
    return USR_SUCCESS;
}

int ClientSdkSession::GetRecordChannelSummaryInfo(const char* robotID, TsMediaSummaryInfo& summaryInfo)
{
    TsRobotSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_GET_RECORD_MEDIA_SUMMARY_INFO, m_nSeq++, robotID);

    TsGetMediaSummaryInfoResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&summaryInfo, &respCmd.tsSummaryInfo, sizeof(TsMediaSummaryInfo));
    return USR_SUCCESS;
}

int ClientSdkSession::GetRecordCalendar(const char* robotID, unsigned int yearMonth, unsigned int& recordCalendar)
{
    TsGetRecordCalendarCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(robotID, yearMonth);

    TsGetRecordCalendarResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    recordCalendar = respCmd.tsRecordCalenar.nRecordCalendar;
    return USR_SUCCESS;
}

int ClientSdkSession::QueryStorage(const TsStorageQueryCondition& queryCondition, TsStorageQueryResult& queryResult)
{
    TsStorageQueryCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(m_nSeq++, ENM_STORAGE_T_RECORD, queryCondition);

    TsStorageQueryResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(TsStorageQueryCmd), &respCmd, sizeof(TsStorageQueryResponseCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsStorageQueryResult));

    char szRecord[1024] = {0};
    int nPos = 0;

    uint nBegin = (uint)(queryCondition.nBeginTime / 1000);
    uint nEnd = (uint)(queryCondition.nEndTime / 1000);

    char szBeginTime[32] = {0};
    char szEndTime[32] = {0};
    TcUnsTime::longTime2String(szBeginTime, nBegin);
    TcUnsTime::longTime2String(szEndTime, nEnd);
    nPos += sprintf(szRecord + nPos, "QueryStorage: %s_%d, [%s, %s], %d/%d\n", queryCondition.sRobotID, queryCondition.nChannelID, szBeginTime, szEndTime, queryResult.nSlipNum, queryResult.nTotalSlip);

    for (int i = 0; i < queryResult.nSlipNum; ++i)
    {
        nBegin = (uint)(queryResult.tuStorageSlip.arrRecordSlip[i].nBeginTime / 1000);
        nEnd = (uint)(queryResult.tuStorageSlip.arrRecordSlip[i].nEndTime / 1000);

        TcUnsTime::longTime2String(szBeginTime, nBegin);
        TcUnsTime::longTime2String(szEndTime, nEnd);

        nPos += sprintf(szRecord + nPos, "[%s, %s]", szBeginTime, szEndTime);
    }
    sprintf(szRecord + nPos, "\n");
    unsOutputDebug(szRecord);

    return USR_SUCCESS;
}

int ClientSdkSession::Snapshot(const char* robotID, unsigned short channelID, unsigned short streamID, const TsSnapshotTask& snapshotTask)
{
    if (NULL == robotID)
        return USR_ERR_SYS_NULL_POINTER;
    if (strlen(robotID) >= ROBOT_ID_LEN)
        return USR_ERR_SYS_BAD_PARAM;

    TsMediaSourceID mediaSourceID;
    strcpy(mediaSourceID.sRobotID, robotID);
    mediaSourceID.nChannelID = channelID;
    mediaSourceID.nStreamID = streamID;

    TsSnapshotCtrlCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(mediaSourceID, ENM_START_SNAPSHOT, &snapshotTask);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::QueryAlarmLog(const TsAlarmLogQueryCondition& queryCondition, TsAlarmLogQueryResult& queryResult)
{
    TsAlarmLogQueryCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(queryCondition);

    TsAlarmLogQueryResponseCmd respCmd(0);
    memset(&respCmd, 0, sizeof(respCmd));
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsAlarmLogQueryResult));
    return USR_SUCCESS;
}

int ClientSdkSession::QueryAlarmSummary(const TsAlarmLogQueryCondition& queryCondition, TsAlarmSummaryQueryResult& queryResult)
{
    TsAlarmSummaryQueryCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(queryCondition);

    TsAlarmSummaryQueryResponseCmd respCmd(0);
    memset(&respCmd, 0, sizeof(respCmd));
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsAlarmSummaryQueryResult));
    return USR_SUCCESS;
}

int ClientSdkSession::CtrlRobotMotion(const char* robotID, short speed)
{
    if (NULL == robotID)
        return USR_ERR_SYS_NULL_POINTER;
    if (strlen(robotID) >= ROBOT_ID_LEN)
        return USR_ERR_SYS_BAD_PARAM;

    TsCtrlRobotMotionCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(robotID, speed);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::SetRobotPressure(const char* robotID, unsigned short pressure)
{
    if (NULL == robotID)
        return USR_ERR_SYS_NULL_POINTER;
    if (strlen(robotID) >= ROBOT_ID_LEN)
        return USR_ERR_SYS_BAD_PARAM;

    TsSetRobotPressureCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(robotID, pressure);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::GetRobotLamp(const char* robotID, TsRobotLampStatus& lampStatus)
{
    if (NULL == robotID)
        return USR_ERR_SYS_NULL_POINTER;
    if (strlen(robotID) >= ROBOT_ID_LEN)
        return USR_ERR_SYS_BAD_PARAM;

    TsRobotSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_GET_ROBOT_LAMP, m_nSeq++, robotID);

    TsGetRobotLampResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    memcpy(&lampStatus, &respCmd.tsLampStatus, sizeof(TsRobotLampStatus));
    return USR_SUCCESS;
}

int ClientSdkSession::SetRobotLamp(const char* robotID, unsigned short lampID, unsigned char lamp)
{
    if (NULL == robotID)
        return USR_ERR_SYS_NULL_POINTER;
    if (strlen(robotID) >= ROBOT_ID_LEN)
        return USR_ERR_SYS_BAD_PARAM;

    TsSetRobotLampCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(robotID, lampID, lamp);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::GetRobotAvoidObstacle(const char* robotID, ushort& avoidObstacle)
{
    if (NULL == robotID)
        return USR_ERR_SYS_NULL_POINTER;
    if (strlen(robotID) >= ROBOT_ID_LEN)
        return USR_ERR_SYS_BAD_PARAM;

    TsRobotSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_GET_AVOID_OBSTACLE, m_nSeq++, robotID);

    TsGetRobotAvoidObstacleResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    avoidObstacle = respCmd.tsAvoidObstacle.nAvoidObstacle;
    return USR_SUCCESS;
}
int ClientSdkSession::SetRobotAvoidObstacle(const char* robotID, ushort avoidObstacle)
{
    if (NULL == robotID)
        return USR_ERR_SYS_NULL_POINTER;
    if (strlen(robotID) >= ROBOT_ID_LEN)
        return USR_ERR_SYS_BAD_PARAM;

    TsSetRobotAvoidObstacleCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(robotID, avoidObstacle);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::SetRobotTour(const TsRobotTour& robotTour)
{
    TsSetRobotTourCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(robotTour);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::GetRobotTour(const char* robotID, TsRobotTour& robotTour)
{
    if (NULL == robotID)
        return USR_ERR_SYS_NULL_POINTER;
    if (strlen(robotID) >= ROBOT_ID_LEN)
        return USR_ERR_SYS_BAD_PARAM;

    TsRobotSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_GET_ROBOT_TOUR, m_nSeq++, robotID);

    TsGetRobotTourResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    return USR_SUCCESS;
}

int ClientSdkSession::RobotParking(const char* robotID, unsigned char parking)
{
    if (NULL == robotID)
        return USR_ERR_SYS_NULL_POINTER;
    if (strlen(robotID) >= ROBOT_ID_LEN)
        return USR_ERR_SYS_BAD_PARAM;

    TsRobotParkingCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(robotID, parking);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::RobotTourCtr(const char* robotID, unsigned char action)
{
    if (NULL == robotID)
        return USR_ERR_SYS_NULL_POINTER;
    if (strlen(robotID) >= ROBOT_ID_LEN)
        return USR_ERR_SYS_BAD_PARAM;

    TsRobotTourCtrlCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(robotID, action);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::RobotScram(const char* robotID)
{
    return AddRobotSimpleJob(robotID, CST_CMD_ROBOT_SCRAM);
}

int ClientSdkSession::RobotClear(const char* robotID)
{
    return AddRobotSimpleJob(robotID, CST_CMD_ROBOT_CLEAR);
}

int ClientSdkSession::RobotCharge(const TsRobotChargeCtrl& chargeCtrl)
{
    TsRobotChargeCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(chargeCtrl);
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::RobotReviseLocation(const char* robotID, int location)
{
    if (NULL == robotID)
        return USR_ERR_SYS_NULL_POINTER;
    if (strlen(robotID) >= ROBOT_ID_LEN)
        return USR_ERR_SYS_BAD_PARAM;

    TsRobotLocationCmd reqCmd(CST_CMD_ROBOT_REVISE_LOCATION, m_nSeq++);
    reqCmd.SetCmdParam(robotID, location);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::RobotAutoTour(const TsRobotAutoTour& autoTour)
{
    TsRobotAutoTourCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(autoTour);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::RobotPtzCtrl(const TsRobotPtzCtrl& ptzCtrl)
{
    TsRobotPtzCtrlCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(ptzCtrl);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::RobotShutdown(const char* robotID)
{
    return AddRobotSimpleJob(robotID, CST_CMD_ROBOT_SHUTDOWN);
}
int ClientSdkSession::RobotRestart(const char* robotID)
{
    return AddRobotSimpleJob(robotID, CST_CMD_ROBOT_RESTART);
}

int ClientSdkSession::RobotArmCtrl(const TsRobotArmCtrl& armCtrl)
{
    TsRobotArmCtrlCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(armCtrl);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::RobotBackhome(const char* robotID)
{
    return AddRobotSimpleJob(robotID, CST_CMD_ROBOT_BACK_HOME);
}

int ClientSdkSession::RobotGotoLocation(const char* robotID, int location)
{
    if (NULL == robotID)
        return USR_ERR_SYS_NULL_POINTER;
    if (strlen(robotID) >= ROBOT_ID_LEN)
        return USR_ERR_SYS_BAD_PARAM;

    TsRobotLocationCmd reqCmd(CST_CMD_ROBOT_GOTO_LOCATION, m_nSeq++);
    reqCmd.SetCmdParam(robotID, location);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::RobotManualTour(const char* robotID, ushort action)
{
    if (NULL == robotID)
        return USR_ERR_SYS_NULL_POINTER;
    if (strlen(robotID) >= ROBOT_ID_LEN)
        return USR_ERR_SYS_BAD_PARAM;

    TsRobotManualTourCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(robotID, action);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::GetAlarmPolicy(const char* robotID, TsAlarmPolicy& alarmPolicy)
{
    TsRobotSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_GET_ALARM_POLICY, m_nSeq++, robotID);

    TsGetAlarmPolicyResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    memcpy(&alarmPolicy, &respCmd.tsAlarmPolicy, sizeof(TsAlarmPolicy));
    return USR_SUCCESS;
}

int ClientSdkSession::SetAlarmPolicy(const TsAlarmPolicy& alarmPolicy)
{
    TsSetAlarmPolicyCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(alarmPolicy);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::GetMonitoredDvsAlarmPolicy(TsAlarmPolicy& alarmPolicy)
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_GET_MONITORED_DVS_ALARM_POLICY, m_nSeq++);

    TsGetAlarmPolicyResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    memcpy(&alarmPolicy, &respCmd.tsAlarmPolicy, sizeof(TsAlarmPolicy));
    return USR_SUCCESS;
}
int ClientSdkSession::SetMonitoredDvsAlarmPolicy(const TsAlarmPolicy& alarmPolicy)
{
    TsSetAlarmPolicyCmd reqCmd(m_nSeq++);
    reqCmd.SetCmd(CST_CMD_SET_MONITORED_DVS_ALARM_POLICY);
    reqCmd.SetCmdParam(alarmPolicy);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::AddPipeGallery(const TsPipeGallery& pipeGallery, unsigned short& galleryID)
{
    TsAddPipeGalleryCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsPipeGallery, &pipeGallery, sizeof(TsPipeGallery));

    TsAddPipeGalleryResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    galleryID = respCmd.nGalleryID;
    return USR_SUCCESS;
}
int ClientSdkSession::GetPipeGallery(unsigned short galleryID, TsPipeGallery& pipeGallery)
{
    TsGetPipeGalleryCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_SELECTED;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = galleryID;

    TsGetPipeGalleryResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    if (0 == respCmd.tsQueryResult.nNum)
        return USR_ERR_SYS_NOT_FOUND;

    memcpy(&pipeGallery, &respCmd.tsQueryResult.arrPipeGallery[0], sizeof(TsPipeGallery));
    return USR_SUCCESS;
}
int ClientSdkSession::GetPipeGallery(unsigned short queryPos, TsPipeGalleryQueryResult& queryResult)
{
    TsGetPipeGalleryCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = queryPos;

    TsGetPipeGalleryResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsPipeGalleryQueryResult));
    return USR_SUCCESS;
}
int ClientSdkSession::SetPipeGallery(const TsPipeGallery& pipeGallery)
{
    TsSetPipeGalleryCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsPipeGallery, &pipeGallery, sizeof(TsPipeGallery));
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::DelPipeGallery(unsigned short galleryID)
{
    TsDelPipeGalleryCmd reqCmd(m_nSeq++);
    reqCmd.nGalleryID = galleryID;
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::AddTourStation(const TsTourStation& tourStation, unsigned short& stationID)
{
    TsAddTourStationCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsTourStation, &tourStation, sizeof(TsTourStation));

    TsAddTourStationResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    stationID = respCmd.nStationID;
    return USR_SUCCESS;
}
int ClientSdkSession::GetTourStation(unsigned short stationID, TsTourStation& tourStation)
{
    TsGetTourStationCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_SELECTED;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = stationID;

    TsGetTourStationResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    if (0 == respCmd.tsQueryResult.nNum)
        return USR_ERR_SYS_NOT_FOUND;

    memcpy(&tourStation, &respCmd.tsQueryResult.arrTourStation[0], sizeof(TsTourStation));
    return USR_SUCCESS;
}
int ClientSdkSession::GetTourStation(unsigned short* arrID, unsigned short num, TsTourStationQueryResult& queryResult)
{
    if (NULL == arrID || num > MAX_PAGE_NUM)
        return USR_ERR_SYS_BAD_PARAM;

    TsGetTourStationCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_SELECTED;
    reqCmd.tsQueryCondition.nQueryNum = num;
    memcpy(reqCmd.tsQueryCondition.arrQueryParam, arrID, sizeof(unsigned short) * num);

    TsGetTourStationResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsTourStationQueryResult));
    return USR_SUCCESS;
}
int ClientSdkSession::GetTourStation(unsigned short queryPos, TsTourStationQueryResult& queryResult)
{
    TsGetTourStationCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = queryPos;

    TsGetTourStationResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsTourStationQueryResult));
    return USR_SUCCESS;
}
int ClientSdkSession::GetTourStation(unsigned short galleryID, unsigned short queryPos, TsTourStationQueryResult& queryResult)
{
    TsGetTourStationCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST_BY_GALLERY;
    reqCmd.tsQueryCondition.nQueryNum = 2;
    reqCmd.tsQueryCondition.arrQueryParam[0] = galleryID;
    reqCmd.tsQueryCondition.arrQueryParam[1] = queryPos;

    TsGetTourStationResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsTourStationQueryResult));
    return USR_SUCCESS;
}
int ClientSdkSession::SetTourStation(const TsTourStation& tourStation)
{
    TsSetTourStationCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsTourStation, &tourStation, sizeof(TsTourStation));
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::DelTourStation(unsigned short stationID)
{
    TsDelTourStationCmd reqCmd(m_nSeq++);
    reqCmd.nStationID = stationID;
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::AddTourLine(const TsTourLine& tourLine, unsigned short& lineID)
{
    TsAddTourLineCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsTourLine, &tourLine, sizeof(TsTourLine));

    TsAddTourLineResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    lineID = respCmd.nLineID;
    return USR_SUCCESS;
}
int ClientSdkSession::GetTourLine(unsigned short lineID, TsTourLine& tourLine)
{
    TsGetTourLineCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_SELECTED;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = lineID;

    TsGetTourLineResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    if (0 == respCmd.tsQueryResult.nNum)
        return USR_ERR_SYS_NOT_FOUND;

    memcpy(&tourLine, &respCmd.tsQueryResult.arrTourLine[0], sizeof(TsTourLine));
    return USR_SUCCESS;
}
int ClientSdkSession::GetTourLine(unsigned short queryPos, TsTourLineQueryResult& queryResult)
{
    TsGetTourLineCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = queryPos;

    TsGetTourLineResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsTourLineQueryResult));
    return USR_SUCCESS;
}
int ClientSdkSession::SetTourLine(const TsTourLine& tourLine)
{
    TsSetTourLineCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsTourLine, &tourLine, sizeof(TsTourLine));
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::DelTourLine(unsigned short lineID)
{
    TsDelTourLineCmd reqCmd(m_nSeq++);
    reqCmd.nLineID = lineID;
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::AddTourTask(const TsTourTask& tourTask, ushort& taskID, uint& performTime)
{
    TsAddTourTaskCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsTourTask, &tourTask, sizeof(TsTourTask));

    TsAddTourTaskResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    taskID = respCmd.nTaskID;
    performTime = respCmd.nPerformTime;
    return USR_SUCCESS;
}
int ClientSdkSession::GetTourTask(unsigned short taskID, TsTourTask& tourTask)
{
    TsGetTourTaskCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_SELECTED;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = taskID;

    TsGetTourTaskResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    if (0 == respCmd.tsQueryResult.nNum)
        return USR_ERR_SYS_NOT_FOUND;

    memcpy(&tourTask, &respCmd.tsQueryResult.arrTourTask[0], sizeof(TsTourTask));
    return USR_SUCCESS;
}
int ClientSdkSession::GetTourTask(unsigned short queryPos, TsTourTaskQueryResult& queryResult)
{
    TsGetTourTaskCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = queryPos;

    TsGetTourTaskResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsTourTaskQueryResult));
    return USR_SUCCESS;
}
int ClientSdkSession::SetTourTask(const TsTourTask& tourTask)
{
    TsSetTourTaskCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsTourTask, &tourTask, sizeof(TsTourTask));
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::DelTourTask(unsigned short taskID)
{
    TsDelTourTaskCmd reqCmd(m_nSeq++);
    reqCmd.nTaskID = taskID;
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::QueryTourStatus(const TsTourReportQueryCondition& queryCondition, TsSummaryTourReportQueryResult& queryResult)
{
    TsSummaryTourReportQueryCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsQueryCondition, &queryCondition, sizeof(TsTourReportQueryCondition));

    TsSummaryTourReportQueryResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(respCmd.tsQueryResult));
    return USR_SUCCESS;
}

int ClientSdkSession::QueryTourStatus(const TsTourReportQueryCondition& queryCondition, TsTourReportQueryResult& queryResult)
{
    TsTourReportQueryCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsQueryCondition, &queryCondition, sizeof(TsTourReportQueryCondition));

    TsTourReportQueryResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsTourReportQueryResult));
    return USR_SUCCESS;
}

int ClientSdkSession::SubscribeRealTimeTourStation()
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_SUBSCRIBE_RT_TOUR_STATION, m_nSeq++);

    TsSimpleResponseCmd respCmd;
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    return USR_SUCCESS;
}

int ClientSdkSession::DownloadTourReport(const char* reportFile, const char* savePath, char getImage, funcCallbackFileTransfer cbFun, ulong dwUser)
{
    if (NULL == reportFile || NULL == savePath)
        return USR_ERR_SYS_NULL_POINTER;

    if (0 == strlen(reportFile) || 0 == strlen(savePath))
        return USR_ERR_SYS_BAD_PARAM;

    if (NULL == m_DownloadTourReportSession)
        return USR_ERR_SYS_NULL_POINTER;

    if (m_DownloadTourReportSession->IsRunning())
        return USR_ERR_SYS_SERVER_BUSY;

    TcUnsSocket unsSocket;
    unsigned short nDataChannel = 0;
    int nRet = CreateDataChannel(unsSocket, nDataChannel);
    if (USR_SUCCESS != nRet)
        return nRet;

    TsUploadDownloadTourReportCmd reqCmd(m_nSeq++);
    strcpy(reqCmd.tsParam.tourStatus.sFile, reportFile);
    reqCmd.tsParam.bGetImage = getImage;
    reqCmd.tsParam.nDataChannel = nDataChannel;

    TsUploadDownloadTourReportResponseCmd respCmd(0);
    nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;
    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    m_DownloadTourReportSession->SetSocket(unsSocket);
    m_DownloadTourReportSession->SetReportFile(reportFile, respCmd.nReportFileLen, savePath);
    m_DownloadTourReportSession->SetUploadCallback(cbFun, dwUser);

    m_DownloadTourReportSession->Start();

    return USR_SUCCESS;
}

int ClientSdkSession::RoadbaseCtrl(ushort groupID, uchar roadbaseID, ushort roadbaseType, ushort action, int param)
{
    TsRoadbaseCtrlCmd reqCmd(m_nSeq++);
    TsRoadbaseCtrl* pRoadbaseCtrl = &reqCmd.tsRoadbaseCtrl;
    pRoadbaseCtrl->nGroupID = groupID;
    pRoadbaseCtrl->nRoadbaseID = roadbaseID;
    pRoadbaseCtrl->nRoadbaseType = roadbaseType;
    pRoadbaseCtrl->nAction = action;
    pRoadbaseCtrl->nParam = param;

    reqCmd.SetCmdParam(*pRoadbaseCtrl);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::AddRoadbaseS2E(const TsRoadbaseS2E& roadbaseS2E, ushort& s2eID)
{
    TsAddRoadbaseS2ECmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(roadbaseS2E);

    TsAddRoadbaseS2EResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;
    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    s2eID = respCmd.nS2EID;
    return USR_SUCCESS;
}
int ClientSdkSession::GetRoadbaseS2EList(ushort queryPos, TsRoadbaseS2EQueryResult& queryResult)
{
    TsGetRoadbaseS2ECmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = queryPos;

    TsGetRoadbaseS2EResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;
    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    memcpy(&queryResult, &respCmd.queryResult, sizeof(queryResult));
    return USR_SUCCESS;
}
int ClientSdkSession::GetRoadbaseS2EByGallery(ushort galleryID, ushort queryPos, TsRoadbaseS2EQueryResult& queryResult)
{
    TsGetRoadbaseS2ECmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 2;
    reqCmd.tsQueryCondition.arrQueryParam[0] = galleryID;
    reqCmd.tsQueryCondition.arrQueryParam[1] = queryPos;

    TsGetRoadbaseS2EResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;
    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    memcpy(&queryResult, &respCmd.queryResult, sizeof(queryResult));
    return USR_SUCCESS;
}
int ClientSdkSession::SetRoadbaseS2E(const TsRoadbaseS2E& roadbaseS2E)
{
    TsSetRoadbaseS2ECmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(roadbaseS2E);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::DeleteRoadbaseS2E(ushort s2eID)
{
    TsDeleteRoadbaseS2ECmd reqCmd(m_nSeq++);
    reqCmd.nS2EID = s2eID;

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::SetRoadbase(const TsRoadbase& roadbase)
{
    TsSetRoadbaseCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(roadbase);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::GetRoadbaseList(ushort queryPos, TsRoadbaseQueryResult& queryResult)
{
    TsGetRoadbaseRequestCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = queryPos;

    TsGetRoadbaseResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;
    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    memcpy(&queryResult, &respCmd.queryResult, sizeof(queryResult));
    return USR_SUCCESS;
}
int ClientSdkSession::GetRoadbaseByGallery(ushort galleryID, ushort queryPos, TsRoadbaseQueryResult& queryResult)
{
    TsGetRoadbaseRequestCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 2;
    reqCmd.tsQueryCondition.arrQueryParam[0] = galleryID;
    reqCmd.tsQueryCondition.arrQueryParam[1] = queryPos;

    TsGetRoadbaseResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;
    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    memcpy(&queryResult, &respCmd.queryResult, sizeof(queryResult));
    return USR_SUCCESS;
}
int ClientSdkSession::DeleteRoadbase(ushort s2eID, ushort roadbaseID)
{
    TsDeleteRoadbaseCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(s2eID, roadbaseID);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::IvasGetStatus(int& status)
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_IVAS_GET_STATUS, m_nSeq++);

    TsIvasGetStatusResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    status = respCmd.nStatus;
    return USR_SUCCESS;
}
int ClientSdkSession::IvasAddSample(const char* imageFile, int level)
{
    //创建传输通道
    TcUnsSocket mediaSocket;
    ushort channelID;
    int nRet = CreateDataChannel(mediaSocket, channelID);
    if ( USR_SUCCESS != nRet)
        return nRet;

    //发送请求命令
    TsIvasUploadSampleCmd reqCmd(m_nSeq++);
    reqCmd.nDataChannelID = channelID;
    nRet = AddSimpleJob(&reqCmd, sizeof(reqCmd));
    if ( USR_SUCCESS != nRet)
    {
        mediaSocket.Close();
        return nRet;
    }

    //打开文件
    FILE* pf = fopen(imageFile, "r");
    if (NULL == pf)
    {
        mediaSocket.Close();
        return USR_ERR_FILE_OPEN_FAILED;
    }

    fseek(pf, 0, SEEK_END);
    long nImageLen = ftell(pf);
    fseek(pf, 0, SEEK_SET);

    //创建文件信息头
    TsIvasAddSampleCmd addSampleCmd(m_nSeq++);
    sprintf(addSampleCmd.szSampleInfo, "{\"level\":%d}", level);
    addSampleCmd.SetCmdParam(nImageLen);

    TcCmdTransmitProxy proxy;
    proxy.SetSocket(&mediaSocket);

    //发送文件头
    nRet = proxy.SendData((const char*)&addSampleCmd, sizeof(addSampleCmd));
    if ( USR_SUCCESS != nRet)
    {
        fclose(pf);
        mediaSocket.Close();
        return nRet;
    }

    //发送文件数据
    const int BuffSize = 1048576; //1M, 1024 * 1024
    char* pszImage = new char[BuffSize];
    uint nSendLen = 0;
    mediaSocket.SetSendBuffSize(BuffSize);
    do
    {
        uint nReadLen = (nImageLen - nSendLen) > BuffSize ? BuffSize : (nImageLen - nSendLen);
        fread(pszImage, 1, nReadLen, pf);
        nRet = proxy.SendData(pszImage, nReadLen, m_nTimeOut);
        if (USR_SUCCESS != nRet)
            break;
        nSendLen += nReadLen;
    }
    while (nSendLen < nImageLen);

    fclose(pf);
    delete [] pszImage;
    if (USR_SUCCESS != nRet)
    {
        mediaSocket.Close();
        return nRet;
    }

    TsSimpleResponseCmd respCmd;
    nRet = proxy.RecvCommand((char*)&respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
    {
        mediaSocket.Close();
        return nRet;
    }
    mediaSocket.Close();

    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    return USR_SUCCESS;
}
int ClientSdkSession::IvasClearSamples()
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_IVAS_CLEAR_SAMPLE, m_nSeq++);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::IvasRelearn()
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_IVAS_RELEARN, m_nSeq++);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::IvasAnalyze(const char* imageFile, int& level)
{
    //创建传输通道
    TcUnsSocket mediaSocket;
    ushort channelID;
    int nRet = CreateDataChannel(mediaSocket, channelID);
    if ( USR_SUCCESS != nRet)
        return nRet;

    {
        //发送请求命令
        TsIvasUploadSampleCmd reqCmd(m_nSeq++);
        reqCmd.nDataChannelID = channelID;
        nRet = AddSimpleJob(&reqCmd, sizeof(reqCmd));
        if ( USR_SUCCESS != nRet)
        {
            mediaSocket.Close();
            return nRet;
        }
    }

    //打开文件
    FILE* pf = fopen(imageFile, "r");
    if (NULL == pf)
    {
        mediaSocket.Close();
        return USR_ERR_FILE_OPEN_FAILED;
    }

    fseek(pf, 0, SEEK_END);
    long nImageLen = ftell(pf);
    fseek(pf, 0, SEEK_SET);

    //创建文件信息头
    TsIvasImageAnalyzingCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(nImageLen);

    TcCmdTransmitProxy proxy;
    proxy.SetSocket(&mediaSocket);

    //发送文件头
    nRet = proxy.SendData((const char*)&reqCmd, sizeof(reqCmd));
    if ( USR_SUCCESS != nRet)
    {
        fclose(pf);
        mediaSocket.Close();
        return nRet;
    }

    //发送文件数据
    const int BuffSize = 1048576; //1M, 1024 * 1024
    char* pszImage = new char[BuffSize];
    uint nSendLen = 0;
    mediaSocket.SetSendBuffSize(BuffSize);
    do
    {
        uint nReadLen = (nImageLen - nSendLen) > BuffSize ? BuffSize : (nImageLen - nSendLen);
        fread(pszImage, 1, nReadLen, pf);
        nRet = proxy.SendData(pszImage, nReadLen, m_nTimeOut);
        if (USR_SUCCESS != nRet)
            break;
        nSendLen += nReadLen;
    }
    while (nSendLen < nImageLen);

    fclose(pf);
    delete [] pszImage;
    if (USR_SUCCESS != nRet)
    {
        mediaSocket.Close();
        return nRet;
    }

    TsIvasImageAnalyzingResponseCmd respCmd(0);
    nRet = proxy.RecvCommand((char*)&respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
    {
        mediaSocket.Close();
        return nRet;
    }
    mediaSocket.Close();

    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    level = respCmd.nAnalyzingResult;

    return USR_SUCCESS;
}

int ClientSdkSession::AddRobotSimpleJob(const char* robotID, unsigned int cmdID)
{
    if (NULL == robotID)
        return USR_ERR_SYS_NULL_POINTER;
    if (strlen(robotID) >= ROBOT_ID_LEN)
        return USR_ERR_SYS_BAD_PARAM;

    TsRobotSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(cmdID, m_nSeq++, robotID);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::AddSimpleJob(void* inParam, unsigned short inParamLen)
{
    TsSimpleResponseCmd respCmd;
    int nRet = AddJob(inParam, inParamLen, &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;
    return USR_SUCCESS;
}

int ClientSdkSession::AddJob(void* inParam, unsigned short inParamLen, void* outParam, unsigned short outParamSize)
{
    if (ENM_CONNECTED != m_ConnectStatus)
        return USR_ERR_SDK_DISCONNECT;

    TsCommandHead* pReqCmdHead = (TsCommandHead*)inParam;

    char szDataTime[32] = {0};
    LOCK_UNSMUTEX(m_mutex);
    int nRet = m_CmdProxy.SendAndRecvSimple((const char*)inParam, inParamLen, (char*)outParam, outParamSize, m_nTimeOut);
    if (USR_SUCCESS != nRet)
    {
        TsCommandHead* pRespCmdHead = (TsCommandHead*)outParam;
        unsOutputDebug("SendAndRecv Cmd:0x%04x %s failed:%d %s\n",
                       pReqCmdHead->nCommandID, UnsStringCmd(pReqCmdHead->nCommandID), nRet, UnsStringError(nRet));
        //socket错误则需要重连，其他错误直接返回
        if (USR_ERR_NETWORKIO_BEGIN > nRet && USR_ERR_DVS_BEGIN < nRet)
        {
            m_Socket.Close();
            m_ConnectStatus = ENM_DISCONNECT;
            m_nErrCode = nRet;
        }
    }
    else
        unsOutputDebug("AddJob Cmd:0x%04x %s success\n", pReqCmdHead->nCommandID, UnsStringCmd(pReqCmdHead->nCommandID));

    m_nHeartbeatCount = 0;

    return nRet;
}

int ClientSdkSession::StartMsgTransmit()
{
    if (NULL == m_MsgHandler)
        return USR_ERR_SYS_NULL_POINTER;

    if (m_MsgHandler->IsRunning())
        return USR_SUCCESS;

    unsigned short nDataChannel = 0;
    TcUnsSocket unsSocket;
    int nRet = CreateDataChannel(unsSocket, nDataChannel);
    if (USR_SUCCESS != nRet)
        return nRet;

    TsStartMsgTransmitCmd reqCmd(m_nSeq++);
    reqCmd.nDataChannel = nDataChannel;
    nRet = AddSimpleJob(&reqCmd, sizeof(reqCmd));
    if (USR_SUCCESS != nRet)
    {
        unsSocket.Close();
        return nRet;
    }

    m_MsgHandler->SetSocket(unsSocket);
    m_MsgHandler->Start();

    return USR_SUCCESS;
}
int ClientSdkSession::StopMsgTransmit()
{
    if (NULL == m_MsgHandler)
        return USR_ERR_SYS_NULL_POINTER;

    if (!m_MsgHandler->IsRunning())
        return USR_SUCCESS;

    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_STOP_MSG_TRANSMIT, m_nSeq++);
    int nRet = AddSimpleJob(&reqCmd, sizeof(reqCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    m_MsgHandler->Stop();
    return USR_SUCCESS;
}

int ClientSdkSession::Heartbeat()
{
    ushort checkCount = 0;
    return Heartbeat(checkCount);
}

int ClientSdkSession::Heartbeat(ushort& checkCount)
{
    if (m_nHeartbeatCount++ < m_nHeartbeatInterval)	//没有通知时，约30秒发送一次心跳
    {
        checkCount = m_nHeartbeatCount;
        return USR_SUCCESS;
    }

    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_HEARTBEAT, m_nSeq++);

    TsSimpleResponseCmd respCmd;

    char szDataTime[32] = {0};
    LOCK_UNSMUTEX(m_mutex);
    int nRet = m_CmdProxy.SendAndRecvSimple((const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd), m_nTimeOut);
    if ( USR_SUCCESS != nRet)
    {
        checkCount = m_nHeartbeatCount;
        //if (USR_ERR_NETWORKIO_SEND_TIMEOUT == nRet || USR_ERR_NETWORKIO_RECV_TIMEOUT == nRet)
        //{
        //    m_nHeartbeatCount = m_nHeartbeatInterval / 2;
        //    return USR_SUCCESS;
        //}

        unsOutputDebug("Heartbeat %s:%d failed:%d\n", m_AccessAddr.GetIP(), m_AccessAddr.GetPORT(), nRet);
        return nRet;
    }

    //unsOutputDebug("Heartbeat %s:%d success\n", m_AccessAddr.GetIP(), m_AccessAddr.GetPORT());
    m_nHeartbeatInterval = 10;
    m_nHeartbeatCount = 0;
    checkCount = m_nHeartbeatCount;
    return USR_SUCCESS;
}

int ClientSdkSession::CreateDataChannel(TcUnsSocket& unsSocket, unsigned short& dataChannel)
{
    int nRet = unsSocket.Open();
    if ( USR_SUCCESS != nRet)
        return nRet;

    nRet = unsSocket.Connect(m_AccessAddr.GetIP(), m_nMediaPort, m_nTimeOut);
    if ( USR_SUCCESS != nRet)
    {
        unsSocket.Close();
        return nRet;
    }

    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_CREATE_DATA_CHANNEL, m_nSeq++);

    TcCmdTransmitProxy cmdProxy;
    cmdProxy.SetSocket(&unsSocket);
    nRet = cmdProxy.SendData((const char*)&reqCmd, sizeof(reqCmd), m_nTimeOut);
    if ( USR_SUCCESS != nRet)
    {
        unsSocket.Close();
        return nRet;
    }

    TsCreateDataChannelResponseCmd respCmd(0);
    nRet = cmdProxy.RecvCommand((char*)&respCmd, sizeof(respCmd), m_nTimeOut);
    if ( USR_SUCCESS != nRet)
    {
        unsSocket.Close();
        return nRet;
    }
    if (USR_SUCCESS != respCmd.nResultCode)
    {
        unsSocket.Close();
        return respCmd.nResultCode;
    }
    dataChannel = respCmd.nDataChannelID;

    return USR_SUCCESS;
}

int ClientSdkSession::StartLivePriview(TsMediaSourceID& sourceID, ushort dataChannelID, ushort& consumerID)
{
    TsStartLivePreviewCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(sourceID, dataChannelID);

    TsStartLivePreviewResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    consumerID = respCmd.nConsumerID;
    return USR_SUCCESS;
}
int ClientSdkSession::StopLivePriview(ushort consumerID)
{
    TsStopLivePreviewCmd reqCmd(m_nSeq++);
    reqCmd.nConsumerID = consumerID;

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::StartTalkback(const TsMediaSourceID& mediaSourceID, ushort consumerID)
{
    TsStartTalkbackCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(mediaSourceID, consumerID);
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::StopTalkback(const TsMediaSourceID& mediaSourceID, ushort consumerID)
{
    TsStopTalkbackCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(mediaSourceID, consumerID);
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::StartStorageRetrieval(const char* robotID)
{
    TsRobotSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_START_RETRIEVAL_V2, m_nSeq++, robotID);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::StopStorageRetrieval()
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_STOP_RETRIEVAL_V2, m_nSeq++);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::SetRetrievalTime(uint beginSecond, uint endSecond)
{
    //     char szInfo[512] = {0};
    //     char szBeginTime[32] = {0};
    //     char szEndTime[32] = {0};
    //     TcUnsTime::longTime2String(szBeginTime, beginSecond);
    //     TcUnsTime::longTime2String(szEndTime, endSecond);
    //     unsOutputDebug("SetRetrievalTime:[%s, %s]\n", szBeginTime, szEndTime);

    TsSetRetrievalTimeCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(beginSecond, endSecond);
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::SetSkipBlankSpaceFlag(bool flag)
{
    TsSetSkipBlandSpaceCmd reqCmd(m_nSeq++);
    reqCmd.bFlag = flag;
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::SetRetrievalRate(float rate, INT64& frameTimestamp)
{
    TsSetRetrievalRateCmd reqCmd(m_nSeq++);
    reqCmd.fRate = rate;

    TsSetRetrievalRateResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;
    frameTimestamp = respCmd.nLocateTimestamp;
    return USR_SUCCESS;
}

int ClientSdkSession::StartChannelMedia(ushort channelID, uint dataChannelID, INT64 beginMsec, INT64 endMsec)
{
    TsStartChannelMediaCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(channelID, dataChannelID, beginMsec, endMsec);
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::StopChannelMedia(ushort channelID)
{
    TsStopChannelMediaCmd reqCmd(m_nSeq++);
    reqCmd.nChannelID = channelID;
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::LocateTime(uint second, TsRetrievalLocateTime& retrievalLocteTime)
{
    TsRetrievalLocateTimeCmd reqCmd(m_nSeq++);
    reqCmd.nSecond = second;

    TsRetrievalLocateTimeResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;
    memcpy(&retrievalLocteTime, &respCmd.tsRetrievalLocateTime, sizeof(retrievalLocteTime));
    return USR_SUCCESS;
}
int ClientSdkSession::Pause()
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_PAUSE, m_nSeq++);
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::PlayNextFrame()
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_PLAY_NEXT_FRAME, m_nSeq++);
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::BeginBrowse()
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_BEGIN_BROWSE, m_nSeq++);
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::Browse(uint browseSecond)
{
    TsBrowseCmd reqCmd(m_nSeq++);
    reqCmd.nSecond = browseSecond;
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int ClientSdkSession::EndBrowse()
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_END_BROWSE, m_nSeq++);
    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::GetRobotOnlineTimeCount(const TsRobotOnlineQueryCondition& queryCondition, TsRobotOnlineCountQueryResult& queryResult)
{
    UNS_ZERO(queryResult);
    TsGetRobotOnlineCountCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsQueryCondition, &queryCondition, sizeof(queryCondition));

    TsGetRobotOnlineCountResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(respCmd.tsQueryResult));
    return USR_SUCCESS;
}

void ClientSdkSession::OperationExplain(TsOperationRecordQueryResult& queryResult)
{

    static bool bAnalysisFlog = true;
    static cJSON* json = NULL;
    if (bAnalysisFlog)
    {
        //读取配置文件
        FILE* pf = fopen("CmdAnalysis.json", "rb");
        if (pf == NULL)
            return;
        fseek(pf, 0, SEEK_END);
        int len = ftell(pf);
        fseek(pf, 0, SEEK_SET);
        char* content = (char*)malloc(len + 1);
        fread(content, 1, len, pf);
        fclose(pf);
        //解析json文件
        json = cJSON_Parse(content);
        if (!json)
        {
            unsOutputDebug("Error before: [%s]\n", cJSON_GetErrorPtr());
            return;
        }
        bAnalysisFlog = false;
    }
    cJSON* pCmdAnalysis = NULL;

    if (m_nLanguegeType == ENM_LANGUEGE_CHINESE)
        pCmdAnalysis = cJSON_GetObjectItem(json, "Chinese");
    if (pCmdAnalysis == NULL)
        return;

    for (int i = 0; i < queryResult.nNum; i++)
    {
        const char* pCmdString = UnsStringCmd(queryResult.arrOperationRecord[i].nCmdID);
        cJSON* pCmdAnalysisString = cJSON_GetObjectItem(pCmdAnalysis, pCmdString);
        if (pCmdAnalysisString == NULL)
            continue;
        strcpy(queryResult.arrOperationRecord[i].sCmdIDExplain, pCmdAnalysisString->valuestring);
        LogFileDebug("Operation.log", "%s %s \n", queryResult.arrOperationRecord[i].sOperationExplain, queryResult.arrOperationRecord[i].sCmdIDExplain);
    }
}

int ClientSdkSession::GetOperationRecord(const TsOperationRecordQueryCondition& queryCondition, TsOperationRecordQueryResult& queryResult)
{
    UNS_ZERO(queryResult);
    TsGetOperationRecordCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsQueryCondition, &queryCondition, sizeof(queryCondition));

    TsGetOperationRecordResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(respCmd.tsQueryResult));
    //操作描述说明
    OperationExplain(queryResult);
    return USR_SUCCESS;
}

int ClientSdkSession::GetSensorRecord(const TsCarStatusQueryCondition& queryCondition, TsCarStatusRecordQueryResult& queryResult)
{
    UNS_ZERO(queryResult);
    TsCarStatusRecordCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsQueryCondition, &queryCondition, sizeof(queryCondition));
    TsCarStatusRecordResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(respCmd.tsQueryResult));

    return USR_SUCCESS;
}

int ClientSdkSession::GetSensorRecordSummary(const TsCarStatusQueryCondition& queryCondition, TsCarStatusRecordQueryResult& queryResult)
{
    UNS_ZERO(queryResult);
    TsCarStatusRecordSummaryCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsQueryCondition, &queryCondition, sizeof(queryCondition));
    TsCarStatusRecordSummaryResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(respCmd.tsQueryResult));

    return USR_SUCCESS;
}

int ClientSdkSession::GetMonitoredDvsRecord(const TsMonitoredDvsRecrdQueryCondition& queryCondition, TsMonitoredDvsRecordQueryResult& queryResult)
{
    UNS_ZERO(queryResult);
    TsMonitoredDvsRecordCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsQueryCondition, &queryCondition, sizeof(queryCondition));

    TsMonitoredDvsRecordResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(respCmd.tsQueryResult));

    return USR_SUCCESS;
}

int ClientSdkSession::GetMonitoredDvsRecordSummary(const TsMonitoredDvsRecrdQueryCondition& queryCondition, TsMonitoredDvsRecordQueryResult& queryResult)
{
    UNS_ZERO(queryResult);
    TsMonitoredDvsRecordSummaryCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsQueryCondition, &queryCondition, sizeof(queryCondition));

    TsMonitoredDvsRecordSummaryResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(respCmd.tsQueryResult));

    return USR_SUCCESS;
}

int ClientSdkSession::GetLocationRecord(const TsCarStatusQueryCondition& queryCondition, TsCarStatusRecordQueryResult& queryResult)
{
    UNS_ZERO(queryResult);
    TsLocationRecordCmd reqCmd(m_nSeq++);
    memcpy(&reqCmd.tsQueryCondition, &queryCondition, sizeof(queryCondition));

    TsLocationResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(respCmd.tsQueryResult));

    return USR_SUCCESS;
}

int ClientSdkSession::PtzThreeDimensionalPos(const TsPtz3DParam& ptz3DParam)
{
    TsPtzThreeDimensionalPosCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(ptz3DParam);

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int ClientSdkSession::SetLanguege(const int languegeType)
{
    m_nLanguegeType = languegeType;
    return USR_SUCCESS;
}
