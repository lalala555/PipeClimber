#include "UsrSystemSdk.h"
#include "TcClientSdk.h"
#include "USRError.h"
#include "TcUnsSocket.h"
#include "UnsOutputDebug.h"
#include "BaseLogger.h"
#include "UsrDomain.h"
#include "UnsVersion.h"
#include "UnsVersionTool.h"
#include "UnsSerializationTool.h"
#include "TcUnsTime.h"
#define GetSystemSdk_NO_RETURN \
    if (0 == usrHandle) \
        return ; \
    TcClientSdk* pSystemSDK = (TcClientSdk*)usrHandle;

#define GetSystemSdk_RETURN \
    if (0 == usrHandle) \
        return USR_ERR_SYS_NULL_POINTER; \
    TcClientSdk* pSystemSDK = (TcClientSdk*)usrHandle;

#define CheckNullPointer_NO_RETURN(p) \
    if (NULL == p) \
        return ;

#define CheckNullPointer_RETURN(p) \
    if (NULL == p) \
        return USR_ERR_SYS_NULL_POINTER;

// void PrintMemory(const char* func, const unsigned char* pMemory, unsigned int size)
// {
// 	char szInfo[512] = {0};
// 	int nPos = 0;
// 	int nLen = sprintf(szInfo + nPos, "%s addr:%p\n", func, pMemory);
// 	nPos += nLen;
//
// 	for (unsigned int i = 0; i < size; ++i)
// 	{
// 		if (i > 0 && i % 8 == 0)
// 		{
// 			nLen = sprintf(szInfo + nPos, "\n");
// 			nPos += nLen;
// 		}
// 		unsigned char ch = *(pMemory +i);
// 		nLen = sprintf(szInfo + nPos, "%02x ", ch);
// 		nPos += nLen;
// 	}
//
// 	::MessageBox(NULL, szInfo, "dll", 0);
// }


ulong USR_InitSystemSdk()
{
    RecodeVersion("./log/version.log", ENM_DVS_SDK, CLIENT_SDK_VERSION, __DATE__);
    BaseLogger::SetEnableConsole(true);
    LogInfo("%s\n", __FUNCTION__);
    TcUnsSocket::InitWinsock();
    TcClientSdk* pSystemSDK = new TcClientSdk();
    return (ulong)pSystemSDK;
}

void USR_UninitSystemSDK(ulong* usrHandle)
{
    if (0 == usrHandle || 0 == *usrHandle)
        return ;
    LogInfo("%s\n", __FUNCTION__);
    TcClientSdk* pSystemSDK = (TcClientSdk*)(*usrHandle);
    delete pSystemSDK;
    usrHandle = 0;
    TcUnsSocket::UninitWinsock();
}

void USR_GetSdkVersion(char* version, int size)
{
    if (NULL == version)
        return;
    GetVersion(ENM_DVS_SDK, CLIENT_SDK_VERSION, version, __DATE__);
}


const char* USR_GetError(int error)
{
    return UnsStringError(error);
}

void USR_SetUnsAddr(ulong usrHandle, const char* unsIP, const int unsPort)
{
    GetSystemSdk_NO_RETURN;
    LogInfo("%s ip:%s port:%d\n", __FUNCTION__, unsIP, unsPort);
    pSystemSDK->SetUnsAddr(unsIP, unsPort);
}

void USR_SetLoginUser(ulong usrHandle, const char* name, const char* pwd)
{
    GetSystemSdk_NO_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    pSystemSDK->SetLoginUser(name, pwd);
}

void USR_SetTimeout(ulong usrHandle, int timeout)
{
    GetSystemSdk_NO_RETURN;
    pSystemSDK->SetTimeout(timeout);
}

void USR_SetConnectInterval(ulong usrHandle, int interval)
{
    GetSystemSdk_NO_RETURN;
    LogInfo("%s interval:%d\n", __FUNCTION__, interval);
    pSystemSDK->SetConnectInterval(interval);
}

void USR_SetCallbackConnectStatus(ulong usrHandle, funcCallbackConnectStatus cbFunc, ulong dwUser)
{
    GetSystemSdk_NO_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    pSystemSDK->SetCallbackConnectStatus(cbFunc, dwUser);
}
void USR_SetCallbackHandleMessage(ulong usrHandle, funcCallbackHandleMessage cbFunc, ulong dwUser)
{
    GetSystemSdk_NO_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    pSystemSDK->SetCallbackHandleMessage(cbFunc, dwUser);
}

int USR_Open(ulong usrHandle)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->Open();
}
void USR_Close(ulong usrHandle)
{
    GetSystemSdk_NO_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    pSystemSDK->Close();
}

int USR_AddRoleInfo(ulong usrHandle, const TsRoleInfo* roleInfo, uint* roleID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->AddRoleInfo(*roleInfo, *roleID);
}
int USR_GetRoleInfo(ulong usrHandle, uint roleID, TsRoleInfo* roleInfo)
{
    GetSystemSdk_RETURN;
    LogInfo("%s id:%d\n", __FUNCTION__, roleID);
    return pSystemSDK->GetRoleInfo(roleID, *roleInfo);
}
int USR_GetRoleInfoList(ulong usrHandle, ushort queryPos, TsRoleInfoQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetRoleInfo(queryPos, *queryResult);
}
int USR_SetRoleInfo(ulong usrHandle, const TsRoleInfo* roleInfo)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, roleInfo->szRoleName);
    return pSystemSDK->SetRoleInfo(*roleInfo);
}
int USR_DeleteRoleInfo(ulong usrHandle, uint roleID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %d\n", __FUNCTION__, roleID);
    return pSystemSDK->DeleteRoleInfo(roleID);
}

int USR_SetRolePrivilege(ulong usrHandle, const TsRolePrivilege* rolePrivilege)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->SetRolePrivilege(*rolePrivilege);
}
int USR_GetRolePrivilege(ulong usrHandle, uint roleID, TsRolePrivilege* rolePrivilege)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetRolePrivilege(roleID, *rolePrivilege);
}

int USR_IsUserExisted(ulong usrHandle, const char* name, uchar* existedFlag)
{
    GetSystemSdk_RETURN;
    return pSystemSDK->IsUserExisted(name, *existedFlag);
}
int USR_AddUserInfo(ulong usrHandle, const TsUserInfo* userInfo)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, userInfo->szUserName);
    return pSystemSDK->AddUserInfo(*userInfo);
}
int USR_GetUserInfo(ulong usrHandle, const char* name, TsUserInfo* userInfo)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, userInfo->szUserName);
    return pSystemSDK->GetUserInfo(name, *userInfo);
}
int USR_GetUserInfoList(ulong usrHandle, ushort queryPos, TsUserInfoQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->GetUserInfo(queryPos, *queryResult);
}
int USR_SetUserInfo(ulong usrHandle, const TsUserInfo* userInfo)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, userInfo->szUserID);
    return pSystemSDK->SetUserInfo(*userInfo);
}
int USR_DeleteUserInfo(ulong usrHandle, const char* name)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, name);
    return pSystemSDK->DeleteUserInfo(name);
}

int USR_GetVersion(ulong usrHandle, char* unsVersion, int size)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetVersion(unsVersion, size);
}

int USR_GetRobotInfoList(ulong usrHandle, unsigned short queryPos, TsRobotInfoQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s pos:%d\n", __FUNCTION__, queryPos);
    return pSystemSDK->GetRobotInfo(queryPos, *queryResult);
}

int USR_GetRobotInfo(ulong usrHandle, const char* robotID, TsRobotInfo* pRobotInfo)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->GetRobotInfo(robotID, *pRobotInfo);
}

int USR_GetRobotStatus(ulong usrHandle, unsigned short queryPos, TsRobotStatusQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->GetRobotStatus(queryPos, *queryResult);
}
int USR_GetRobotStatusByID(ulong usrHandle, const char* robotID, TsRobotStatus* pRobotStatus)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s %d\n", __FUNCTION__, pRobotStatus->robotID, pRobotStatus->nStatus);
    return pSystemSDK->GetRobotStatus(robotID, *pRobotStatus);
}
int USR_GetRobotMediaStatus(ulong usrHandle, const char* robotID, TsRobotMediaStatus* mediaStatus)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s %p\n", __FUNCTION__, robotID, mediaStatus);
    return pSystemSDK->GetRobotMediaStatus(robotID, *mediaStatus);
}

int USR_GetMediaChannelSummaryInfo(ulong usrHandle, const char* robotID, TsMediaSummaryInfo* pSummaryInfo)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s %s %d\n", __FUNCTION__, robotID, pSummaryInfo->arrIPCSummaryInfo->sName, pSummaryInfo->arrIPCSummaryInfo->uChannelID);
    return pSystemSDK->GetMediaChannelSummaryInfo(robotID, *pSummaryInfo);
}

int USR_GetLiveMediaUrl(ulong usrHandle, const char* robotID, int channelID, int protocol, char* url, int size)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s %d %d\n", __FUNCTION__, robotID, channelID, protocol);
    return pSystemSDK->GetLiveMediaUrl(robotID, channelID, protocol, url, size);
}

int USR_GetRobotVersion(ulong usrHandle, const char* robotID, char* version, int size)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->GetRobotVersion(robotID, version, size);
}

int USR_SetRobotName(ulong usrHandle, const char* robotID, const char* name)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s %s\n", __FUNCTION__, robotID, name);
    return pSystemSDK->SetRobotName(robotID, name);
}

int USR_DelRobot(ulong usrHandle, const char* robotID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->DelRobot(robotID);
}

int USR_GetUnsDateTime(ulong usrHandle, unsigned int* seconds)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->GetUnsDateTime(*seconds);
}

int USR_SetRecordPolicy(ulong usrHandle, const TsRecordPolicy* recordPolicy)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->SetRecordPolicy(*recordPolicy);
}
int USR_GetRecordPolicy(ulong usrHandle, const char* robotID, TsRecordPolicy* recordPolicy)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->GetRecordPolicy(robotID, *recordPolicy);
}
int USR_GetRecordStatus(ulong usrHandle, const char* robotID, TsRobotMediaStatus* recordStatus)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->GetRecordStatus(robotID, *recordStatus);
}
int USR_GetAllRecordPolicy(ulong usrHandle, TsRecordPolicy* arrRecordPolicy, const int size)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->GetRecordPolicy(arrRecordPolicy, size);
}

int USR_GetRecordExpireTime(ulong usrHandle, uint* expireTime)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->GetRecordExpireTime(*expireTime);
}
int USR_SetRecordExpireTime(ulong usrHandle, uint expireTime)
{
    GetSystemSdk_RETURN;
    LogInfo("%s expireTime:%d\n", __FUNCTION__, expireTime);
    return pSystemSDK->SetRecordExpireTime(expireTime);
}

int USR_GetRecordRobotInfo(ulong usrHandle, unsigned short queryPos, TsRobotInfoQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s queryPos:%d \n", __FUNCTION__, queryPos);
    return pSystemSDK->GetRecordRobotInfo(queryPos, *queryResult);
}

int USR_GetRecordChannelSummaryInfo(ulong usrHandle, const char* robotID, TsMediaSummaryInfo* pSummaryInfo)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->GetRecordChannelSummaryInfo(robotID, *pSummaryInfo);
}

int USR_GetRecordCalendar(ulong usrHandle, const char* robotID, unsigned int yearMonth, unsigned int* recordCanlendar)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->GetRecordCalendar(robotID, yearMonth, *recordCanlendar);
}

int USR_QueryStorage(ulong usrHandle, const TsStorageQueryCondition* queryCondition, TsStorageQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s begin:%lld,end:%lld\n", __FUNCTION__, queryCondition->nBeginTime, queryCondition->nEndTime );
    return pSystemSDK->QueryStorage(*queryCondition, *queryResult);
}

int USR_Snapshot(ulong usrHandle, const char* robotID, ushort channelID, ushort streamID, const TsSnapshotTask* snapshotTask)
{
    GetSystemSdk_RETURN;
    LogInfo("robotId:%s,channelId:%d,streaId:%d\n", robotID, channelID, streamID);
    return pSystemSDK->Snapshot(robotID, channelID, streamID, *snapshotTask);
}

int USR_QueryAlarmLog(ulong usrHandle, const TsAlarmLogQueryCondition* queryCondition, TsAlarmLogQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->QueryAlarmLog(*queryCondition, *queryResult);
}

int USR_QueryAlarmSummary(ulong usrHandle, const TsAlarmLogQueryCondition* queryCondition, TsAlarmSummaryQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->QueryAlarmSummary(*queryCondition, *queryResult);
}

int USR_CtrlRobotMotion(ulong usrHandle, const char* robotID, short speed)
{
    GetSystemSdk_RETURN;
    LogInfo("%s speed:%d robotID:%s\n", __FUNCTION__, speed, robotID);
    return pSystemSDK->CtrlRobotMotion(robotID, speed);
}
int USR_SetRobotPressure(ulong usrHandle, const char* robotID, ushort pressure)
{
    GetSystemSdk_RETURN;
    LogInfo("%s robotID:%s pressure:%d\n", __FUNCTION__, robotID, pressure);
    return pSystemSDK->SetRobotPressure(robotID, pressure);
}
int USR_GetRobotLamp(ulong usrHandle, const char* robotID, TsRobotLampStatus* lampStatus)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->GetRobotLamp(robotID, *lampStatus);
}
int USR_SetRobotLamp(ulong usrHandle, const char* robotID, ushort lampID, unsigned char lamp)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s lampID:%d\n", __FUNCTION__, robotID, lampID);
    return pSystemSDK->SetRobotLamp(robotID, lampID, lamp);
}
int USR_GetRobotAvoidObstacle(ulong usrHandle, const char* robotID, ushort* avoidObstacle)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->GetRobotAvoidObstacle(robotID, *avoidObstacle);
}
int USR_SetRobotAvoidObstacle(ulong usrHandle, const char* robotID, ushort avoidObstacle)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->SetRobotAvoidObstacle(robotID, avoidObstacle);
}
int USR_SetRobotTour(ulong usrHandle, const TsRobotTour* robotTour)
{
    GetSystemSdk_RETURN;
    LogInfo("%s tourStationNum:\n", __FUNCTION__, robotTour->nConcernNum);
    return pSystemSDK->SetRobotTour(*robotTour);
}
int USR_GetRobotTour(ulong usrHandle, const char* robotID, TsRobotTour* robotTour)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->GetRobotTour(robotID, *robotTour);
}
int USR_RobotParking(ulong usrHandle, const char* robotID, unsigned char parking)
{
    GetSystemSdk_RETURN;
    LogInfo("%s parking:%c \n", __FUNCTION__, parking);
    return pSystemSDK->RobotParking(robotID, parking);
}

int USR_RobotTourCtr(ulong usrHandle, const char* robotID, unsigned char action)
{
    GetSystemSdk_RETURN;
    LogInfo("%s action:%c \n", __FUNCTION__, action);
    return pSystemSDK->RobotTourCtr(robotID, action);
}
int USR_RobotScram(ulong usrHandle, const char* robotID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->RobotScram(robotID);
}
int USR_RobotClear(ulong usrHandle, const char* robotID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->RobotClear(robotID);
}
int USR_RobotCharge(ulong usrHandle, const TsRobotChargeCtrl* chargeCtrl)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->RobotCharge(*chargeCtrl);
}
int USR_RobotReviseLocation(ulong usrHandle, const char* robotID, int location)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->RobotReviseLocation(robotID, location);
}
int USR_RobotAutoTour(ulong usrHandle, const TsRobotAutoTour* autoTour)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->RobotAutoTour(*autoTour);
}

int USR_RobotPtzCtrl(ulong usrHandle, const TsRobotPtzCtrl* ptzCtrl)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->RobotPtzCtrl(*ptzCtrl);
}

int USR_RobotShutdown(ulong usrHandle, const char* robotID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->RobotShutdown(robotID);
}

int USR_RobotRestart(ulong usrHandle, const char* robotID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->RobotRestart(robotID);
}

int USR_RobotArmCtrl(ulong usrHandle, const TsRobotArmCtrl* armCtrl)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->RobotArmCtrl(*armCtrl);
}

int USR_RobotBackhome(ulong usrHandle, const char* robotID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->RobotBackhome(robotID);
}

int USR_RobotGotoLocation(ulong usrHandle, const char* robotID, int location)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->RobotGotoLocation(robotID, location);
}

int USR_RobotManualTour(ulong usrHandle, const char* robotID, ushort action)
{
    GetSystemSdk_RETURN;
    LogInfo("%s action:%u\n", __FUNCTION__, action);
    return pSystemSDK->RobotManualTour(robotID, action);
}

int USR_GetAlarmPolicy(ulong usrHandle, const char* robotID, TsAlarmPolicy* alarmPolicy)
{
    GetSystemSdk_RETURN;
    LogInfo("%s %s\n", __FUNCTION__, robotID);
    return pSystemSDK->GetAlarmPolicy(robotID, *alarmPolicy);
}

int USR_SetAlarmPolicy(ulong usrHandle, const TsAlarmPolicy* alarmPolicy)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->SetAlarmPolicy(*alarmPolicy);
}


int USR_GetMonitoredDvsAlarmPolicy(ulong usrHandle, TsAlarmPolicy* alarmPolicy)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->GetMonitoredDvsAlarmPolicy(*alarmPolicy);
}

int USR_SetMonitoredDvsAlarmPolicy(ulong usrHandle, const TsAlarmPolicy* alarmPolicy)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->SetMonitoredDvsAlarmPolicy(*alarmPolicy);
}

int USR_AddPipeGallery(ulong usrHandle, const TsPipeGallery* pipeGallery, unsigned short* galleryID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->AddPipeGallery(*pipeGallery, *galleryID);
}

int USR_GetPipeGallery(ulong usrHandle, unsigned short galleryID, TsPipeGallery* pipeGallery)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetPipeGallery(galleryID, *pipeGallery);
}

int USR_GetPipeGalleryList(ulong usrHandle, unsigned short queryPos, TsPipeGalleryQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s queryPos: %d\n", __FUNCTION__, queryPos);
    return pSystemSDK->GetPipeGallery(queryPos, *queryResult);
}

int USR_SetPipeGallery(ulong usrHandle, const TsPipeGallery* pipeGallery)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->SetPipeGallery(*pipeGallery);
}

int USR_DelPipeGallery(ulong usrHandle, unsigned short galleryID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->DelPipeGallery(galleryID);
}

int USR_AddTourStation(ulong usrHandle, const TsTourStation* tourStation, unsigned short* stationID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->AddTourStation(*tourStation, *stationID);
}
int USR_GetTourStation(ulong usrHandle, unsigned short stationID, TsTourStation* tourStation)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetTourStation(stationID, *tourStation);
}
int USR_GetSelectedTourStation(ulong usrHandle, unsigned short* arrID, unsigned short num, TsTourStationQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s num:%u\n", __FUNCTION__, num);
    return pSystemSDK->GetTourStation(arrID, num, *queryResult);
}
int USR_GetTourStationList(ulong usrHandle, unsigned short queryPos, TsTourStationQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetTourStation(queryPos, *queryResult);
}
int USR_GetTourStationListByPipeGallery(ulong usrHandle, unsigned short galleryID, unsigned short queryPos, TsTourStationQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetTourStation(galleryID, queryPos, *queryResult);
}
int USR_SetTourStation(ulong usrHandle, const TsTourStation* tourStation)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->SetTourStation(*tourStation);
}
int USR_DelTourStation(ulong usrHandle, unsigned short stationID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s stationID: %d\n", __FUNCTION__, stationID);
    return pSystemSDK->DelTourStation(stationID);
}

int USR_AddTourLine(ulong usrHandle, const TsTourLine* tourLine, unsigned short* lineID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->AddTourLine(*tourLine, *lineID);
}
int USR_GetTourLine(ulong usrHandle, unsigned short lineID, TsTourLine* tourLine)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetTourLine(lineID, *tourLine);
}
int USR_GetTourLineList(ulong usrHandle, unsigned short queryPos, TsTourLineQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetTourLine(queryPos, *queryResult);
}
int USR_SetTourLine(ulong usrHandle, const TsTourLine* tourLine)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->SetTourLine(*tourLine);
}

int USR_DelTourLine(ulong usrHandle, unsigned short lineID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s lineId:%d\n", __FUNCTION__, lineID);
    return pSystemSDK->DelTourLine(lineID);
}

int USR_AddTourTask(ulong usrHandle, const TsTourTask* tourTask, unsigned short* taskID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s Id:%d\n", __FUNCTION__, *taskID);
    return pSystemSDK->AddTourTask(*tourTask, *taskID);
}
int USR_GetTourTask(ulong usrHandle, unsigned short taskID, TsTourTask* tourTask)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetTourTask(taskID, *tourTask);
}
int USR_GetTourTaskList(ulong usrHandle, unsigned short queryPos, TsTourTaskQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetTourTask(queryPos, *queryResult);
}
int USR_SetTourTask(ulong usrHandle, const TsTourTask* tourTask)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    int nRet = pSystemSDK->SetTourTask(*tourTask);
    return nRet;
}
int USR_DelTourTask(ulong usrHandle, unsigned short taskID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s taskID:%d\n", __FUNCTION__, taskID);
    return pSystemSDK->DelTourTask(taskID);
}

int USR_QueryTourStatus(ulong usrHandle, const TsTourReportQueryCondition* queryCondition, TsTourReportQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->QueryTourStatus(*queryCondition, *queryResult);
}

int USR_QuerySummaryTourStatus(ulong usrHandle, const TsTourReportQueryCondition* queryCondition, TsSummaryTourReportQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->QueryTourStatus(*queryCondition, *queryResult);
}

int USR_SubscribeRealTimeTourStation(ulong usrHandle)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->SubscribeRealTimeTourStation();
}

int USR_DownloadTourReport(ulong usrHandle, const char* reportFile, const char* savePath, char getImage, funcCallbackFileTransfer cbFun, ulong dwUser)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->DownloadTourReport(reportFile, savePath, getImage, cbFun, dwUser);
}

int USR_RoadbaseCtrl(ulong usrHandle, ushort groupID, unsigned char roadbaseID, ushort roadbaseType, ushort action, int param)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->RoadbaseCtrl(groupID, roadbaseID, roadbaseType, action, param);
}

int USR_AddRoadbaseS2E(ulong usrHandle, const TsRoadbaseS2E* roadbaseS2E, ushort* s2eID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->AddRoadbaseS2E(*roadbaseS2E, *s2eID);
}

int USR_GetRoadbaseS2EList(ulong usrHandle, ushort queryPos, TsRoadbaseS2EQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetRoadbaseS2EList(queryPos, *queryResult);
}

int USR_GetRoadbaseS2EByGallery(ulong usrHandle, ushort galleryID, ushort queryPos, TsRoadbaseS2EQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->GetRoadbaseS2EByGallery(galleryID, queryPos, *queryResult);
}

int USR_SetRoadbaseS2E(ulong usrHandle, const TsRoadbaseS2E* roadbaseS2E)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->SetRoadbaseS2E(*roadbaseS2E);
}


int USR_DeleteRoadbaseS2E(ulong usrHandle, ushort s2eID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->DeleteRoadbaseS2E(s2eID);
}


int USR_SetRoadbase(ulong usrHandle, const TsRoadbase* roadbase)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->SetRoadbase(*roadbase);
}

int USR_GetRoadbaseList(ulong usrHandle, ushort queryPos, TsRoadbaseQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->GetRoadbaseList(queryPos, *queryResult);
}

int USR_GetRoadbaseByGallery(ulong usrHandle, ushort galleryID, ushort queryPos, TsRoadbaseQueryResult* queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->GetRoadbaseByGallery(galleryID, queryPos, *queryResult);
}

int USR_DeleteRoadbase(ulong usrHandle, ushort s2eID, ushort roadbaseID)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->DeleteRoadbase(s2eID, roadbaseID);
}

int USR_IvasGetStatus(ulong usrHandle, int* status)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->IvasGetStatus(*status);
}

int USR_IvasAddSample(ulong usrHandle, const char* imageFile, int level)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->IvasAddSample(imageFile, level);
}
int USR_IvasClearSamples(ulong usrHandle)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);

    return pSystemSDK->IvasClearSamples();
}
int USR_IvasRelearn(ulong usrHandle)
{
    GetSystemSdk_RETURN;
    LogInfo("%s \n", __FUNCTION__);
    return pSystemSDK->IvasRelearn();
}

int USR_IvasAnalyze(ulong usrHandle, const char* imageFile, int* level)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->IvasAnalyze(imageFile, *level);
}

int  USR_Get_RobotOnlineTimeCount(ulong usrHandle, const TsRobotOnlineQueryCondition* queryCondition, TsRobotOnlineCountQueryResult& queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetRobotOnlineTimeCount(*queryCondition, queryResult);
}

int USR_SetLanguage(ulong usrHandle, const int languegeType)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->SetLanguege(languegeType);;
}
int USR_Get_OperationRecord(ulong usrHandle, const TsOperationRecordQueryCondition* queryCondition, TsOperationRecordQueryResult& queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetOperationRecord(*queryCondition, queryResult);
}

int USR_Get_SensorRecord(ulong usrHandle, const TsCarStatusQueryCondition* queryCondition, TsCarStatusRecordQueryResult& queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetSensorRecord(*queryCondition, queryResult);
}

int USR_Get_SensorRecordSummary(ulong usrHandle, const TsCarStatusQueryCondition* queryCondition, TsCarStatusRecordQueryResult& queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetSensorRecordSummary(*queryCondition, queryResult);
}

int USR_Get_MonitoredDvsRecord(ulong usrHandle, const TsMonitoredDvsRecrdQueryCondition* queryCondition, TsMonitoredDvsRecordQueryResult& queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetMonitoredDvsRecord(*queryCondition, queryResult);
}

int USR_Get_MonitoredDvsRecordSummary(ulong usrHandle, const TsMonitoredDvsRecrdQueryCondition* queryCondition, TsMonitoredDvsRecordQueryResult& queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetMonitoredDvsRecordSummary(*queryCondition, queryResult);
}

int USR_Get_LocationRecord(ulong usrHandle, const TsCarStatusQueryCondition* queryCondition, TsCarStatusRecordQueryResult& queryResult)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->GetLocationRecord(*queryCondition, queryResult);
}

int USR_PtzThreeDimensionalPos(ulong usrHandle, const TsPtz3DParam* ptz3DParam)
{
    GetSystemSdk_RETURN;
    LogInfo("%s\n", __FUNCTION__);
    return pSystemSDK->PtzThreeDimensionalPos(*ptz3DParam);
}

int USR_LogDebug(ulong usrHandle, char* debug )
{
    LogFileInfo("debug.log", "%s\n", debug);
    return USR_SUCCESS;
}
