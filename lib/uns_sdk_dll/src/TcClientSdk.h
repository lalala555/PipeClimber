#ifndef _TC_CLIENT_SDK_H_
#define _TC_CLIENT_SDK_H_

#include "UsrDomain.h"
#include "UsrCommonConst.h"

class TcClientSdkImplV2;

#if (defined(WIN32) || defined(_WIN32_WCE))
    #include <WinSock2.h>
    #define SOCKETHANDLE							SOCKET
#else
    #define SOCKETHANDLE							int
#endif //end WIN32

class __declspec(dllexport) TcClientSdk
{
public:
    TcClientSdk(void);
    virtual ~TcClientSdk(void);

    /************************************************************************
    概述：设置节点服务器地址
    输入：
    	unsIP，服务器IP
    	unsPort，服务端口
    ************************************************************************/
    void SetUnsAddr(const char* unsIP, const int unsPort);

    /************************************************************************
    概述：设置登录用户信息
    输入：
    	name，用户名
    	pwd，密码
    ************************************************************************/
    void SetLoginUser(const char* name, const char* pwd);

    /************************************************************************
    概述：设置连接超时时间
    输入：
    	timeout，超时时间，单位：毫秒。sdk默认5s
    ************************************************************************/
    void SetTimeout(int timeout);

    /************************************************************************
    概述：设置断线重连间隔
    输入：
    	interval，重连间隔，单位：毫秒。sdk默认5s
    ************************************************************************/
    void SetConnectInterval(int interval);

    /************************************************************************
    概述：设置连接状态消息回调
    ************************************************************************/
    void SetCallbackConnectStatus(funcCallbackConnectStatus cbFunc, unsigned long dwUser);

    /************************************************************************
    概述：设置命令消息回调
    说明：
    	该回调中需要处理的消息及对应实体如下：
    	CST_CMD_ROBOT_STATUS:
    	CST_CMD_ROBOT_READY:
    	CST_CMD_ROBOT_CAR_STATUS:
    	CST_CMD_ROBOT_SENSOR_INFO:
    	CST_CMD_ROBOT_BATTERY_INFO:
    	CST_CMD_ROBOT_THERMAL:
    	CST_CMD_ROADBASE_STATUS:
    	CST_CMD_ROBOT_RUNNING_LOG:
        CST_CMD_ROADBASE_BATTERY_STATUS:
        CST_CMD_LEVEL_SENSOR_STATUS:
    ************************************************************************/
    void SetCallbackHandleMessage(funcCallbackHandleMessage cbFunc, unsigned long dwUser);

    int Open();
    void Close();

    /************************************************************************
    概述：配置角色信息
    ************************************************************************/
    int AddRoleInfo(const TsRoleInfo& roleInfo, uint& roleID);
    int GetRoleInfo(uint roleID, TsRoleInfo& roleInfo);
    int GetRoleInfo(ushort queryPos, TsRoleInfoQueryResult& queryResult);
    int SetRoleInfo(const TsRoleInfo& roleInfo);
    int DeleteRoleInfo(uint roleID);

    /************************************************************************
    概述：配置角色权限
    ************************************************************************/
    int SetRolePrivilege(const TsRolePrivilege& rolePrivilege);
    int GetRolePrivilege(uint roleID, TsRolePrivilege& rolePrivilege);

    /************************************************************************
    概述：配置用户信息
    ************************************************************************/
    int IsUserExisted(const char* userID, uchar& existedFlag);
    int AddUserInfo(const TsUserInfo& userInfo);
    int GetUserInfo(const char* userID, TsUserInfo& userInfo);
    int GetUserInfo(ushort queryPos, TsUserInfoQueryResult& queryResult);
    int SetUserInfo(const TsUserInfo& userInfo);
    int DeleteUserInfo(const char* userID);

    /************************************************************************
    概述：获取服务器版本
    说明：
    ************************************************************************/
    int GetVersion(char* unsVersion, int size);

    /************************************************************************
    概述：获取机器人信息
    说明：
    ************************************************************************/
    int GetRobotInfo(unsigned short queryPos, TsRobotInfoQueryResult& queryResult);
    int GetRobotInfo(const char* robotID, TsRobotInfo& robotInfo);

    int GetRobotStatus(unsigned short queryPos, TsRobotStatusQueryResult& queryResult);
    int GetRobotStatus(const char* robotID, TsRobotStatus& robotStatus);
    int GetRobotMediaStatus(const char* robotID, TsRobotMediaStatus& mediaStatus);

    int GetMediaChannelSummaryInfo(const char* robotID, TsMediaSummaryInfo& summaryInfo);
    int GetLiveMediaUrl(const char* robotID, int channelID, int protocol, char* url, int size);
    int GetRobotVersion(const char* robotID, char* version, int size);

    int SetRobotName(const char* robotID, const char* name);
    int DelRobot(const char* robotID);

    int GetUnsDateTime(unsigned int& seconds);

    int SetRecordPolicy(const TsRecordPolicy& recordPolicy);
    int GetRecordPolicy(const char* robotID, TsRecordPolicy& recordPolicy);
    int GetRecordPolicy(TsRecordPolicy* arrRecordPolicy, const int size);

    int GetRecordStatus(const char* robotID, TsRobotMediaStatus& recordStatus);

    int GetRecordExpireTime(unsigned int& expireTime);
    int SetRecordExpireTime(unsigned int expireTime);

    int GetRecordRobotInfo(unsigned short queryPos, TsRobotInfoQueryResult& queryResult);
    int GetRecordChannelSummaryInfo(const char* robotID, TsMediaSummaryInfo& summaryInfo);
    int GetRecordCalendar(const char* robotID, unsigned int yearMonth, unsigned int& recordCanlendar);

    int QueryStorage(const TsStorageQueryCondition& queryCondition, TsStorageQueryResult& queryResult);

    int Snapshot(const char* robotID, unsigned short channelID, unsigned short streamID, const TsSnapshotTask& snapshotTask);

    int QueryAlarmLog(const TsAlarmLogQueryCondition& queryCondition, TsAlarmLogQueryResult& queryResult);
    int QueryAlarmSummary(const TsAlarmLogQueryCondition& queryCondition, TsAlarmSummaryQueryResult& queryResult);


    /************************************************************************
    概述：机器人控制接口
    ************************************************************************/
    int CtrlRobotMotion(const char* robotID, short speed);
    int SetRobotPressure(const char* robotID, unsigned short pressure);
    int GetRobotLamp(const char* robotID, TsRobotLampStatus& lampStatus);
    int SetRobotLamp(const char* robotID, unsigned short lampID, unsigned char lamp);
    int GetRobotAvoidObstacle(const char* robotID, ushort& avoidObstacle);
    int SetRobotAvoidObstacle(const char* robotID, ushort avoidObstacle);
    int SetRobotTour(const TsRobotTour& robotTour);
    int GetRobotTour(const char* robotID, TsRobotTour& robotTour);
    int RobotParking(const char* robotID, unsigned char parking);
    int RobotTourCtr(const char* robotID, unsigned char action);
    int RobotScram(const char* robotID);
    int RobotClear(const char* robotID);
    int RobotCharge(const TsRobotChargeCtrl& chargeCtrl);
    int RobotReviseLocation(const char* robotID, int location);
    int RobotAutoTour(const TsRobotAutoTour& autoTour);
    int RobotPtzCtrl(const TsRobotPtzCtrl& ptzCtrl);
    int RobotShutdown(const char* robotID);
    int RobotRestart(const char* robotID);
    int RobotArmCtrl(const TsRobotArmCtrl& armCtrl);
    int RobotBackhome(const char* robotID);
    int RobotGotoLocation(const char* robotID, int location);
    int RobotManualTour(const char* robotID, ushort action);
    int GetAlarmPolicy(const char* robotID, TsAlarmPolicy& alarmPolicy);
    int SetAlarmPolicy(const TsAlarmPolicy& alarmPolicy);
    int GetMonitoredDvsAlarmPolicy(TsAlarmPolicy& alarmPolicy);
    int SetMonitoredDvsAlarmPolicy(const TsAlarmPolicy& alarmPolicy);


    /************************************************************************
    概述：管廊信息配置接口
    ************************************************************************/
    int AddPipeGallery(const TsPipeGallery& pipeGallery, unsigned short& galleryID);
    int GetPipeGallery(unsigned short galleryID, TsPipeGallery& pipeGallery);
    int GetPipeGallery(unsigned short queryPos, TsPipeGalleryQueryResult& queryResult);
    int SetPipeGallery(const TsPipeGallery& pipeGallery);
    int DelPipeGallery(unsigned short galleryID);

    /************************************************************************
    概述：巡检点信息配置接口
    ************************************************************************/
    int AddTourStation(const TsTourStation& tourStation, unsigned short& stationID);
    int GetTourStation(unsigned short stationID, TsTourStation& tourStation);
    int GetTourStation(unsigned short* arrID, unsigned short num, TsTourStationQueryResult& queryResult);
    int GetTourStation(unsigned short queryPos, TsTourStationQueryResult& queryResult);
    int GetTourStation(unsigned short galleryID, unsigned short queryPos, TsTourStationQueryResult& queryResult);
    int SetTourStation(const TsTourStation& tourStation);
    int DelTourStation(unsigned short stationID);

    /************************************************************************
    概述：巡检线路配置接口
    ************************************************************************/
    int AddTourLine(const TsTourLine& tourLine, unsigned short& lineID);
    int GetTourLine(unsigned short lineID, TsTourLine& tourLine);
    int GetTourLine(unsigned short queryPos, TsTourLineQueryResult& queryResult);
    int SetTourLine(const TsTourLine& tourLine);
    int DelTourLine(unsigned short lineID);

    /************************************************************************
    概述：巡检任务配置接口
    ************************************************************************/
    int AddTourTask(const TsTourTask& tourTask, unsigned short& taskID);
    int GetTourTask(unsigned short taskID, TsTourTask& tourTask);
    int GetTourTask(unsigned short queryPos, TsTourTaskQueryResult& queryResult);
    int SetTourTask(const TsTourTask& tourTask);
    int DelTourTask(unsigned short taskID);

    int QueryTourStatus(const TsTourReportQueryCondition& queryCondition, TsSummaryTourReportQueryResult& queryResult);
    int QueryTourStatus(const TsTourReportQueryCondition& queryCondition, TsTourReportQueryResult& queryResult);
    int SubscribeRealTimeTourStation();
    int DownloadTourReport(const char* reportFile, const char* savePath, char getImage, funcCallbackFileTransfer cbFun, ulong dwUser);

    /************************************************************************
    概述：路基设备控制
    输入：
    	roadbaseType，路基设备类型，见 TeRoadbaseType
    	roadbaseID，路基设备ID
    	action，控制参数，根据路基类型，见 TeRoadbaseAction
    ************************************************************************/
    int RoadbaseCtrl(ushort groupID, uchar roadbaseID, ushort roadbaseType, ushort action, int param);

    int AddRoadbaseS2E(const TsRoadbaseS2E& roadbaseS2E, ushort& s2eID);
    int GetRoadbaseS2EList(ushort queryPos, TsRoadbaseS2EQueryResult& queryResult);
    int GetRoadbaseS2EByGallery(ushort galleryID, ushort queryPos, TsRoadbaseS2EQueryResult& queryResult);
    int SetRoadbaseS2E(const TsRoadbaseS2E& roadbaseS2E);
    int DeleteRoadbaseS2E(ushort s2eID);

    int SetRoadbase(const TsRoadbase& roadbase);
    int GetRoadbaseList(ushort queryPos, TsRoadbaseQueryResult& queryResult);
    int GetRoadbaseByGallery(ushort galleryID, ushort queryPos, TsRoadbaseQueryResult& queryResult);
    int DeleteRoadbase(ushort s2eID, ushort roadbaseID);

    int IvasGetStatus(int& status);
    int IvasAddSample(const char* imageFile, int level);
    int IvasClearSamples();
    int IvasRelearn();
    int IvasAnalyze(const char* imageFile, int& level);
    int GetRobotOnlineTimeCount(const TsRobotOnlineQueryCondition& queryCondition, TsRobotOnlineCountQueryResult& queryResult);
    int GetOperationRecord(const TsOperationRecordQueryCondition& queryCondition, TsOperationRecordQueryResult& queryResult);
    int GetSensorRecord(const TsCarStatusQueryCondition& queryCondition, TsCarStatusRecordQueryResult& queryResult);
    int GetSensorRecordSummary(const TsCarStatusQueryCondition& queryCondition, TsCarStatusRecordQueryResult& queryResult);
    int GetMonitoredDvsRecord(const TsMonitoredDvsRecrdQueryCondition& queryCondition, TsMonitoredDvsRecordQueryResult& queryResult);
    int GetMonitoredDvsRecordSummary(const TsMonitoredDvsRecrdQueryCondition& queryCondition, TsMonitoredDvsRecordQueryResult& queryResult);

    int GetLocationRecord(const TsCarStatusQueryCondition& queryCondition, TsCarStatusRecordQueryResult& queryResult);
    int PtzThreeDimensionalPos(const TsPtz3DParam& ptz3DParam);
    int SetLanguege(const int languegeType);
private:
    TcClientSdk(const TcClientSdk& p_objTcSystemSdk);
    TcClientSdk& operator=(const TcClientSdk& p_objTcSystemSdk);

private:
    TcClientSdkImplV2*		m_pSystemSdkImpl;
};

#endif //_TC_CLIENT_SDK_H_