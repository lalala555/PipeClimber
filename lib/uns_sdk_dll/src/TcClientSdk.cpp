#include "TcClientSdk.h"
#include "TcClientSdkImplV2.h"
#include "UnsVersionTool.h"
#include "UnsVersion.h"
TcClientSdk::TcClientSdk(void)
{
    m_pSystemSdkImpl = new TcClientSdkImplV2();
}

TcClientSdk::~TcClientSdk(void)
{
    if (NULL != m_pSystemSdkImpl)
    {
        delete m_pSystemSdkImpl;
        m_pSystemSdkImpl = NULL;
    }
}

void TcClientSdk::SetUnsAddr(const char* unsIP, const int unsPort)
{
    m_pSystemSdkImpl->SetUnsAddr(unsIP, unsPort);
}
void TcClientSdk::SetLoginUser(const char* name, const char* pwd)
{
    m_pSystemSdkImpl->SetLoginUser(name, pwd);
}
void TcClientSdk::SetTimeout(int p_nTimeout)
{
    m_pSystemSdkImpl->SetTimeout(p_nTimeout);
}

void TcClientSdk::SetConnectInterval(int interval)
{
    m_pSystemSdkImpl->SetConnectInterval(interval);
}

void TcClientSdk::SetCallbackConnectStatus(funcCallbackConnectStatus cbFunc, unsigned long dwUser)
{
    m_pSystemSdkImpl->SetCallbackConnectStatus(cbFunc, dwUser);
}
void TcClientSdk::SetCallbackHandleMessage(funcCallbackHandleMessage cbFunc, unsigned long dwUser)
{
    m_pSystemSdkImpl->SetCallbackHandleMessage(cbFunc, dwUser);
}

int TcClientSdk::Open()
{
    return m_pSystemSdkImpl->Open();
}
void TcClientSdk::Close()
{
    m_pSystemSdkImpl->Close();
}

int TcClientSdk::AddRoleInfo(const TsRoleInfo& roleInfo, uint& roleID)
{
    return m_pSystemSdkImpl->AddRoleInfo(roleInfo, roleID);
}
int TcClientSdk::GetRoleInfo(uint roleID, TsRoleInfo& roleInfo)
{
    return m_pSystemSdkImpl->GetRoleInfo(roleID, roleInfo);
}
int TcClientSdk::GetRoleInfo(ushort queryPos, TsRoleInfoQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetRoleInfo(queryPos, queryResult);
}
int TcClientSdk::SetRoleInfo(const TsRoleInfo& roleInfo)
{
    return m_pSystemSdkImpl->SetRoleInfo(roleInfo);
}
int TcClientSdk::DeleteRoleInfo(uint roleID)
{
    return m_pSystemSdkImpl->DeleteRoleInfo(roleID);
}

int TcClientSdk::SetRolePrivilege(const TsRolePrivilege& rolePrivilege)
{
    return m_pSystemSdkImpl->SetRolePrivilege(rolePrivilege);
}
int TcClientSdk::GetRolePrivilege(uint roleID, TsRolePrivilege& rolePrivilege)
{
    return m_pSystemSdkImpl->GetRolePrivilege(roleID, rolePrivilege);
}

int TcClientSdk::IsUserExisted(const char* userID, uchar& existedFlag)
{
    return m_pSystemSdkImpl->IsUserExisted(userID, existedFlag);
}
int TcClientSdk::AddUserInfo(const TsUserInfo& userInfo)
{
    return m_pSystemSdkImpl->AddUserInfo(userInfo);
}
int TcClientSdk::GetUserInfo(const char* userID, TsUserInfo& userInfo)
{
    return m_pSystemSdkImpl->GetUserInfo(userID, userInfo);
}
int TcClientSdk::GetUserInfo(ushort queryPos, TsUserInfoQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetUserInfo(queryPos, queryResult);
}
int TcClientSdk::SetUserInfo(const TsUserInfo& userInfo)
{
    return m_pSystemSdkImpl->SetUserInfo(userInfo);
}
int TcClientSdk::DeleteUserInfo(const char* userID)
{
    return m_pSystemSdkImpl->DeleteUserInfo(userID);
}

int TcClientSdk::GetVersion(char* unsVersion, int size)
{
    return m_pSystemSdkImpl->GetVersion(unsVersion, size);
}

int TcClientSdk::GetRobotInfo(unsigned short queryPos, TsRobotInfoQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetRobotInfo(queryPos, queryResult);
}
int TcClientSdk::GetRobotInfo(const char* robotID, TsRobotInfo& robotInfo)
{
    return m_pSystemSdkImpl->GetRobotInfo(robotID, robotInfo);
}

int TcClientSdk::GetRobotStatus(unsigned short queryPos, TsRobotStatusQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetRobotStatus(queryPos, queryResult);
}
int TcClientSdk::GetRobotStatus(const char* robotID, TsRobotStatus& robotStatus)
{
    return m_pSystemSdkImpl->GetRobotStatus(robotID, robotStatus);
}

int TcClientSdk::GetRobotMediaStatus(const char* robotID, TsRobotMediaStatus& mediaStatus)
{
    return m_pSystemSdkImpl->GetRobotMediaStatus(robotID, mediaStatus);
}

int TcClientSdk::GetMediaChannelSummaryInfo(const char* robotID, TsMediaSummaryInfo& summaryInfo)
{
    return m_pSystemSdkImpl->GetMediaChannelSummaryInfo(robotID, summaryInfo);
}

int TcClientSdk::GetLiveMediaUrl(const char* robotID, int channelID, int protocol, char* url, int size)
{
    return m_pSystemSdkImpl->GetLiveMediaUrl(robotID, channelID, protocol, url, size);
}

int TcClientSdk::GetRobotVersion(const char* robotID, char* version, int size)
{
    return m_pSystemSdkImpl->GetRobotVersion(robotID, version, size);
}

int TcClientSdk::SetRobotName(const char* robotID, const char* name)
{
    return m_pSystemSdkImpl->SetRobotName(robotID, name);
}

int TcClientSdk::DelRobot(const char* robotID)
{
    return m_pSystemSdkImpl->DelRobot(robotID);
}

int TcClientSdk::GetUnsDateTime(unsigned int& seconds)
{
    return m_pSystemSdkImpl->GetUnsDateTime(seconds);
}

int TcClientSdk::SetRecordPolicy(const TsRecordPolicy& recordPolicy)
{
    return m_pSystemSdkImpl->SetRecordPolicy(recordPolicy);
}

int TcClientSdk::GetRecordPolicy(const char* robotID, TsRecordPolicy& recordPolicy)
{
    return m_pSystemSdkImpl->GetRecordPolicy(robotID, recordPolicy);
}

int TcClientSdk::GetRecordPolicy(TsRecordPolicy* arrRecordPolicy, const int size)
{
    return m_pSystemSdkImpl->GetRecordPolicy(arrRecordPolicy, size);
}

int TcClientSdk::GetRecordStatus(const char* robotID, TsRobotMediaStatus& recordStatus)
{
    return m_pSystemSdkImpl->GetRecordStatus(robotID, recordStatus);
}

int TcClientSdk::GetRecordExpireTime(unsigned int& expireTime)
{
    return m_pSystemSdkImpl->GetRecordExpireTime(expireTime);
}
int TcClientSdk::SetRecordExpireTime(unsigned int expireTime)
{
    return m_pSystemSdkImpl->SetRecordExpireTime(expireTime);
}

int TcClientSdk::GetRecordRobotInfo(unsigned short queryPos, TsRobotInfoQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetRecordRobotInfo(queryPos, queryResult);
}

int TcClientSdk::GetRecordChannelSummaryInfo(const char* robotID, TsMediaSummaryInfo& summaryInfo)
{
    return m_pSystemSdkImpl->GetRecordChannelSummaryInfo(robotID, summaryInfo);
}

int TcClientSdk::GetRecordCalendar(const char* robotID, unsigned int yearMonth, unsigned int& recordCanlendar)
{
    return m_pSystemSdkImpl->GetRecordCalendar(robotID, yearMonth, recordCanlendar);
}

int TcClientSdk::QueryStorage(const TsStorageQueryCondition& queryCondition, TsStorageQueryResult& queryResult)
{
    return m_pSystemSdkImpl->QueryStorage(queryCondition, queryResult);
}

int TcClientSdk::Snapshot(const char* robotID, unsigned short channelID, unsigned short streamID, const TsSnapshotTask& snapshotTask)
{
    return m_pSystemSdkImpl->Snapshot(robotID, channelID, streamID, snapshotTask);
}

int TcClientSdk::QueryAlarmLog(const TsAlarmLogQueryCondition& queryCondition, TsAlarmLogQueryResult& queryResult)
{
    return m_pSystemSdkImpl->QueryAlarmLog(queryCondition, queryResult);
}

int TcClientSdk::QueryAlarmSummary(const TsAlarmLogQueryCondition& queryCondition, TsAlarmSummaryQueryResult& queryResult)
{
    return m_pSystemSdkImpl->QueryAlarmSummary(queryCondition, queryResult);
}

int TcClientSdk::CtrlRobotMotion(const char* robotID, short speed)
{
    return m_pSystemSdkImpl->CtrlRobotMotion(robotID, speed);
}

int TcClientSdk::SetRobotPressure(const char* robotID, unsigned short pressure)
{
    return m_pSystemSdkImpl->SetRobotPressure(robotID, pressure);
}

int TcClientSdk::GetRobotLamp(const char* robotID, TsRobotLampStatus& lampStatus)
{
    return m_pSystemSdkImpl->GetRobotLamp(robotID, lampStatus);
}

int TcClientSdk::SetRobotLamp(const char* robotID, unsigned short lampID, unsigned char lamp)
{
    return m_pSystemSdkImpl->SetRobotLamp(robotID, lampID, lamp);
}

int TcClientSdk::GetRobotAvoidObstacle(const char* robotID, ushort& avoidObstacle)
{
    return m_pSystemSdkImpl->GetRobotAvoidObstacle(robotID, avoidObstacle);
}
int TcClientSdk::SetRobotAvoidObstacle(const char* robotID, ushort avoidObstacle)
{
    return m_pSystemSdkImpl->SetRobotAvoidObstacle(robotID, avoidObstacle);
}

int TcClientSdk::SetRobotTour(const TsRobotTour& robotTour)
{
    return m_pSystemSdkImpl->SetRobotTour(robotTour);
}

int TcClientSdk::GetRobotTour(const char* robotID, TsRobotTour& robotTour)
{
    return m_pSystemSdkImpl->GetRobotTour(robotID, robotTour);
}

int TcClientSdk::RobotParking(const char* robotID, unsigned char parking)
{
    return m_pSystemSdkImpl->RobotParking(robotID, parking);
}

int TcClientSdk::RobotTourCtr(const char* robotID, unsigned char action)
{
    return m_pSystemSdkImpl->RobotTourCtr(robotID, action);
}

int TcClientSdk::RobotScram(const char* robotID)
{
    return m_pSystemSdkImpl->RobotScram(robotID);
}

int TcClientSdk::RobotClear(const char* robotID)
{
    return m_pSystemSdkImpl->RobotClear(robotID);
}

int TcClientSdk::RobotCharge(const TsRobotChargeCtrl& chargeCtrl)
{
    return m_pSystemSdkImpl->RobotCharge(chargeCtrl);
}

int TcClientSdk::RobotReviseLocation(const char* robotID, int location)
{
    return m_pSystemSdkImpl->RobotReviseLocation(robotID, location);
}

int TcClientSdk::RobotAutoTour(const TsRobotAutoTour& autoTour)
{
    return m_pSystemSdkImpl->RobotAutoTour(autoTour);
}

int TcClientSdk::RobotPtzCtrl(const TsRobotPtzCtrl& ptzCtrl)
{
    return m_pSystemSdkImpl->RobotPtzCtrl(ptzCtrl);
}

int TcClientSdk::RobotShutdown(const char* robotID)
{
    return m_pSystemSdkImpl->RobotShutdown(robotID);
}
int TcClientSdk::RobotRestart(const char* robotID)
{
    return m_pSystemSdkImpl->RobotRestart(robotID);
}

int TcClientSdk::RobotArmCtrl(const TsRobotArmCtrl& armCtrl)
{
    return m_pSystemSdkImpl->RobotArmCtrl(armCtrl);
}

int TcClientSdk::RobotBackhome(const char* robotID)
{
    return m_pSystemSdkImpl->RobotBackhome(robotID);
}

int TcClientSdk::RobotGotoLocation(const char* robotID, int location)
{
    return m_pSystemSdkImpl->RobotGotoLocation(robotID, location);
}

int TcClientSdk::RobotManualTour(const char* robotID, ushort action)
{
    return m_pSystemSdkImpl->RobotManualTour(robotID, action);
}

int TcClientSdk::GetAlarmPolicy(const char* robotID, TsAlarmPolicy& alarmPolicy)
{
    return m_pSystemSdkImpl->GetAlarmPolicy(robotID, alarmPolicy);
}
int TcClientSdk::SetAlarmPolicy(const TsAlarmPolicy& alarmPolicy)
{
    return m_pSystemSdkImpl->SetAlarmPolicy(alarmPolicy);
}

int TcClientSdk::GetMonitoredDvsAlarmPolicy(TsAlarmPolicy& alarmPolicy)
{
    return m_pSystemSdkImpl->GetMonitoredDvsAlarmPolicy(alarmPolicy);
}
int TcClientSdk::SetMonitoredDvsAlarmPolicy(const TsAlarmPolicy& alarmPolicy)
{
    return m_pSystemSdkImpl->SetMonitoredDvsAlarmPolicy(alarmPolicy);
}

int TcClientSdk::AddPipeGallery(const TsPipeGallery& pipeGallery, unsigned short& galleryID)
{
    return m_pSystemSdkImpl->AddPipeGallery(pipeGallery, galleryID);
}
int TcClientSdk::GetPipeGallery(unsigned short galleryID, TsPipeGallery& pipeGallery)
{
    return m_pSystemSdkImpl->GetPipeGallery(galleryID, pipeGallery);
}
int TcClientSdk::GetPipeGallery(unsigned short queryPos, TsPipeGalleryQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetPipeGallery(queryPos, queryResult);
}
int TcClientSdk::SetPipeGallery(const TsPipeGallery& pipeGallery)
{
    return m_pSystemSdkImpl->SetPipeGallery(pipeGallery);
}
int TcClientSdk::DelPipeGallery(unsigned short galleryID)
{
    return m_pSystemSdkImpl->DelPipeGallery(galleryID);
}

int TcClientSdk::AddTourStation(const TsTourStation& tourStation, unsigned short& stationID)
{
    return m_pSystemSdkImpl->AddTourStation(tourStation, stationID);
}
int TcClientSdk::GetTourStation(unsigned short stationID, TsTourStation& tourStation)
{
    return m_pSystemSdkImpl->GetTourStation(stationID, tourStation);
}
int TcClientSdk::GetTourStation(unsigned short* arrID, unsigned short num, TsTourStationQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetTourStation(arrID, num, queryResult);
}
int TcClientSdk::GetTourStation(unsigned short queryPos, TsTourStationQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetTourStation(queryPos, queryResult);
}
int TcClientSdk::GetTourStation(unsigned short galleryID, unsigned short queryPos, TsTourStationQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetTourStation(galleryID, queryPos, queryResult);
}
int TcClientSdk::SetTourStation(const TsTourStation& tourStation)
{
    return m_pSystemSdkImpl->SetTourStation(tourStation);
}
int TcClientSdk::DelTourStation(unsigned short stationID)
{
    return m_pSystemSdkImpl->DelTourStation(stationID);
}

int TcClientSdk::AddTourLine(const TsTourLine& tourLine, unsigned short& lineID)
{
    return m_pSystemSdkImpl->AddTourLine(tourLine, lineID);
}
int TcClientSdk::GetTourLine(unsigned short lineID, TsTourLine& tourLine)
{
    return m_pSystemSdkImpl->GetTourLine(lineID, tourLine);
}
int TcClientSdk::GetTourLine(unsigned short queryPos, TsTourLineQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetTourLine(queryPos, queryResult);
}
int TcClientSdk::SetTourLine(const TsTourLine& tourLine)
{
    return m_pSystemSdkImpl->SetTourLine(tourLine);
}
int TcClientSdk::DelTourLine(unsigned short lineID)
{
    return m_pSystemSdkImpl->DelTourLine(lineID);
}

int TcClientSdk::AddTourTask(const TsTourTask& tourTask, unsigned short& taskID)
{
    uint nPerformTime = 0;
    return m_pSystemSdkImpl->AddTourTask(tourTask, taskID, nPerformTime);
}
int TcClientSdk::GetTourTask(unsigned short taskID, TsTourTask& tourTask)
{
    return m_pSystemSdkImpl->GetTourTask(taskID, tourTask);
}
int TcClientSdk::GetTourTask(unsigned short queryPos, TsTourTaskQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetTourTask(queryPos, queryResult);
}
int TcClientSdk::SetTourTask(const TsTourTask& tourTask)
{
    return m_pSystemSdkImpl->SetTourTask(tourTask);
}
int TcClientSdk::DelTourTask(unsigned short taskID)
{
    return m_pSystemSdkImpl->DelTourTask(taskID);
}

int TcClientSdk::QueryTourStatus(const TsTourReportQueryCondition& queryCondition, TsTourReportQueryResult& queryResult)
{
    return m_pSystemSdkImpl->QueryTourStatus(queryCondition, queryResult);
}

int TcClientSdk::QueryTourStatus(const TsTourReportQueryCondition& queryCondition, TsSummaryTourReportQueryResult& queryResult)
{
    return m_pSystemSdkImpl->QueryTourStatus(queryCondition, queryResult);
}

int TcClientSdk::SubscribeRealTimeTourStation()
{
    return m_pSystemSdkImpl->SubscribeRealTimeTourStation();
}

int TcClientSdk::DownloadTourReport(const char* reportFile, const char* savePath, char getImage, funcCallbackFileTransfer cbFun, ulong dwUser)
{
    return m_pSystemSdkImpl->DownloadTourReport(reportFile, savePath, getImage, cbFun, dwUser);
}

int TcClientSdk::RoadbaseCtrl(ushort groupID, uchar roadbaseID, ushort roadbaseType, ushort action, int param)
{
    return m_pSystemSdkImpl->RoadbaseCtrl(groupID, roadbaseID, roadbaseType, action, param);
}

int TcClientSdk::AddRoadbaseS2E(const TsRoadbaseS2E& roadbaseS2E, ushort& s2eID)
{
    return m_pSystemSdkImpl->AddRoadbaseS2E(roadbaseS2E, s2eID);
}

int TcClientSdk::GetRoadbaseS2EList(ushort queryPos, TsRoadbaseS2EQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetRoadbaseS2EList(queryPos, queryResult);
}

int TcClientSdk::GetRoadbaseS2EByGallery(ushort galleryID, ushort queryPos, TsRoadbaseS2EQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetRoadbaseS2EByGallery(galleryID, queryPos, queryResult);
}

int TcClientSdk::SetRoadbaseS2E(const TsRoadbaseS2E& roadbaseS2E)
{
    return m_pSystemSdkImpl->SetRoadbaseS2E(roadbaseS2E);
}

int TcClientSdk::DeleteRoadbaseS2E(ushort s2eID)
{
    return m_pSystemSdkImpl->DeleteRoadbaseS2E(s2eID);
}


int TcClientSdk::SetRoadbase(const TsRoadbase& roadbase)
{
    return m_pSystemSdkImpl->SetRoadbase(roadbase);
}

int TcClientSdk::GetRoadbaseList(ushort queryPos, TsRoadbaseQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetRoadbaseList(queryPos, queryResult);
}

int TcClientSdk::GetRoadbaseByGallery(ushort galleryID, ushort queryPos, TsRoadbaseQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetRoadbaseByGallery(galleryID, queryPos, queryResult);
}

int TcClientSdk::DeleteRoadbase(ushort s2eID, ushort roadbaseID)
{
    return m_pSystemSdkImpl->DeleteRoadbase(s2eID, roadbaseID);
}

int TcClientSdk::IvasGetStatus(int& status)
{
    return m_pSystemSdkImpl->IvasGetStatus(status);
}
int TcClientSdk::IvasAddSample(const char* imageFile, int level)
{
    return m_pSystemSdkImpl->IvasAddSample(imageFile, level);
}
int TcClientSdk::IvasClearSamples()
{
    return m_pSystemSdkImpl->IvasClearSamples();
}
int TcClientSdk::IvasRelearn()
{
    return m_pSystemSdkImpl->IvasRelearn();
}
int TcClientSdk::IvasAnalyze(const char* imageFile, int& level)
{
    return m_pSystemSdkImpl->IvasAnalyze(imageFile, level);
}

int TcClientSdk::GetRobotOnlineTimeCount(const TsRobotOnlineQueryCondition& queryCondition, TsRobotOnlineCountQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetRobotOnlineTimeCount(queryCondition, queryResult);
}
int TcClientSdk::GetOperationRecord(const TsOperationRecordQueryCondition& queryCondition, TsOperationRecordQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetOperationRecord(queryCondition, queryResult);
}

int TcClientSdk::GetSensorRecord(const TsCarStatusQueryCondition& queryCondition, TsCarStatusRecordQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetSensorRecord(queryCondition, queryResult);
}

int TcClientSdk::GetSensorRecordSummary(const TsCarStatusQueryCondition& queryCondition, TsCarStatusRecordQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetSensorRecordSummary(queryCondition, queryResult);
}

int TcClientSdk::GetMonitoredDvsRecord(const TsMonitoredDvsRecrdQueryCondition& queryCondition, TsMonitoredDvsRecordQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetMonitoredDvsRecord(queryCondition, queryResult);
}


int TcClientSdk::GetMonitoredDvsRecordSummary(const TsMonitoredDvsRecrdQueryCondition& queryCondition, TsMonitoredDvsRecordQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetMonitoredDvsRecordSummary(queryCondition, queryResult);
}

int TcClientSdk::GetLocationRecord(const TsCarStatusQueryCondition& queryCondition, TsCarStatusRecordQueryResult& queryResult)
{
    return m_pSystemSdkImpl->GetLocationRecord(queryCondition, queryResult);
}

int TcClientSdk::PtzThreeDimensionalPos(const TsPtz3DParam& ptz3DParam)
{
    return m_pSystemSdkImpl->PtzThreeDimensionalPos(ptz3DParam);
}

int TcClientSdk::SetLanguege(const int languegeType)
{
    return m_pSystemSdkImpl->SetLanguege(languegeType);
}