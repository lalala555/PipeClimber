#include "CommandConst.h"
#include "TsUnsCommand.h"
#include "TsMessage.h"

/***********************************************/

/***********************************************/

#include <memory.h>
#include <string.h>

#define CHECK_NOTIFICATION_SIZE(type, size) char sizeof_##type##_is_##size[sizeof(type) <= (size_t)size] = {0}

TsPacketHead::TsPacketHead()
{
    uMagicCode = CST_MAGIC_CODE;
    uPacketSeq = 0;
    uPayloadType = 0;
    nPayloadLen = 0;
}
void TsPacketHead::SetPacketParam(TePacketPayloadType payloadType, unsigned int payloadLen)
{
    uPayloadType = payloadType;
    nPayloadLen = payloadLen;
}

TsCommandHead::TsCommandHead()
{
    uMagicCode = CST_MAGIC_CODE;
    nCommandID = 0;
    nSeq = 0;
    nPayloadLen = 0;
}
void TsCommandHead::InitHead(uint cmdID, uint seq, uint payloadLen)
{
    nCommandID = cmdID;
    nSeq = seq;
    nPayloadLen = payloadLen;
}
void TsSimpleRequestCmd::SetCmdParam(uint cmdID, uint seq)
{
    tsHead.nCommandID = cmdID;
    tsHead.nSeq = seq;
}

TsSimpleResponseCmd::TsSimpleResponseCmd()
{
    nResultCode = 0;
}
void TsSimpleResponseCmd::SetCmdParam(unsigned int cmdID, uint seq, short resultCode)
{
    int nPayloadLen = sizeof(nResultCode);
    tsHead.InitHead(cmdID, seq, nPayloadLen);
    nResultCode = resultCode;
}


TsLoginRequestCmd::TsLoginRequestCmd(uint seq)
{
    int nPayloadLen = sizeof(tsLoginInfo);
    tsHead.InitHead(CST_CMD_LOGIN, seq, nPayloadLen);
    memset(&tsLoginInfo, 0, nPayloadLen);
}
void TsLoginRequestCmd::SetCmdParam(const TsLoginInfo& loginInfo)
{
    memcpy(&tsLoginInfo, &loginInfo, sizeof(tsLoginInfo));
}


TsLoginResponseCmd::TsLoginResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nMediaPort);
    tsHead.InitHead(CST_CMD_LOGIN + 1, seq, nPayloadLen);
    nResultCode = 0;
    nMediaPort = 0;
}
void TsLoginResponseCmd::SetCmdParam(short errorCode, int mediaPort)
{
    nResultCode = errorCode;
    nMediaPort = mediaPort;
}

TsAddRoleInfoCmd::TsAddRoleInfoCmd(uint seq)
{
    int nPayloadLen = sizeof(tsRoleInfo);
    tsHead.InitHead(CST_CMD_ADD_ROLE_INFO, seq, nPayloadLen);
    UNS_ZERO(tsRoleInfo);
}
void TsAddRoleInfoCmd::SetCmdParam(const TsRoleInfo& roleInfo)
{
    memcpy(&tsRoleInfo, &roleInfo, sizeof(TsRoleInfo));
}
TsAddRoleInfoResponseCmd::TsAddRoleInfoResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nRoleID);
    tsHead.InitHead(CST_CMD_ADD_ROLE_INFO + 1, seq, nPayloadLen);
    nResultCode = 0;
    nRoleID = 0;
}

TsGetRoleInfoCmd::TsGetRoleInfoCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_ROLE_INFO, seq, nPayloadLen);
    UNS_ZERO(tsQueryCondition);
}

TsGetRoleInfoResponseCmd::TsGetRoleInfoResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_ROLE_INFO + 1, seq, nPayloadLen);
    nResultCode = 0;
    UNS_ZERO(tsQueryResult);
}

TsSetRoleInfoCmd::TsSetRoleInfoCmd(uint seq)
{
    int nPayloadLen = sizeof(tsRoleInfo);
    tsHead.InitHead(CST_CMD_SET_ROLE_INFO, seq, nPayloadLen);
    UNS_ZERO(tsRoleInfo);
}
void TsSetRoleInfoCmd::SetCmdParam(const TsRoleInfo& roleInfo)
{
    memcpy(&tsRoleInfo, &roleInfo, sizeof(TsRoleInfo));
}

TsDeleteRoleInfoCmd::TsDeleteRoleInfoCmd(uint seq)
{
    int nPayloadLen = sizeof(nRoleID);
    tsHead.InitHead(CST_CMD_DELETE_ROLE_INFO, seq, nPayloadLen);
    nRoleID = 0;
}

TsSetRolePrivilegeCmd::TsSetRolePrivilegeCmd(uint seq)
{
    int nPayloadLen = sizeof(tsRolePrivilege);
    tsHead.InitHead(CST_CMD_SET_ROLE_PRIVILEGE, seq, nPayloadLen);
    UNS_ZERO(tsRolePrivilege);
}
void TsSetRolePrivilegeCmd::SetCmdParam(const TsRolePrivilege& rolePrivilege)
{
    memcpy(&tsRolePrivilege, &rolePrivilege, sizeof(TsRolePrivilege));
}

TsGetRolePrivilegeCmd::TsGetRolePrivilegeCmd(uint seq)
{
    int nPayloadLen = sizeof(nRoleID);
    tsHead.InitHead(CST_CMD_GET_ROLE_PRIVILEGE, seq, nPayloadLen);
    nRoleID = 0;
}

TsGetRolePrivilegeResponseCmd::TsGetRolePrivilegeResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsRolePrivilege);
    tsHead.InitHead(CST_CMD_GET_ROLE_PRIVILEGE + 1, seq, nPayloadLen);
    nResultCode = 0;
    UNS_ZERO(tsRolePrivilege);
}

TsCheckUserExistedCmd::TsCheckUserExistedCmd(uint seq)
{
    int nPayloadLen = sizeof(szUserID);
    tsHead.InitHead(CST_CMD_CHECK_USER_EXISTED, seq, nPayloadLen);
    UNS_ZERO(szUserID);
}
void TsCheckUserExistedCmd::SetCmdParam(const char* userID)
{
    strcpy(szUserID, userID);
}

TsCheckUserExistedResponseCmd::TsCheckUserExistedResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nExistedFlag);
    tsHead.InitHead(CST_CMD_CHECK_USER_EXISTED + 1, seq, nPayloadLen);
    nResultCode = 0;
    nExistedFlag = 0;
}

TsAddUserInfoCmd::TsAddUserInfoCmd(uint seq)
{
    int nPayloadLen = sizeof(tsUserInfo);
    tsHead.InitHead(CST_CMD_ADD_USER_INFO, seq, nPayloadLen);
    UNS_ZERO(tsUserInfo);
}
void TsAddUserInfoCmd::SetCmdParam(const TsUserInfo& userInfo)
{
    memcpy(&tsUserInfo, &userInfo, sizeof(TsUserInfo));
}

TsGetUserInfoCmd::TsGetUserInfoCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_USER_INFO, seq, nPayloadLen);
    UNS_ZERO(tsQueryCondition);
}

TsGetUserInfoResponseCmd::TsGetUserInfoResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_USER_INFO + 1, seq, nPayloadLen);
    nResultCode = 0;
    UNS_ZERO(tsQueryResult);
}

TsSetUserInfoCmd::TsSetUserInfoCmd(uint seq)
{
    int nPayloadLen = sizeof(tsUserInfo);
    tsHead.InitHead(CST_CMD_SET_USER_INFO, seq, nPayloadLen);
    UNS_ZERO(tsUserInfo);
}
void TsSetUserInfoCmd::SetCmdParam(const TsUserInfo& userInfo)
{
    memcpy(&tsUserInfo, &userInfo, sizeof(TsUserInfo));
}

TsDeleteUserInfoCmd::TsDeleteUserInfoCmd(uint seq)
{
    int nPayloadLen = sizeof(szUserID);
    tsHead.InitHead(CST_CMD_DELETE_USER_INFO, seq, nPayloadLen);
    UNS_ZERO(szUserID);
}
void TsDeleteUserInfoCmd::SetCmdParam(const char* userID)
{
    strcpy(szUserID, userID);
}

TsGetRobotInfoCmd::TsGetRobotInfoCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_ROBOT_INFO, seq, nPayloadLen);
    memset(&tsQueryCondition, 0, nPayloadLen);
}

TsGetRobotInfoResponseCmd::TsGetRobotInfoResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_ROBOT_INFO + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&tsQueryResult, 0, sizeof(tsQueryResult));
}

TsGetRobotStatusCmd::TsGetRobotStatusCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_ROBOT_STATUS, seq, nPayloadLen);
    memset(&tsQueryCondition, 0, nPayloadLen);
}

TsGetRobotOnlineCountCmd::TsGetRobotOnlineCountCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_ROBOT_ONLINE_COUNT, seq, nPayloadLen);
    memset(&tsQueryCondition, 0, nPayloadLen);
}

TsGetRobotOnlineCountResponseCmd::TsGetRobotOnlineCountResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_ROBOT_ONLINE_COUNT + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&tsQueryResult, 0, sizeof(tsQueryResult));
}

TsGetOperationRecordCmd::TsGetOperationRecordCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_OPERATION_RECOTD, seq, nPayloadLen);
    memset(&tsQueryCondition, 0, nPayloadLen);
}

TsGetOperationRecordResponseCmd::TsGetOperationRecordResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_OPERATION_RECOTD + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&tsQueryResult, 0, sizeof(tsQueryResult));
}

TsCarStatusRecordCmd::TsCarStatusRecordCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_SENSOR_RECOTD, seq, nPayloadLen);
    memset(&tsQueryCondition, 0, nPayloadLen);
}

TsCarStatusRecordResponseCmd::TsCarStatusRecordResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_SENSOR_RECOTD + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&tsQueryResult, 0, sizeof(tsQueryResult));
}

TsCarStatusRecordSummaryCmd::TsCarStatusRecordSummaryCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_SENSOR_RECOTD_SUMMARY, seq, nPayloadLen);
    memset(&tsQueryCondition, 0, nPayloadLen);
}


TsCarStatusRecordSummaryResponseCmd::TsCarStatusRecordSummaryResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_SENSOR_RECOTD_SUMMARY + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&tsQueryResult, 0, sizeof(tsQueryResult));
}

TsMonitoredDvsRecordCmd::TsMonitoredDvsRecordCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_MONITOREDDVS_RECOTD, seq, nPayloadLen);
    memset(&tsQueryCondition, 0, nPayloadLen);
}

TsMonitoredDvsRecordResponseCmd::TsMonitoredDvsRecordResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_MONITOREDDVS_RECOTD + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&tsQueryResult, 0, sizeof(tsQueryResult));
}

TsMonitoredDvsRecordSummaryCmd::TsMonitoredDvsRecordSummaryCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_MONITOREDDVS_RECOTD_SUMMARY, seq, nPayloadLen);
    memset(&tsQueryCondition, 0, nPayloadLen);
}

TsMonitoredDvsRecordSummaryResponseCmd::TsMonitoredDvsRecordSummaryResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_MONITOREDDVS_RECOTD_SUMMARY + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&tsQueryResult, 0, sizeof(tsQueryResult));
}


TsLocationRecordCmd::TsLocationRecordCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_ROBOT_LOCATION, seq, nPayloadLen);
    memset(&tsQueryCondition, 0, nPayloadLen);
}

TsLocationResponseCmd::TsLocationResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_ROBOT_LOCATION + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&tsQueryResult, 0, sizeof(tsQueryResult));
}

TsPtzThreeDimensionalPosCmd::TsPtzThreeDimensionalPosCmd(uint seq)
{
    int nPayloadLen = sizeof(tsPtz3DParam);
    tsHead.InitHead(CST_CMD_ROBOT_PTZ_3DPOSITION, seq, nPayloadLen);
    memset(&tsPtz3DParam, 0, sizeof(tsPtz3DParam));
}
void TsPtzThreeDimensionalPosCmd::SetCmdParam(const TsPtz3DParam& ptz3DParam)
{
    memcpy(&tsPtz3DParam, &ptz3DParam, sizeof(TsPtz3DParam));
}

TsGetRobotStatusResponseCmd::TsGetRobotStatusResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_ROBOT_STATUS + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&tsQueryResult, 0, sizeof(tsQueryResult));
}

TsGetRobotMediaStatusResponseCmd::TsGetRobotMediaStatusResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(mediaStatus);
    tsHead.InitHead(CST_CMD_GET_LIVE_MEDIA_STATUS + 1, seq, nPayloadLen);
    nResultCode = 0;
    UNS_ZERO(mediaStatus);
}


TsRobotSimpleRequestCmd::TsRobotSimpleRequestCmd()
{
    memset(sRobotID, 0, ROBOT_ID_LEN);
}
void TsRobotSimpleRequestCmd::SetCmdParam(unsigned int cmdID, uint seq, const char* robotID)
{
    int nPayloadLen = ROBOT_ID_LEN;
    tsHead.InitHead(cmdID, seq, nPayloadLen);
    memcpy(sRobotID, robotID, ROBOT_ID_LEN);
}

TsGetVersionResponseCmd::TsGetVersionResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + MAX_VERSION_LEN;
    tsHead.InitHead(CST_CMD_GET_VERSION + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(szVersion, 0, MAX_VERSION_LEN);
}
void TsGetVersionResponseCmd::SetCmdParam(const char* version)
{
    if (NULL == version)
        return;

    int nLen = strlen(version);
    if (nLen >= MAX_VERSION_LEN)
        nLen = MAX_VERSION_LEN - 1;
    strncpy(szVersion, version, nLen);
}

TsGetMediaSummaryInfoResponseCmd::TsGetMediaSummaryInfoResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsSummaryInfo);
    tsHead.InitHead(CST_CMD_GET_MEDIA_SUMMARY_INFO + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&tsSummaryInfo, 0, sizeof(tsSummaryInfo));
}

TsSetRobotNameCmd::TsSetRobotNameCmd(uint seq)
{
    int nPayloadLen = ROBOT_ID_LEN + DEV_NAME_LEN;
    tsHead.InitHead(CST_CMD_SET_ROBOT_NAME, seq, nPayloadLen);
    memset(&sRobotID, 0, ROBOT_ID_LEN);
    memset(&sName, 0, DEV_NAME_LEN);
}
void TsSetRobotNameCmd::SetCmdParam(const char* robotID, const char* name)
{
    strcpy(sRobotID, robotID);
    strcpy(sName, name);
}


TsGetRobotNameResponseCmd::TsGetRobotNameResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + DEV_NAME_LEN;
    tsHead.InitHead(CST_CMD_GET_ROBOT_NAME + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&sName, 0, DEV_NAME_LEN);
}
void TsGetRobotNameResponseCmd::SetCmdParam(const char* name)
{
    strcpy(sName, name);
}

TsGetUnsDateTimeResponseCmd::TsGetUnsDateTimeResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nSeconds);
    tsHead.InitHead(CST_CMD_GET_UNS_DATE_TIME + 1, seq, nPayloadLen);
    nResultCode = 0;
    nSeconds = 0;
}

TsCreateDataChannelResponseCmd::TsCreateDataChannelResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nDataChannelID);
    tsHead.InitHead(CST_CMD_CREATE_DATA_CHANNEL + 1, seq, nPayloadLen);
    nResultCode = 0;
    nDataChannelID = 0;
}
void TsCreateDataChannelResponseCmd::SetCmdParam(short resultCode, unsigned short dataChannelID)
{
    nResultCode = resultCode;
    nDataChannelID = dataChannelID;
}


TsStartLivePreviewCmd::TsStartLivePreviewCmd(uint seq)
{
    int nPayloadLen = sizeof(tsMediaSourceID) + sizeof(nDataChannelID);
    tsHead.InitHead(CST_CMD_START_LIVE_PREVIEW, seq, nPayloadLen);
    memset(&tsMediaSourceID, 0, sizeof(tsMediaSourceID));
    nDataChannelID = 0;
}
void TsStartLivePreviewCmd::SetCmdParam(const TsMediaSourceID& mediaSourceID, unsigned short dataChannelID)
{
    memcpy(&tsMediaSourceID, &mediaSourceID, sizeof(tsMediaSourceID));
    nDataChannelID = dataChannelID;
}

TsStartLivePreviewResponseCmd::TsStartLivePreviewResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nConsumerID);
    tsHead.InitHead(CST_CMD_START_LIVE_PREVIEW + 1, seq, nPayloadLen);

    nResultCode = 0;
    nConsumerID = 0;
}

TsStartTalkbackResponseCmd::TsStartTalkbackResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nConsumerID);
    tsHead.InitHead(CST_CMD_START_TALKBACK + 1, seq, nPayloadLen);

    nResultCode = 0;
    nConsumerID = 0;
}

TsStopTalkbackResponseCmd::TsStopTalkbackResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nConsumerID);
    tsHead.InitHead(CST_CMD_STOP_TALKBACK + 1, seq, nPayloadLen);

    nResultCode = 0;
    nConsumerID = 0;
}

TsStopLivePreviewCmd::TsStopLivePreviewCmd(uint seq)
{
    int nPayloadLen = sizeof(nConsumerID) + sizeof(tsMediaSourceID);
    tsHead.InitHead(CST_CMD_STOP_LIVE_PREVIEW, seq, nPayloadLen);
    nConsumerID = 0;
    memset(&tsMediaSourceID, 0, sizeof(tsMediaSourceID));
}

TsStartTalkbackCmd::TsStartTalkbackCmd(uint seq)
{
    int nPayloadLen = sizeof(tsMediaSourceID) + sizeof(nConsumerID);
    tsHead.InitHead(CST_CMD_START_TALKBACK, seq, nPayloadLen);
    memset(&tsMediaSourceID, 0, sizeof(tsMediaSourceID));
    nConsumerID = 0;
}
void TsStartTalkbackCmd::SetCmdParam(const TsMediaSourceID& mediaSourceID, int consumerID)
{
    memcpy(&tsMediaSourceID, &mediaSourceID, sizeof(tsMediaSourceID));
    nConsumerID = consumerID;
}

TsStopTalkbackCmd::TsStopTalkbackCmd(uint seq)
{
    int nPayloadLen = sizeof(tsMediaSourceID) + sizeof(nConsumerID);
    tsHead.InitHead(CST_CMD_STOP_TALKBACK, seq, nPayloadLen);
    memset(&tsMediaSourceID, 0, sizeof(tsMediaSourceID));
    nConsumerID = 0;
}
void TsStopTalkbackCmd::SetCmdParam(const TsMediaSourceID& mediaSourceID, int consumerID)
{
    memcpy(&tsMediaSourceID, &mediaSourceID, sizeof(tsMediaSourceID));
    nConsumerID = consumerID;
}

TsStartMediaProxyCmd::TsStartMediaProxyCmd(uint seq)
{
    int nPayloadLen = sizeof(tsChannelInfo);
    tsHead.InitHead(CST_CMD_START_MEDIE_PROXY, seq, nPayloadLen);
    UNS_ZERO(tsChannelInfo);
}
void TsStartMediaProxyCmd::SetCmdParam(const TsMediaChannelInfo& channelInfo)
{
    memcpy(&tsChannelInfo, &channelInfo, sizeof(tsChannelInfo));
}

TsGetRecordPolicyCmd::TsGetRecordPolicyCmd(uint seq)
{
    int nPayloadLen = ROBOT_ID_LEN;
    tsHead.InitHead(CST_CMD_GET_RECORD_POLICY, seq, nPayloadLen);
    memset(sRobotID, 0, ROBOT_ID_LEN);
}
void TsGetRecordPolicyCmd::SetCmdParam(const char* robotID)
{
    if (NULL == robotID)
        return;
    strcpy(sRobotID, robotID);
}

TsGetRecordPolicyResponseCmd::TsGetRecordPolicyResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(TsRecordPolicy) * MAX_ROBOT_NUM + sizeof(nCount);
    tsHead.InitHead(CST_CMD_GET_RECORD_POLICY + 1, seq, nPayloadLen);

    nResultCode = 0;
    memset(arrRecordPolicy, 0, sizeof(TsRecordPolicy) * MAX_ROBOT_NUM);
    nCount = 0;
}
void TsGetRecordPolicyResponseCmd::SetCmdParam(short ret, TsRecordPolicy* pRecordPolicy, unsigned short count)
{
    nResultCode = ret;
    if (arrRecordPolicy != pRecordPolicy)
        memcpy(arrRecordPolicy, pRecordPolicy, sizeof(TsRecordPolicy) * count);
    nCount = count;
}

TsSetRecordPolicyCmd::TsSetRecordPolicyCmd(uint seq)
{
    int nPayloadLen = sizeof(TsRecordPolicy);
    tsHead.InitHead(CST_CMD_SET_RECORD_POLICY, seq, nPayloadLen);
    memset(&tsRecordPolicy, 0, nPayloadLen);
}
void TsSetRecordPolicyCmd::SetCmdParam(const TsRecordPolicy& recordPolicy)
{
    memcpy(&tsRecordPolicy, &recordPolicy, sizeof(TsRecordPolicy));
}

TsGetRecordStatusResponseCmd::TsGetRecordStatusResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResult) + sizeof(tsStatus);
    tsHead.InitHead(CST_CMD_GET_RECORD_STATUS + 1, seq, nPayloadLen);
    nResult = 0;
    UNS_ZERO(tsStatus);
}
void TsGetRecordStatusResponseCmd::SetCmdParam(const TsRobotMediaStatus& status)
{
    memcpy(&tsStatus, &status, sizeof(tsStatus));
}

TsGetRecordExpireTimeResponseCmd::TsGetRecordExpireTimeResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nExpireTime);
    tsHead.InitHead(CST_CMD_GET_RECORD_EXPIRE_TIME + 1, seq, nPayloadLen);
    nResultCode = 0;
    nExpireTime = 0;
}
void TsGetRecordExpireTimeResponseCmd::SetCmdParam(short ret, unsigned int expireTime)
{
    nResultCode = ret;
    nExpireTime = expireTime;
}

TsSetRecordExpireTimeCmd::TsSetRecordExpireTimeCmd(uint seq)
{
    int nPayloadLen = sizeof(nExpireTime);
    tsHead.InitHead(CST_CMD_SET_RECORD_EXPIRE_TIME, seq, nPayloadLen);
    nExpireTime = 0;
}
void TsSetRecordExpireTimeCmd::SetCmdParam(unsigned int expireTime)
{
    nExpireTime = expireTime;
}


TsGetRecordCalendarCmd::TsGetRecordCalendarCmd(uint seq)
{
    int nPayloadLen = ROBOT_ID_LEN + sizeof(nYearMonth);
    tsHead.InitHead(CST_CMD_GET_RECORD_CALENDAR, seq, nPayloadLen);
    UNS_ZERO(sRobotID);
    nYearMonth = 0;
}
void TsGetRecordCalendarCmd::SetCmdParam(const char* robotID, unsigned int yearMonth)
{
    strcpy(sRobotID, robotID);
    nYearMonth = yearMonth;
}

TsGetRecordCalendarResponseCmd::TsGetRecordCalendarResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsRecordCalenar);
    tsHead.InitHead(CST_CMD_GET_RECORD_CALENDAR + 1, seq, nPayloadLen);
    nResultCode = 0;
    UNS_ZERO(tsRecordCalenar);
}

TsStorageQueryCmd::TsStorageQueryCmd(uint seq)
{
    memset(&tsQueryCondition, 0, sizeof(TsStorageQueryCondition));
}
void TsStorageQueryCmd::SetCmdParam(uint seq, TeStorageType storageType, const TsStorageQueryCondition& queryCondition)
{
    int nPayloadLen = sizeof(queryCondition);
    if (ENM_STORAGE_T_RECORD == storageType)
        tsHead.InitHead(CST_CMD_RECORD_QUERY, seq, nPayloadLen);
    else
        tsHead.InitHead(CST_CMD_SNAPSHOT_QUERY, seq, nPayloadLen);

    memcpy(&tsQueryCondition, &queryCondition, sizeof(TsStorageQueryCondition));
}

TsStorageQueryResponseCmd::TsStorageQueryResponseCmd(uint seq)
{
    nResultCode = 0;
    memset(&tsQueryResult, 0, sizeof(TsStorageQueryResult));
}
void TsStorageQueryResponseCmd::SetCmdParam(uint seq, TeStorageType storageType, short ret, const TsStorageQueryResult* queryResult)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(TsStorageQueryResult);
    if (ENM_STORAGE_T_RECORD == storageType)
        tsHead.InitHead(CST_CMD_RECORD_QUERY + 1, seq, nPayloadLen);
    else
        tsHead.InitHead(CST_CMD_SNAPSHOT_QUERY + 1, seq, nPayloadLen);

    nResultCode = ret;
    if (NULL != queryResult && &tsQueryResult != queryResult)
        memcpy(&tsQueryResult, queryResult, sizeof(TsStorageQueryResult));
}


TsStartRetrievalCmd::TsStartRetrievalCmd(uint seq)
{
    int nPayloadLen = sizeof(tsRecordInfo) + sizeof(nDataChannelID) + sizeof(bSkipSpace);
    tsHead.InitHead(CST_CMD_START_RETRIEVAL, seq, nPayloadLen);

    memset(&tsRecordInfo, 0, sizeof(TsRetrievalInfo));
    nDataChannelID = 0;
    bSkipSpace = 0;
}
void TsStartRetrievalCmd::SetCmdParam(const TsRetrievalInfo& recordInfo, unsigned short dataChannelID, bool skipSpace)
{
    memcpy(&tsRecordInfo, &recordInfo, sizeof(TsRetrievalInfo));
    nDataChannelID = dataChannelID;
    bSkipSpace = skipSpace;
}

TsStartRetrievalResponseCmd::TsStartRetrievalResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nRetrievalID);
    tsHead.InitHead(CST_CMD_START_RETRIEVAL + 1, seq, nPayloadLen);

    nResultCode = 0;
    nRetrievalID = 0;
    nRecordBeginTime = 0;
}
void TsStartRetrievalResponseCmd::SetCmdParam(short resultCode, unsigned short retrievalID, unsigned int recordBeginTime)
{
    nResultCode = resultCode;
    nRetrievalID = retrievalID;
    nRecordBeginTime = recordBeginTime;
}

TsStopRetrievalCmd::TsStopRetrievalCmd(uint seq)
{
    int nPayloadLen = sizeof(nRetrievalID);
    tsHead.InitHead(CST_CMD_STOP_RETRIEVAL, seq, nPayloadLen);
    nRetrievalID = 0;
}
void TsStopRetrievalCmd::SetCmdParam(unsigned short retrievalID)
{
    nRetrievalID = retrievalID;
}

TsRetrievalCtrlCmd::TsRetrievalCtrlCmd(uint seq)
{
    int nPayloadLen = sizeof(nRetrievalID) + sizeof(nCtrlType) + sizeof(dCtrlParam);
    tsHead.InitHead(CST_CMD_RETRIEVAL_CTRL, seq, nPayloadLen);

    nRetrievalID = 0;
    nCtrlType = 0;
    dCtrlParam = 0;
}
void TsRetrievalCtrlCmd::SetCmdParam(unsigned short retrievalID, unsigned short ctrlType, double ctrlParam)
{
    nRetrievalID = retrievalID;
    nCtrlType = ctrlType;
    dCtrlParam = ctrlParam;
}

// TsRetrievalStatusCmd::TsRetrievalStatusCmd(uint seq)
// {
// 	int nPayloadLen = sizeof(nRetrievalID) + sizeof(nRetrievalStatus);
// 	tsHead.InitHead(CST_CMD_RETRIEVAL_STATUS, seq, nPayloadLen);
//
// 	nRetrievalID = 0;
// 	nRetrievalStatus = 0;
// }
// void TsRetrievalStatusCmd::SetCmdParam(unsigned short retrievalID, int retrievalStatus)
// {
// 	nRetrievalID = retrievalID;
// 	nRetrievalStatus = retrievalStatus;
// }

TsSetRetrievalTimeCmd::TsSetRetrievalTimeCmd(uint seq)
{
    int nPayloadLen = sizeof(nBeginSecond) + sizeof(nEndSecond);
    tsHead.InitHead(CST_CMD_SET_RETRIEVAL_TIME, seq, nPayloadLen);

    nBeginSecond = 0;
    nEndSecond = 0;
}
void TsSetRetrievalTimeCmd::SetCmdParam(uint beginSecond, uint endSecond)
{
    nBeginSecond = beginSecond;
    nEndSecond = endSecond;
}

TsSetSkipBlandSpaceCmd::TsSetSkipBlandSpaceCmd(uint seq)
{
    int nPayloadLen = sizeof(bFlag);
    tsHead.InitHead(CST_CMD_SET_SKIP_BLAND_SPACE, seq, nPayloadLen);
    bFlag = false;
}

TsSetRetrievalRateCmd::TsSetRetrievalRateCmd(uint seq)
{
    int nPayloadLen = sizeof(fRate) + sizeof(nCurrRetrievalMsec);
    tsHead.InitHead(CST_CMD_SET_RETRIEVAL_RATE, seq, nPayloadLen);
    fRate = 0.0;
}

void TsSetRetrievalRateCmd::SetCmdParam(float rate, INT64 currRetrievalMsec)
{
    fRate = rate;
    nCurrRetrievalMsec = currRetrievalMsec;
}

TsSetRetrievalRateResponseCmd::TsSetRetrievalRateResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nLocateTimestamp);
    tsHead.InitHead(CST_CMD_SET_RETRIEVAL_RATE + 1, seq, nPayloadLen);
    nResultCode = 0;
    nLocateTimestamp = 0;
}

TsStartChannelMediaCmd::TsStartChannelMediaCmd(uint seq)
{
    int nPayloadLen = sizeof(nChannelID) + sizeof(nDataChannelID) + sizeof(nBeginMsec) + sizeof(nEndMsec);
    tsHead.InitHead(CST_CMD_START_CHANNEL_MEDIA, seq, nPayloadLen);

    nChannelID = 0;
    nDataChannelID = 0;
}
void TsStartChannelMediaCmd::SetCmdParam(ushort channelID, uint dataChannelID, INT64 beginMsec, INT64 endMsec)
{
    nChannelID = channelID;
    nDataChannelID = dataChannelID;
    nBeginMsec = beginMsec;
    nEndMsec = endMsec;
}

TsStopChannelMediaCmd::TsStopChannelMediaCmd(uint seq)
{
    int nPayloadLen = sizeof(nChannelID);
    tsHead.InitHead(CST_CMD_STOP_CHANNEL_MEDIA, seq, nPayloadLen);

    nChannelID = 0;
}

TsRetrievalLocateTimeCmd::TsRetrievalLocateTimeCmd(uint seq)
{
    int nPayloadLen = sizeof(nSecond);
    tsHead.InitHead(CST_CMD_RETRIEVAL_LOCATE_TIME, seq, nPayloadLen);

    nSecond = 0;
}

TsRetrievalLocateTimeResponseCmd::TsRetrievalLocateTimeResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsRetrievalLocateTime);
    tsHead.InitHead(CST_CMD_RETRIEVAL_LOCATE_TIME + 1, seq, nPayloadLen);
    nResultCode = 0;
    UNS_ZERO(tsRetrievalLocateTime);
}

TsBrowseCmd::TsBrowseCmd(uint seq)
{
    int nPayloadLen = sizeof(nSecond);
    tsHead.InitHead(CST_CMD_BROWSE, seq, nPayloadLen);

    nSecond = 0;
}

TsSnapshotCtrlCmd::TsSnapshotCtrlCmd(uint seq)
{
    int nPayloadLen = sizeof(tsMediaSourceID) + sizeof(nCtrlType) + sizeof(tsSnapshotTask);
    tsHead.InitHead(CST_CMD_SNAPSHOT_CTRL, seq, nPayloadLen);

    memset(&tsMediaSourceID, 0, sizeof(TsMediaSourceID));
    nCtrlType = 0;

    memset(&tsSnapshotTask, 0, sizeof(TsSnapshotTask));
}
void TsSnapshotCtrlCmd::SetCmdParam(const TsMediaSourceID& mediaSourceID, unsigned short snapshotCtrlType, const TsSnapshotTask* snapshotTask)
{
    memcpy(&tsMediaSourceID, &mediaSourceID, sizeof(TsMediaSourceID));
    nCtrlType = snapshotCtrlType;

    if (ENM_START_SNAPSHOT == snapshotCtrlType && NULL != snapshotTask)
        memcpy(&tsSnapshotTask, snapshotTask, sizeof(TsSnapshotTask));
}

TsSnapshotResponseCmd::TsSnapshotResponseCmd(uint seq)
{
    UNS_ZERO(tsMediaFrameHead);
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsMediaFrameHead) + sizeof(tsMediaFrameHead.nDataLength);

    tsHead.InitHead(CST_CMD_SNAPSHOT_CTRL + 1, seq, nPayloadLen);

    nResultCode = 0;
}
void TsSnapshotResponseCmd::SetCmdParam(const TsMediaFrameHead& frameHead)
{
    memcpy(&tsMediaFrameHead, &frameHead, sizeof(tsMediaFrameHead));
    tsHead.nPayloadLen = sizeof(nResultCode) + sizeof(tsMediaFrameHead) + sizeof(tsMediaFrameHead.nDataLength);
}

TsStartMsgTransmitCmd::TsStartMsgTransmitCmd(uint seq)
{
    int nPayloadLen = sizeof(nDataChannel);
    tsHead.InitHead(CST_CMD_START_MSG_TRANSMIT, seq, nPayloadLen);

    nDataChannel = 0;
}

TsDvsUpgradeCmd::TsDvsUpgradeCmd(uint seq)
{
    int nPayloadLen = sizeof(nDvsType) + ROBOT_ID_LEN + MAX_FILE_NAME_LEN + sizeof(nFileSize) + sizeof(nDataChannelID);
    tsHead.InitHead(CST_CMD_DVS_UPGRADE, seq, nPayloadLen);

    nDvsType = 0;
    memset(sRobotID, 0, ROBOT_ID_LEN);
    memset(sFileName, 0, MAX_FILE_NAME_LEN);
    nFileSize = 0;
    nDataChannelID = 0;
}
void TsDvsUpgradeCmd::SetCmdParam(unsigned short dvsType, const char* robotID, const char* fileName, unsigned int fileSize, unsigned short dataChannelID)
{
    nDvsType = dvsType;
    if (ENM_DVS_ROBOT == dvsType && NULL != robotID)
        memcpy(sRobotID, robotID, ROBOT_ID_LEN);

    strcpy(sFileName, fileName);
    nFileSize = fileSize;
    nDataChannelID = dataChannelID;
}

TsDvsUpgradeResponseCmd::TsDvsUpgradeResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nDataChannelID);
    tsHead.InitHead(CST_CMD_DVS_UPGRADE + 1, seq, nPayloadLen);

    nResultCode = 0;
    nDataChannelID = 0;
}
void TsDvsUpgradeResponseCmd::SetCmdParam(short resuleCode, unsigned short dataChannelID)
{
    nResultCode = resuleCode;
    nDataChannelID = dataChannelID;
}

TsDvsUpgradeStatusCmd::TsDvsUpgradeStatusCmd(uint seq)
{
    int nPayloadLen = sizeof(TsDvsUpgradeStatus);
    tsHead.InitHead(CST_CMD_UPGRADE_STATUS, seq, nPayloadLen);

    memset(&tsStatus, 0, nPayloadLen);
}
void TsDvsUpgradeStatusCmd::SetCmdParam(const TsDvsUpgradeStatus& upGradeStatus)
{
    memcpy(&tsStatus, &upGradeStatus, sizeof(TsDvsUpgradeStatus));
}

/************************************************************************************************************************************************************/
TsCtrlRobotMotionCmd::TsCtrlRobotMotionCmd(uint seq)
{
    int nPayloadLen = sizeof(tsRobotMotion);
    tsHead.InitHead(CST_CMD_CTRL_ROBOT_MOTION, seq, nPayloadLen);
    memset(&tsRobotMotion, 0, nPayloadLen);
}
void TsCtrlRobotMotionCmd::SetCmdParam(const char* robotID, short speed)
{
    memcpy(tsRobotMotion.sRobotID, robotID, ROBOT_ID_LEN);
    tsRobotMotion.nSpeed = speed;
}

TsSetRobotPressureCmd::TsSetRobotPressureCmd(uint seq)
{
    int nPayloadLen = sizeof(tsRobotPressure);
    tsHead.InitHead(CST_CMD_SET_ROBOT_PRESSURE, seq, nPayloadLen);
    memset(&tsRobotPressure, 0, nPayloadLen);
}
void TsSetRobotPressureCmd::SetCmdParam(const char* robotID, unsigned short pressure)
{
    memcpy(tsRobotPressure.sRobotID, robotID, ROBOT_ID_LEN);
    tsRobotPressure.nPressure = pressure;
}

TsGetRobotLampResponseCmd::TsGetRobotLampResponseCmd(uint seq)
{
    int nPlayloadLen = sizeof(nResultCode) + sizeof(TsRobotLampStatus);
    tsHead.InitHead(CST_CMD_GET_ROBOT_LAMP + 1, seq, nPlayloadLen);
    nResultCode = 0;
    UNS_ZERO(tsLampStatus);
}
TsSetRobotLampCmd::TsSetRobotLampCmd(uint seq)
{
    int nPayloadLen = sizeof(tsRobotLamp);
    tsHead.InitHead(CST_CMD_SET_ROBOT_LAMP, seq, nPayloadLen);
    memset(&tsRobotLamp, 0, nPayloadLen);
}
void TsSetRobotLampCmd::SetCmdParam(const char* robotID, unsigned short lampID, unsigned char lamp)
{
    strcpy(tsRobotLamp.sRobotID, robotID);
    tsRobotLamp.lamp.nLampID = lampID;
    tsRobotLamp.lamp.nLamp = lamp;
}

TsGetRobotAvoidObstacleResponseCmd::TsGetRobotAvoidObstacleResponseCmd(uint seq)
{
    int nPlayloadLen = sizeof(nResultCode) + sizeof(TsRobotLampStatus);
    tsHead.InitHead(CST_CMD_GET_AVOID_OBSTACLE + 1, seq, nPlayloadLen);
    nResultCode = 0;
    UNS_ZERO(tsAvoidObstacle);
}

TsSetRobotAvoidObstacleCmd::TsSetRobotAvoidObstacleCmd(uint seq)
{
    int nPayloadLen = sizeof(tsAvoidObstacle);
    tsHead.InitHead(CST_CMD_SET_AVOID_OBSTACLE, seq, nPayloadLen);
    UNS_ZERO(tsAvoidObstacle);
}
void TsSetRobotAvoidObstacleCmd::SetCmdParam(const char* robotID, ushort avoidObstacle)
{
    strcpy(tsAvoidObstacle.sRobotID, robotID);
    tsAvoidObstacle.nAvoidObstacle = avoidObstacle;
}

TsRobotParkingCmd::TsRobotParkingCmd(uint seq)
{
    int nPayloadLen = sizeof(tsRobotParking);
    tsHead.InitHead(CST_CMD_ROBOT_PARKING, seq, nPayloadLen);
    memset(&tsRobotParking, 0, nPayloadLen);
}

TsRobotTourCtrlCmd::TsRobotTourCtrlCmd(uint seq)
{
    int nPayloadLen = sizeof(tsRobotTourCtrl);
    tsHead.InitHead(CST_CMD_ROBOT_TOUR_CTRL, seq, nPayloadLen);
    memset(&tsRobotTourCtrl, 0, nPayloadLen);
}

void TsRobotParkingCmd::SetCmdParam(const char* robotID, unsigned char parking)
{
    memcpy(tsRobotParking.sRobotID, robotID, ROBOT_ID_LEN);
    tsRobotParking.nParking = parking;
}

void TsRobotTourCtrlCmd::SetCmdParam(const char* robotID, unsigned char action)
{
    memcpy(tsRobotTourCtrl.sRobotID, robotID, ROBOT_ID_LEN);
    tsRobotTourCtrl.nAction = action;
}

TsRobotLocationCmd::TsRobotLocationCmd(uint cmdID, uint seq)
{
    int nPayloadLen = sizeof(tsLocation);
    tsHead.InitHead(cmdID, seq, nPayloadLen);
    memset(&tsLocation, 0, nPayloadLen);
}
void TsRobotLocationCmd::SetCmdParam(const char* robotID, int location)
{
    memcpy(tsLocation.sRobotID, robotID, ROBOT_ID_LEN);
    tsLocation.nLocation = location;
}

TsRobotManualTourCmd::TsRobotManualTourCmd(uint seq)
{
    int nPayloadLen = sizeof(tsManualTourParam);
    tsHead.InitHead(CST_CMD_ROBOT_MANUAL_TOUR, seq, nPayloadLen);
    UNS_ZERO(tsManualTourParam);
}
void TsRobotManualTourCmd::SetCmdParam(const char* robotID, ushort action)
{
    strcpy(tsManualTourParam.sRobotID, robotID);
    tsManualTourParam.nAction = action;
}

TsSetRobotTourCmd::TsSetRobotTourCmd(uint seq)
{
    int nPayloadLen = sizeof(TsRobotTour);
    tsHead.InitHead(CST_CMD_SET_ROBOT_TOUR, seq, nPayloadLen);
    memset(&tsRobotTour, 0, nPayloadLen);
}
void TsSetRobotTourCmd::SetCmdParam(const TsRobotTour& robotTour)
{
    memcpy(&tsRobotTour, &robotTour, sizeof(TsRobotTour));
}

TsGetRobotTourResponseCmd::TsGetRobotTourResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsRobotTour);
    tsHead.InitHead(CST_CMD_GET_ROBOT_TOUR + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&tsRobotTour, 0, sizeof(TsRobotTour));
}

TsRobotAutoTourCmd::TsRobotAutoTourCmd(uint seq)
{
    int nPayloadLen = sizeof(TsRobotAutoTour);
    tsHead.InitHead(CST_CMD_ROBOT_AUTO_TOUR, seq, nPayloadLen);
    memset(&tsAutoTour, 0, nPayloadLen);
}
void TsRobotAutoTourCmd::SetCmdParam(const TsRobotAutoTour& autoTour)
{
    memcpy(&tsAutoTour, &autoTour, sizeof(TsRobotAutoTour));
}

TsRobotChargeCmd::TsRobotChargeCmd(uint seq)
{
    int nPayloadLen = sizeof(TsRobotChargeCtrl);
    tsHead.InitHead(CST_CMD_ROBOT_CHARGE, seq, nPayloadLen);
    memset(&tsChargeCtrl, 0, nPayloadLen);
}
void TsRobotChargeCmd::SetCmdParam(const TsRobotChargeCtrl& chargeCtrl)
{
    memcpy(&tsChargeCtrl, &chargeCtrl, sizeof(TsRobotChargeCtrl));
}

TsRobotPtzCtrlCmd::TsRobotPtzCtrlCmd(uint seq)
{
    int nPayloadLen = sizeof(TsRobotPtzCtrl);
    tsHead.InitHead(CST_CMD_ROBOT_PTZ_CTRL, seq, nPayloadLen);
    memset(&tsPtzCtrl, 0, nPayloadLen);
}
void TsRobotPtzCtrlCmd::SetCmdParam(const TsRobotPtzCtrl& ptzCtrl)
{
    memcpy(&tsPtzCtrl, &ptzCtrl, sizeof(TsRobotPtzCtrl));
}

TsRobotArmCtrlCmd::TsRobotArmCtrlCmd(uint seq)
{
    int nPayloadLen = sizeof(TsRobotArmCtrl);
    tsHead.InitHead(CST_CMD_ROBOT_ARM_CTRL, seq, nPayloadLen);
    memset(&tsArmCtrl, 0, nPayloadLen);
}
void TsRobotArmCtrlCmd::SetCmdParam(const TsRobotArmCtrl& armCtrl)
{
    memcpy(&tsArmCtrl, &armCtrl, sizeof(TsRobotArmCtrl));
}

TsGetAlarmPolicyResponseCmd::TsGetAlarmPolicyResponseCmd(uint seq, uint cmdID)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsAlarmPolicy);
    tsHead.InitHead(cmdID, seq, nPayloadLen);

    nResultCode = 0;
    memset(&tsAlarmPolicy, 0, sizeof(TsAlarmPolicy));
}
void TsGetAlarmPolicyResponseCmd::SetCmdParam(short resultCode, const TsAlarmPolicy& alarmPolicy)
{
    nResultCode = resultCode;
    if (&tsAlarmPolicy != &alarmPolicy)
        memcpy(&tsAlarmPolicy, &alarmPolicy, sizeof(tsAlarmPolicy));
}

TsSetAlarmPolicyCmd::TsSetAlarmPolicyCmd(uint seq)
{
    int nPayloadLen = sizeof(TsAlarmPolicy);
    tsHead.InitHead(CST_CMD_SET_ALARM_POLICY, seq, nPayloadLen);
    memset(&tsAlarmPolicy, 0, nPayloadLen);
}
void TsSetAlarmPolicyCmd::SetCmd(uint cmdID)
{
    tsHead.nCommandID = cmdID;
}
void TsSetAlarmPolicyCmd::SetCmdParam(const TsAlarmPolicy& alarmPolicy)
{
    if (&tsAlarmPolicy != &alarmPolicy)
        memcpy(&tsAlarmPolicy, &alarmPolicy, sizeof(TsAlarmPolicy));
}

TsAlarmLogQueryCmd::TsAlarmLogQueryCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_QUERY_ALARM_LOG, seq, nPayloadLen);
    memset(&tsQueryCondition, 0, nPayloadLen);
}
void TsAlarmLogQueryCmd::SetCmdParam(const TsAlarmLogQueryCondition& queryCondition)
{
    if (&tsQueryCondition != &queryCondition)
        memcpy(&tsQueryCondition, &queryCondition, sizeof(tsQueryCondition));
}

TsAlarmLogQueryResponseCmd::TsAlarmLogQueryResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_QUERY_ALARM_LOG + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&tsQueryResult, 0, sizeof(tsQueryResult));
}
void TsAlarmLogQueryResponseCmd::SetCmdParam(short resultCode, const TsAlarmLogQueryResult& queryResult)
{
    nResultCode = resultCode;
    if (&tsQueryResult != &queryResult)
        memcpy(&tsQueryResult, &queryResult, sizeof(tsQueryResult));
}

TsAlarmSummaryQueryCmd::TsAlarmSummaryQueryCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_QUERY_ALARM_SUMMARY, seq, nPayloadLen);
    UNS_ZERO(tsQueryCondition);
}

void TsAlarmSummaryQueryCmd::SetCmdParam(const TsAlarmLogQueryCondition& queryCondition)
{
    if (&tsQueryCondition != &queryCondition)
        memcpy(&tsQueryCondition, &queryCondition, sizeof(tsQueryCondition));
}

TsAlarmSummaryQueryResponseCmd::TsAlarmSummaryQueryResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_QUERY_ALARM_SUMMARY + 1, seq, nPayloadLen);
    nResultCode = 0;
    UNS_ZERO(tsQueryResult);
}
void TsAlarmSummaryQueryResponseCmd::SetCmdParam(short resultCode, const TsAlarmSummaryQueryResult& queryResult)
{
    nResultCode = resultCode;
    if (&tsQueryResult != &queryResult)
        memcpy(&tsQueryResult, &queryResult, sizeof(tsQueryResult));
}

TsAddPipeGalleryCmd::TsAddPipeGalleryCmd(uint seq)
{
    int nPayloadLen = sizeof(tsPipeGallery);
    tsHead.InitHead(CST_CMD_ADD_PIPE_GALLERY, seq, nPayloadLen);
    UNS_ZERO(tsPipeGallery);
}
TsAddPipeGalleryResponseCmd::TsAddPipeGalleryResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nGalleryID);
    tsHead.InitHead(CST_CMD_ADD_PIPE_GALLERY + 1, seq, nPayloadLen);
    nResultCode = 0;
    nGalleryID = 0;
}
TsGetPipeGalleryCmd::TsGetPipeGalleryCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_PIPE_GALLERY, seq, nPayloadLen);
    UNS_ZERO(tsQueryCondition);
}
TsGetPipeGalleryResponseCmd::TsGetPipeGalleryResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_PIPE_GALLERY + 1, seq, nPayloadLen);
    nResultCode = 0;
    UNS_ZERO(tsQueryResult);
}
TsSetPipeGalleryCmd::TsSetPipeGalleryCmd(uint seq)
{
    int nPayloadLen = sizeof(tsPipeGallery);
    tsHead.InitHead(CST_CMD_SET_PIPE_GALLERY, seq, nPayloadLen);
    UNS_ZERO(tsPipeGallery);
}
TsDelPipeGalleryCmd::TsDelPipeGalleryCmd(uint seq)
{
    int nPayloadLen = sizeof(nGalleryID);
    tsHead.InitHead(CST_CMD_DEL_PIPE_GALLERY, seq, nPayloadLen);
    nGalleryID = 0;
}


TsAddTourStationCmd::TsAddTourStationCmd(uint seq)
{
    int nPayloadLen = sizeof(tsTourStation);
    tsHead.InitHead(CST_CMD_ADD_TOUR_STATION, seq, nPayloadLen);
    UNS_ZERO(tsTourStation);
}
TsAddTourStationResponseCmd::TsAddTourStationResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nStationID);
    tsHead.InitHead(CST_CMD_ADD_TOUR_STATION + 1, seq, nPayloadLen);
    nResultCode = 0;	//处理结果
    nStationID = 0;		//站点ID
}
TsGetTourStationCmd::TsGetTourStationCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_TOUR_STATION, seq, nPayloadLen);
    UNS_ZERO(tsQueryCondition);
}
TsGetTourStationResponseCmd::TsGetTourStationResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_TOUR_STATION + 1, seq, nPayloadLen);
    nResultCode = 0;	//处理结果
    UNS_ZERO(tsQueryResult);	//站点信息查询结果
}
TsSetTourStationCmd::TsSetTourStationCmd(uint seq)
{
    int nPayloadLen = sizeof(tsTourStation);
    tsHead.InitHead(CST_CMD_SET_TOUR_STATION, seq, nPayloadLen);
    UNS_ZERO(tsTourStation);
}
TsDelTourStationCmd::TsDelTourStationCmd(uint seq)
{
    int nPayloadLen = sizeof(nStationID);
    tsHead.InitHead(CST_CMD_DEL_TOUR_STATION, seq, nPayloadLen);
    nStationID = 0;
}


TsAddTourLineCmd::TsAddTourLineCmd(uint seq)
{
    int nPayloadLen = sizeof(tsTourLine);
    tsHead.InitHead(CST_CMD_ADD_TOUR_LINE, seq, nPayloadLen);
    UNS_ZERO(tsTourLine);
}
TsAddTourLineResponseCmd::TsAddTourLineResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nLineID);
    tsHead.InitHead(CST_CMD_ADD_TOUR_LINE + 1, seq, nPayloadLen);
    nResultCode = 0;
    nLineID = 0;
}
TsGetTourLineCmd::TsGetTourLineCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_TOUR_LINE, seq, nPayloadLen);
    UNS_ZERO(tsQueryCondition);
}
TsGetTourLineResponseCmd::TsGetTourLineResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_TOUR_LINE + 1, seq, nPayloadLen);
    nResultCode = 0;
    UNS_ZERO(tsQueryResult);
}
TsSetTourLineCmd::TsSetTourLineCmd(uint seq)
{
    int nPayloadLen = sizeof(tsTourLine);
    tsHead.InitHead(CST_CMD_SET_TOUR_LINE, seq, nPayloadLen);
    UNS_ZERO(tsTourLine);
}
TsDelTourLineCmd::TsDelTourLineCmd(uint seq)
{
    int nPayloadLen = sizeof(nLineID);
    tsHead.InitHead(CST_CMD_DEL_TOUR_LINE, seq, nPayloadLen);
    nLineID = 0;
}


TsAddTourTaskCmd::TsAddTourTaskCmd(uint seq)
{
    int nPayloadLen = sizeof(tsTourTask);
    tsHead.InitHead(CST_CMD_ADD_TOUR_TASK, seq, nPayloadLen);
    UNS_ZERO(tsTourTask);
}
TsAddTourTaskResponseCmd::TsAddTourTaskResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nTaskID) + sizeof(nPerformTime);
    tsHead.InitHead(CST_CMD_ADD_TOUR_TASK + 1, seq, nPayloadLen);
    nResultCode = 0;
    nTaskID = 0;
    nPerformTime = 0;
}
TsGetTourTaskCmd::TsGetTourTaskCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_TOUR_TASK, seq, nPayloadLen);
    UNS_ZERO(tsQueryCondition);
}
TsGetTourTaskResponseCmd::TsGetTourTaskResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_GET_TOUR_TASK + 1, seq, nPayloadLen);
    nResultCode = 0;
    UNS_ZERO(tsQueryResult);
}
TsSetTourTaskCmd::TsSetTourTaskCmd(uint seq)
{
    int nPayloadLen = sizeof(tsTourTask);
    tsHead.InitHead(CST_CMD_SET_TOUR_TASK, seq, nPayloadLen);
    UNS_ZERO(tsTourTask);
}
TsDelTourTaskCmd::TsDelTourTaskCmd(uint seq)
{
    int nPayloadLen = sizeof(nTaskID);
    tsHead.InitHead(CST_CMD_DEL_TOUR_TASK, seq, nPayloadLen);
    nTaskID = 0;
}

TsGetTourStatusResponseCmd::TsGetTourStatusResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tourStatus);
    tsHead.InitHead(CST_CMD_GET_TOUR_STATUS + 1, seq, nPayloadLen);
    nResultCode = 0;
    UNS_ZERO(tourStatus);
}

TsUploadDownloadTourReportCmd::TsUploadDownloadTourReportCmd(uint seq)
{
    int nPayloadLen = sizeof(tsParam);
    tsHead.InitHead(CST_CMD_UPLOAD_DOWNLOAD_REPORT, seq, nPayloadLen);
    UNS_ZERO(tsParam);
}

TsUploadDownloadTourReportResponseCmd::TsUploadDownloadTourReportResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nReportFileLen);
    tsHead.InitHead(CST_CMD_UPLOAD_DOWNLOAD_REPORT + 1, seq, nPayloadLen);
    nResultCode = 0;
    nReportFileLen = 0;
}

TsTourReportQueryCmd::TsTourReportQueryCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_QUERY_TOUR_REPORT, seq, nPayloadLen);
    memset(&tsQueryCondition, 0, nPayloadLen);
}

TsTourReportQueryResponseCmd::TsTourReportQueryResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_QUERY_TOUR_REPORT + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&tsQueryResult, 0, sizeof(tsQueryResult));
}

TsSummaryTourReportQueryCmd::TsSummaryTourReportQueryCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_SUMMARY_QUERY_TOUR_REPORT, seq, nPayloadLen);
    memset(&tsQueryCondition, 0, nPayloadLen);
}

TsSummaryTourReportQueryResponseCmd::TsSummaryTourReportQueryResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(tsQueryResult);
    tsHead.InitHead(CST_CMD_SUMMARY_QUERY_TOUR_REPORT + 1, seq, nPayloadLen);
    nResultCode = 0;
    memset(&tsQueryResult, 0, sizeof(tsQueryResult));
}

TsRoadbaseCtrlCmd::TsRoadbaseCtrlCmd(uint seq)
{
    int nPayloadLen = sizeof(tsRoadbaseCtrl);
    tsHead.InitHead(CST_CMD_ROADBASE_CTRL, seq, nPayloadLen);
    memset(&tsRoadbaseCtrl, 0, nPayloadLen);
}
void TsRoadbaseCtrlCmd::SetCmdParam(const TsRoadbaseCtrl& roadbaseCtrl)
{
    if (&roadbaseCtrl != &tsRoadbaseCtrl)
        memcpy(&tsRoadbaseCtrl, &roadbaseCtrl, sizeof(tsRoadbaseCtrl));
}

TsAddRoadbaseS2ECmd::TsAddRoadbaseS2ECmd(uint seq)
{
    int nPayloadLen = sizeof(tsRoadbaseS2E);
    tsHead.InitHead(CST_CMD_ADD_ROADBASE_S2E, seq, nPayloadLen);

    UNS_ZERO(tsRoadbaseS2E);
}
void TsAddRoadbaseS2ECmd::SetCmdParam(const TsRoadbaseS2E& roadbaseS2E)
{
    memcpy(&tsRoadbaseS2E, &roadbaseS2E, sizeof(tsRoadbaseS2E));
}

TsAddRoadbaseS2EResponseCmd::TsAddRoadbaseS2EResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nS2EID);
    tsHead.InitHead(CST_CMD_ADD_ROADBASE_S2E + 1, seq, nPayloadLen);

    nResultCode = 0;
    nS2EID = 0;
}

TsGetRoadbaseS2ECmd::TsGetRoadbaseS2ECmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_ROADBASE_S2E, seq, nPayloadLen);

    UNS_ZERO(tsQueryCondition);
}
void TsGetRoadbaseS2ECmd::SetCmdParam(const TsQueryCondition& queryCondition)
{
    memcpy(&tsQueryCondition, &queryCondition, sizeof(tsQueryCondition));
}

TsGetRoadbaseS2EResponseCmd::TsGetRoadbaseS2EResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(queryResult);
    tsHead.InitHead(CST_CMD_GET_ROADBASE_S2E + 1, seq, nPayloadLen);

    nResultCode = 0;
    UNS_ZERO(queryResult);
}

TsSetRoadbaseS2ECmd::TsSetRoadbaseS2ECmd(uint seq)
{
    int nPayloadLen = sizeof(tsRoadbaseS2E);
    tsHead.InitHead(CST_CMD_SET_ROADBASE_S2E, seq, nPayloadLen);

    UNS_ZERO(tsRoadbaseS2E);
}
void TsSetRoadbaseS2ECmd::SetCmdParam(const TsRoadbaseS2E& rdbsTransverter)
{
    memcpy(&tsRoadbaseS2E, &rdbsTransverter, sizeof(tsRoadbaseS2E));
}

TsDeleteRoadbaseS2ECmd::TsDeleteRoadbaseS2ECmd(uint seq)
{
    int nPayloadLen = sizeof(nS2EID);
    tsHead.InitHead(CST_CMD_DEL_ROADBASE_S2E, seq, nPayloadLen);
    nS2EID = 0;
}

TsActivateRoadbaseS2ECmd::TsActivateRoadbaseS2ECmd(uint seq)
{
    int nPayloadLen = sizeof(nS2EID);
    tsHead.InitHead(CST_CMD_ACTIVATE_S2E, seq, nPayloadLen);
    nS2EID = 0;
}

TsGetRoadbaseRequestCmd::TsGetRoadbaseRequestCmd(uint seq)
{
    int nPayloadLen = sizeof(tsQueryCondition);
    tsHead.InitHead(CST_CMD_GET_ROADBASE, seq, nPayloadLen);
    UNS_ZERO(tsQueryCondition);
}
void TsGetRoadbaseRequestCmd::SetCmdParam(const TsQueryCondition& queryCondition)
{
    memcpy(&tsQueryCondition, &queryCondition, sizeof(tsQueryCondition));
}

TsGetRoadbaseResponseCmd::TsGetRoadbaseResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(queryResult);
    tsHead.InitHead(CST_CMD_GET_ROADBASE + 1, seq, nPayloadLen);
    nResultCode = 0;
    UNS_ZERO(queryResult);
}

TsSetRoadbaseCmd::TsSetRoadbaseCmd(uint seq)
{
    int nPayloadLen = sizeof(m_Roadbase);
    tsHead.InitHead(CST_CMD_SET_ROADBASE, seq, nPayloadLen);
    memset(&m_Roadbase, 0, nPayloadLen);
}
void TsSetRoadbaseCmd::SetCmdParam(const TsRoadbase& roadbase)
{
    if (&m_Roadbase != &roadbase)
        memcpy(&m_Roadbase, &roadbase, sizeof(TsRoadbase));
}

TsDeleteRoadbaseCmd::TsDeleteRoadbaseCmd(uint seq)
{
    int nPayloadLen = sizeof(nS2EID) + sizeof(nRoadbaseID);
    tsHead.InitHead(CST_CMD_DEL_ROADBASE, seq, nPayloadLen);
    nS2EID = 0;
    nRoadbaseID = 0;
}
void TsDeleteRoadbaseCmd::SetCmdParam(unsigned short transverterID, unsigned short roadbaseID)
{
    nS2EID = transverterID;
    nRoadbaseID = roadbaseID;
}

TsIvasGetStatusResponseCmd::TsIvasGetStatusResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nStatus);
    tsHead.InitHead(CST_CMD_IVAS_GET_STATUS + 1, seq, nPayloadLen);
    nResultCode = 0;
    nStatus = 0;
}

TsIvasUploadSampleCmd::TsIvasUploadSampleCmd(uint seq)
{
    int nPayloadLen = sizeof(nDataChannelID);
    tsHead.InitHead(CST_CMD_IVAS_UPLOAD_SAMPLE, seq, nPayloadLen);
    nDataChannelID = 0;
}

TsIvasAddSampleCmd::TsIvasAddSampleCmd(uint seq)
{
    int nPayloadLen = sizeof(szSampleInfo);
    tsHead.InitHead(CST_CMD_IVAS_ADD_SAMPLE, seq, nPayloadLen);
    UNS_ZERO(szSampleInfo);
}
void TsIvasAddSampleCmd::SetCmdParam(uint imageSize)
{
    tsHead.nPayloadLen = sizeof(szSampleInfo) + imageSize;
}

TsIvasImageAnalyzingCmd::TsIvasImageAnalyzingCmd(uint seq)
{
    int nPayloadLen = sizeof(szImageInfo);
    tsHead.InitHead(CST_CMD_IVAS_IMAGE_ANALYZING, seq, nPayloadLen);
    UNS_ZERO(szImageInfo);
}
void TsIvasImageAnalyzingCmd::SetCmdParam(uint imageSize)
{
    tsHead.nPayloadLen = sizeof(szImageInfo) + imageSize;
}

TsIvasImageAnalyzingResponseCmd::TsIvasImageAnalyzingResponseCmd(uint seq)
{
    int nPayloadLen = sizeof(nResultCode) + sizeof(nAnalyzingResult);
    tsHead.InitHead(CST_CMD_IVAS_IMAGE_ANALYZING + 1, seq, nPayloadLen);
    nResultCode = 0;
    nAnalyzingResult = 0;
}

/************************************************************************************************************************************************************/
TsRobotReadyNotification::TsRobotReadyNotification(uint seq)
{
    int nPayloadLen = sizeof(tsRobotInfo);
    tsHead.InitHead(CST_CMD_ROBOT_READY, seq, nPayloadLen);
    memset(&tsRobotInfo, 0, nPayloadLen);
    CHECK_NOTIFICATION_SIZE(TsRobotReadyNotification, UNS_MSG_LEN);
}
void TsRobotReadyNotification::SetCmdParam(const TsRobotInfo& robotInfo)
{
    memcpy(&tsRobotInfo, &robotInfo, sizeof(TsRobotInfo));
}


TsRobotStatusNotification::TsRobotStatusNotification(uint seq)
{
    int nPayloadLen = sizeof(tsRobotStatus);
    tsHead.InitHead(CST_CMD_ROBOT_STATUS, seq, nPayloadLen);
    memset(&tsRobotStatus, 0, nPayloadLen);
    CHECK_NOTIFICATION_SIZE(TsRobotStatusNotification, UNS_MSG_LEN);
}
void TsRobotStatusNotification::SetCmdParam(const char* robotID, const TeRobotStatus status)
{
    strcpy(tsRobotStatus.robotID, robotID);
    tsRobotStatus.nStatus = status;
}

TsRobotBatteryNotification::TsRobotBatteryNotification(uint seq)
{
    int nPayloadLen = sizeof(tsBatteryInfo);
    tsHead.InitHead(CST_CMD_ROBOT_BATTERY_INFO, seq, nPayloadLen);
    memset(&tsBatteryInfo, 0, nPayloadLen);
    CHECK_NOTIFICATION_SIZE(TsRobotBatteryNotification, UNS_MSG_LEN);
}
void TsRobotBatteryNotification::SetCmdParam(const TsBatteryInfo& batteryInfo)
{
    memcpy(&tsBatteryInfo, &batteryInfo, sizeof(tsBatteryInfo));
}

TsRobotCarStatusNotification::TsRobotCarStatusNotification(uint seq)
{
    int nPayloadLen = sizeof(tsCarStatus);
    tsHead.InitHead(CST_CMD_ROBOT_CAR_STATUS, seq, nPayloadLen);
    memset(&tsCarStatus, 0, nPayloadLen);
    CHECK_NOTIFICATION_SIZE(TsRobotCarStatusNotification, UNS_MSG_LEN);
}
void TsRobotCarStatusNotification::SetCmdParam(const TsCarStatus& carStatus)
{
    memcpy(&tsCarStatus, &carStatus, sizeof(tsCarStatus));
}

TsRobotSensorNotification::TsRobotSensorNotification(uint seq)
{
    int nPayloadLen = sizeof(tsCarInfo);
    tsHead.InitHead(CST_CMD_ROBOT_SENSOR_INFO, seq, nPayloadLen);
    memset(&tsCarInfo, 0, nPayloadLen);
    CHECK_NOTIFICATION_SIZE(TsRobotSensorNotification, UNS_MSG_LEN);
}
void TsRobotSensorNotification::SetCmdParam(const TsCarStatus& carInfo)
{
    memcpy(&tsCarInfo, &carInfo, sizeof(tsCarInfo));
}

TsRobotThermalNotification::TsRobotThermalNotification(uint seq)
{
    int nPayloadLen = sizeof(tsRobotThermal);
    tsHead.InitHead(CST_CMD_ROBOT_THERMAL, seq, nPayloadLen);
    memset(&tsRobotThermal, 0, nPayloadLen);
    CHECK_NOTIFICATION_SIZE(TsRobotThermalNotification, UNS_MSG_LEN);
}
void TsRobotThermalNotification::SetCmdParam(const TsRobotThermal& robotThermal)
{
    memcpy(&tsRobotThermal, &robotThermal, sizeof(tsRobotThermal));
}

TsRobotRunningLogNotification::TsRobotRunningLogNotification(uint seq)
{
    int nPayloadLen = sizeof(tsRunningLog);
    tsHead.InitHead(CST_CMD_ROBOT_RUNNING_LOG, seq, nPayloadLen);
    memset(&tsRunningLog, 0, nPayloadLen);
    CHECK_NOTIFICATION_SIZE(TsRobotRunningLogNotification, UNS_MSG_LEN);
}
void TsRobotRunningLogNotification::SetCmdParam(const TsRobotRunningLog& runningStatus)
{
    memcpy(&tsRunningLog, &runningStatus, sizeof(tsRunningLog));
}

TsRobotArmStatusNotification::TsRobotArmStatusNotification(uint seq)
{
    int nPayloadLen = sizeof(tsArmStatus);
    tsHead.InitHead(CST_CMD_ROBOT_ARM_STATUS, seq, nPayloadLen);
    memset(&tsArmStatus, 0, nPayloadLen);
    CHECK_NOTIFICATION_SIZE(TsRobotArmStatusNotification, UNS_MSG_LEN);
}
void TsRobotArmStatusNotification::SetCmdParam(const TsRobotArmStatus& armStatus)
{
    memcpy(&tsArmStatus, &armStatus, sizeof(tsArmStatus));
}

TsRobotPtzStatusNotification::TsRobotPtzStatusNotification(uint seq)
{
    int nPayloadLen = sizeof(tsPtzStatus);
    tsHead.InitHead(CST_CMD_ROBOT_PTZ_STATUS, seq, nPayloadLen);
    UNS_ZERO(tsPtzStatus);
    CHECK_NOTIFICATION_SIZE(TsRobotPtzStatusNotification, UNS_MSG_LEN);
}
void TsRobotPtzStatusNotification::SetCmdParam(const TsRobotPtzStatus& ptzStatus)
{
    memcpy(&tsPtzStatus, &ptzStatus, sizeof(tsPtzStatus));
}

TsRoadbaseStatusNotification::TsRoadbaseStatusNotification(uint seq)
{
    int nPayloadLen = sizeof(tsRoadbase);
    tsHead.InitHead(CST_CMD_ROADBASE_STATUS, seq, nPayloadLen);
    memset(&tsRoadbase, 0, nPayloadLen);
    CHECK_NOTIFICATION_SIZE(TsRoadbaseStatusNotification, UNS_MSG_LEN);
}

void TsRoadbaseStatusNotification::SetCmdParam(const TsRoadbase& roadbase)
{
    memcpy(&tsRoadbase, &roadbase, sizeof(tsRoadbase));
}

TsLevelSensorStatusNotification::TsLevelSensorStatusNotification(uint seq)
{
    int nPayloadLen = sizeof(tsLeverSensor);
    tsHead.InitHead(CST_CMD_LEVEL_SENSOR_STATUS, seq, nPayloadLen);
    memset(&tsLeverSensor, 0, nPayloadLen);
    CHECK_NOTIFICATION_SIZE(TsLevelSensorStatusNotification, UNS_MSG_LEN);
}
void TsLevelSensorStatusNotification::SetCmdParam(const TsLevelSensorStatus& levelSensor)
{
    memcpy(&tsLeverSensor, &levelSensor, sizeof(tsLeverSensor));
}

TsRoadbaseBatteryStatusNotification::TsRoadbaseBatteryStatusNotification(uint seq)
{
    int nPayloadLen = sizeof(tsBattery);
    tsHead.InitHead(CST_CMD_ROADBASE_BATTERY_STATUS, seq, nPayloadLen);
    memset(&tsBattery, 0, nPayloadLen);
    CHECK_NOTIFICATION_SIZE(TsRoadbaseBatteryStatusNotification, UNS_MSG_LEN);
}

void TsRoadbaseBatteryStatusNotification::SetCmdParam(const TsRoadbaseBattery& battery)
{
    memcpy(&tsBattery, &battery, sizeof(tsBattery));
}

TsAlarmInfoNotification::TsAlarmInfoNotification(uint seq)
{
    int nPayloadLen = sizeof(tsAlarmInfo);
    tsHead.InitHead(CST_CMD_ALARM_INFO, seq, nPayloadLen);
    memset(&tsAlarmInfo, 0, nPayloadLen);
    CHECK_NOTIFICATION_SIZE(TsAlarmInfoNotification, UNS_MSG_LEN);
}
void TsAlarmInfoNotification::SetCmdParam(const TsAlarmInfo& alarmInfo)
{
    if (&tsAlarmInfo != &alarmInfo)
        memcpy(&tsAlarmInfo, &alarmInfo, sizeof(tsAlarmInfo));
}

TsTourStatusNotification::TsTourStatusNotification(uint seq)
{
    int nPayloadLen = sizeof(tsTourStatus);
    tsHead.InitHead(CST_CMD_TOUR_STATUS, seq, nPayloadLen);

    memset(&tsTourStatus, 0, nPayloadLen);
    CHECK_NOTIFICATION_SIZE(TsTourStatusNotification, UNS_MSG_LEN);
}
void TsTourStatusNotification::SetCmdParam(const TsTourStatus& tourStatus)
{
    memcpy(&tsTourStatus, &tourStatus, sizeof(tsTourStatus));
}
void TsTourStatusNotification::SetNotifySingleStationStatus()
{
    tsHead.nCommandID = CST_CMD_UPLOAD_TOUR_STATION;
}

TsRetrievalStatusNotification::TsRetrievalStatusNotification(uint seq)
{
    int nPayloadLen = sizeof(tsRetrievalStatus);
    tsHead.InitHead(CST_CMD_RETRIEVAL_STATUS, seq, nPayloadLen);

    UNS_ZERO(tsRetrievalStatus);
    CHECK_NOTIFICATION_SIZE(TsRetrievalStatusNotification, UNS_MSG_LEN);
}
void TsRetrievalStatusNotification::SetCmdParam(const TsRetrievalStatus& retrievalStatus)
{
    memcpy(&tsRetrievalStatus, &retrievalStatus, sizeof(tsRetrievalStatus));
}

TsRobotRecordStatusNotification::TsRobotRecordStatusNotification(uint seq)
{
    int nPayloadLen = sizeof(tsStatus);
    tsHead.InitHead(CST_CMD_RECORD_STATUS, seq, nPayloadLen);
    UNS_ZERO(tsStatus);
    CHECK_NOTIFICATION_SIZE(TsRobotRecordStatusNotification, UNS_MSG_LEN);
}
void TsRobotRecordStatusNotification::SetCmdParam(const TsRobotMediaStatus& status)
{
    memcpy(&tsStatus, &status, sizeof(tsStatus));
}

TsRobotMediaStatusNotification::TsRobotMediaStatusNotification(uint seq)
{
    int nPayloadLen = sizeof(tsStatus);
    tsHead.InitHead(CST_CMD_LIVE_MEDIA_STATUS, seq, nPayloadLen);
    UNS_ZERO(tsStatus);
    CHECK_NOTIFICATION_SIZE(TsRobotMediaStatusNotification, UNS_MSG_LEN);
}
void TsRobotMediaStatusNotification::SetCmdParam(const TsRobotMediaStatus& status)
{
    memcpy(&tsStatus, &status, sizeof(tsStatus));
}


