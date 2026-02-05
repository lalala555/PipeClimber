#ifndef _TC_ROBOT_SDK_IMPL_H_
#define _TC_ROBOT_SDK_IMPL_H_

#include "TcInetAddr.h"
#include "UsrDomain.h"
#include "TcUnsSocket.h"
#include "TcCmdTransmitProxy.h"
#include "TcUnsThread.h"
#include "TsMessage.h"
#include "TsJob.h"
#include "ThermalDataCollector.h"
#include "RobotMsgHandler.h"
#include "UploadTourReportSession.h"

#define MAX_MSG_QUEUE_NUM	8		//消息队列大小

enum TeConnectStatus
{
    ENM_CONNECT_IDLE = 0,	//未连接
    ENM_CONNECTED,			//连接
    ENM_DISCONNECT			//断开
};

class RobotSdkImpl : public TcUnsThread
{
public:
    RobotSdkImpl(void);
    virtual ~RobotSdkImpl(void);

    void SetUnsAddr(const char* unsIP, const int unsPort);
    void SetUserInfo(const char* name, const char* pwd, const char* robotID);
    void SetRobotInfo(const TsRobotInfo& robotInfo);
    void SetMediaChannelInfo(const TsMediaChannelInfo& channelInfo, short mode);
    void SetTimeout(int timeout);
    void SetConnectInterval(int interval);
    void SetCallbackConnectStatus(funcCallbackConnectStatus cbFunc, unsigned long dwUser);
    void SetCallbackHandleMessage(funcCallbackHandleMessage cbFunc, unsigned long dwUser);
    int Open();
    void Close();

    int GetUnsDateTime(unsigned int& seconds);
    int GetRobotName(char* robotName, int size);
    int GetPipeGallery(const char* galleryName, TsPipeGallery& pipeGallery);
    int GetPipeGallery(const ushort galleryID, TsPipeGallery& pipeGallery);
    int GetPipeGallery(ushort queryPos, TsPipeGalleryQueryResult& queryResult);
	int SetRoadbase(const TsRoadbase& roadbase);
	int AddRoadbaseS2e(const TsRoadbaseS2E& roadbaseS2E, ushort& s2eID);
public:
    int NotifyCarStatus(const TsCarStatus& carStatus);
    int NotifyBatteryInfo(const TsBatteryInfo& batteryInfo);
    int NotifyRunningLog(const TsRobotRunningLog& runningStatus);
    int NotifyArmStatus(const TsRobotArmStatus& armStatus);
    int NotifyPtzStatus(const TsRobotPtzStatus& ptzStatus);
    int NotifyAlarmInfo(const TsAlarmInfo& alarmInfo);
    int NotifyTourStatus(const TsTourStatus& tourStatus);
    int NotifyThermal(const TsRobotThermal& robotThermal);

    int GetRoadbase(ushort galleryID, ushort queryPos, TsRoadbaseQueryResult& queryResult);
    int RoadbaseCtrl(unsigned short groupID, unsigned char roadbaseID, unsigned short roadbaseType, unsigned short action);

    int GetTourStation(unsigned short* arrID, unsigned short num, TsTourStationQueryResult& queryResult);
    int GetTourLine(unsigned short lineID, TsTourLine& tourLine);

    int UploadTourReport(const TsTourStatus& tourStatus, const char* reportFile, funcCallbackFileTransfer cbFun, unsigned long dwUser, bool singleStation);

    static int Snapshot(unsigned short channelID, unsigned short streamID, TsMediaFrame& mediaFrame, unsigned short timeout = 3/*秒*/);
    static int Snapshot(unsigned short channelID, unsigned short streamID, const char* jpgPath);
private:
    virtual bool BeforeThreadStart();
    virtual bool AfterThreadStop();
    virtual int Thread();

    int StartMsgTransmit();
    int StopMsgTransmit();

    int StartMedia();
    int StopMedia();

    int DoJob();

    void HandleConnectStatus(int errCode);

    int Notify(void* msg, unsigned short msgLen);

    int AddSimpleJob(void* inParam, unsigned short inParamLen);
    int AddJob(void* inParam, unsigned short inParamLen, void* outParam, unsigned short outParamSize);

private:
    int Login();
    int Logout();
    int NotifyRobotReady(const TsRobotInfo& robotInfo);
    int Heartbeat();

    int CmdCommunicating(const char* reqCmd, unsigned short reqCmdLen, char* respCmd, unsigned short respCmdSize);

    int CreateDataChannel(TcUnsSocket& unsSocket, unsigned short& dataChannel);
private:
    RobotSdkImpl(const RobotSdkImpl& p_objRobotSdkImpl);
    RobotSdkImpl& operator=(const RobotSdkImpl& p_objRobotSdkImpl);

private:
    TcUnsMutex					m_mutex;				//资源锁
    TcUnsSocket					m_Socket;				//连接socket
    TcInetAddr					m_AccessAddr;			//服务器地址
    int							m_nTimeOut;				//超时时间
    int							m_nConnectInterval;		//重连间隔
    unsigned int				m_nConnectTime;			//重连次数
    TsLoginInfo					m_LoginInfo;			//登录信息
    int							m_nMediaPort;			//数据端口
    TsRobotInfo					m_RobotInfo;			//机器人信息
    short                       m_nMediaMode;           //媒体源工作模式

    TcCmdTransmitProxy			m_CmdProxy;				//命令收发代理
    TeConnectStatus				m_ConnectStatus;		//连接标记
    short						m_nErrCode;				//错误码
    bool						m_bReady;				//就绪标记
    unsigned short				m_nHeartbeatInterval;
    unsigned short				m_nHeartbeatCount;		//心跳
    uint                        m_nSeq;

    funcCallbackConnectStatus	m_funcCallbackConnectStatus;
    unsigned long				m_userHandleConnectStatus;

    RobotMsgHandler				m_MsgHandler;

    UploadTourReportSession		m_UploadTourReportSession;		//上传巡检报告的线程

    ThermalDataCollector*		m_pThermalDataCollector;		//热成像最高温采集器

};

#endif //_TC_ROBOT_SDK_IMPL_H_