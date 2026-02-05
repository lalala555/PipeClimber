#ifndef _CLIENT_SDK_SESSION_H_
#define _CLIENT_SDK_SESSION_H_

#include "TcInetAddr.h"
#include "UsrDomain.h"
#include "TcUnsSocket.h"
#include "TcCmdTransmitProxy.h"
#include "TcClientMsgHandler.h"
#include "DownloadTourReportSession.h"

enum TeConnectStatus
{
    ENM_CONNECT_IDLE = 0,	//未连接
    ENM_CONNECTED,			//连接
    ENM_DISCONNECT			//断开
};

class ClientSdkSession
{
public:
    ClientSdkSession(const TeDvsType dvsType);
    virtual ~ClientSdkSession(void);

    void SetUnsAddr(const char* unsIP, const int unsPort);
    void SetLoginUser(const char* userID, const char* pwd);
    void SetTimeout(int timeout);
    void SetHeartbeatInterval(ushort interval);
    void SetCallbackHandleMessage(funcCallbackHandleMessage cbFunc, unsigned long dwUser);

    int Open();
    void Close();

    bool IsConnected();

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

    int GetVersion(char* unsVersion, int size);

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
    int AddTourTask(const TsTourTask& tourTask, ushort& taskID, uint& performTime);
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

    int StartMsgTransmit();
    int StopMsgTransmit();

    int CreateDataChannel(TcUnsSocket& unsSocket, unsigned short& dataChannel);

    int Heartbeat();
    int Heartbeat(ushort& checkCount);

    int StartLivePriview(TsMediaSourceID& sourceID, ushort dataChannelID, ushort& consumerID);
    int StopLivePriview(ushort consumerID);

    int StartTalkback(const TsMediaSourceID& mediaSourceID, ushort consumerID);
    int StopTalkback(const TsMediaSourceID& mediaSourceID, ushort consumerID);

    int StartStorageRetrieval(const char* robotID);
    int StopStorageRetrieval();

    int SetRetrievalTime(uint beginSecond, uint endSecond);
    int SetSkipBlankSpaceFlag(bool flag);
    int SetRetrievalRate(float rate, INT64& frameTimestamp);

    int StartChannelMedia(ushort channelID, uint dataChannelID, INT64 beginMsec, INT64 endMsec);
    int StopChannelMedia(ushort channelID);

    int LocateTime(uint second, TsRetrievalLocateTime& retrievalLocteTime);
    int Pause();
    int PlayNextFrame();
    int BeginBrowse();
    int Browse(uint browseSecond);
    int EndBrowse();

    int GetRobotOnlineTimeCount(const TsRobotOnlineQueryCondition& queryCondition, TsRobotOnlineCountQueryResult& queryResult);
    int GetOperationRecord(const TsOperationRecordQueryCondition& queryCondition, TsOperationRecordQueryResult& queryResult);
    int GetSensorRecord(const TsCarStatusQueryCondition& queryCondition, TsCarStatusRecordQueryResult& queryResult);
    int GetSensorRecordSummary(const TsCarStatusQueryCondition& queryCondition, TsCarStatusRecordQueryResult& queryResult);
    int GetMonitoredDvsRecord(const TsMonitoredDvsRecrdQueryCondition& queryCondition, TsMonitoredDvsRecordQueryResult& queryResult);
    int GetMonitoredDvsRecordSummary(const TsMonitoredDvsRecrdQueryCondition& queryCondition, TsMonitoredDvsRecordQueryResult& queryResult);
    int GetLocationRecord(const TsCarStatusQueryCondition& queryCondition, TsCarStatusRecordQueryResult& queryResult);
    int PtzThreeDimensionalPos(const TsPtz3DParam& ptz3DParam);

    void OperationExplain(TsOperationRecordQueryResult& queryResult);
    int SetLanguege(const int languegeType);
private:
    int Login();
    int Logout();

    int AddRobotSimpleJob(const char* robotID, unsigned int cmdID);
    int AddSimpleJob(void* inParam, unsigned short inParamLen);
    int AddJob(void* inParam, unsigned short inParamLen, void* outParam = NULL, unsigned short outParamSize = 0);


private:
    ClientSdkSession(const ClientSdkSession& p_objClientSdkSession);
    ClientSdkSession& operator=(const ClientSdkSession& p_objClientSdkSession);

private:
    TcUnsMutex      m_mutex;				//资源锁
    TcUnsSocket		m_Socket;				//连接socket
    TcInetAddr		m_AccessAddr;	        //服务器地址
    int				m_nTimeOut;		        //超时时间
    TsLoginInfo		m_LoginInfo;			//登录信息
    int	            m_nMediaPort;			//数据端口

    TcCmdTransmitProxy           m_CmdProxy;			//命令收发代理
    unsigned short               m_nHeartbeatCount;		//心跳计数
    unsigned short               m_nHeartbeatInterval;  //心跳间隔
    uint                         m_nSeq;
    int                          m_nLanguegeType;         //语言类型
    TcClientMsgHandler*          m_MsgHandler;
    DownloadTourReportSession*   m_DownloadTourReportSession;

protected:
    short				         m_nErrCode;			//错误码
    TeConnectStatus              m_ConnectStatus;		//连接标记
};

#endif //_CLIENT_SDK_SESSION_H_