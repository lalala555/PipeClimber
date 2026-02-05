#ifndef _TC_ROBOT_SDK_H_
#define _TC_ROBOT_SDK_H_

#include "UsrDomain.h"
#include "UsrCommonConst.h"

class RobotSdkImpl;

#if (defined(WIN32) || defined(_WIN32_WCE))
    #include <WinSock2.h>
    #define SOCKETHANDLE							SOCKET
#else
    #define SOCKETHANDLE							int
#endif //end WIN32

class RobotSdk
{
public:
    RobotSdk(void);
    virtual ~RobotSdk(void);
    static int SetMediaChannelDataTime(char* dvsIP, char* user, char* pwd);
    static void SetCallbackMediaStatus(funcCBMediaStatusV2 cbFun, ulong dwUser);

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
    	robotID, 机器人ID
    ************************************************************************/
    void SetUserInfo(const char* name, const char* pwd, const char* robotID);

    /************************************************************************
    概述：设置机器人信息
    输入：
    	robotInfo, 机器人信息。SDK登录成功后必须上报
    ************************************************************************/
    void SetRobotInfo(const TsRobotInfo& robotInfo);

    /************************************************************************
    概述：设置媒体通道信息
    输入：
    	channelInfo, 媒体通道信息
        mode, 媒体工作模式, 0 表示正常模式，1 表示mock本地文件模式，2 表示远程代理模式
    ************************************************************************/
    void SetMediaChannelInfo(const TsMediaChannelInfo& channelInfo, short mode);

    /************************************************************************
    概述：设置连接超时时间
    输入：
    	timeout，超时时间，单位：毫秒。默认5s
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

    /**
    概述：设置消息处理回调
    说明：
      1、不能在回调方法里面调用SDK
      2、需要处理的消息有,下表中 inParamLen = sizeof(inParam)
      当 outParam != NULL 时，outParamSize = sizeof(outParam)
      3、cmdID 定义在 CommandConst.h 文件中

                   cmdID                   |        inParam       |  inParamLen  |       outParam       |  outParamSize   |     说明
      -------------------------------------|----------------------|--------------|----------------------|-----------------|---------------
       CST_CMD_CTRL_ROBOT_MOTION           | TsRobotMotion        |              | NULL                 | 0               |  机器人运动控制
       CST_CMD_SET_ROBOT_PRESSURE          | TsRobotPressure      |              | NULL                 | 0               |  压紧轮
       CST_CMD_GET_ROBOT_LAMP              | char RobotID[]       | ROBOT_ID_LEN | TsRobotLampStatus    |                 |  获取灯光
       CST_CMD_SET_ROBOT_LAMP              | TsRobotLamp          |              | NULL                 | 0               |  设置灯光
       CST_CMD_GET_AVOID_OBSTACLE          | char RobotID[]       | ROBOT_ID_LEN | TsRobotAvoidObstacle |                 |  获取避障状态
       CST_CMD_SET_AVOID_OBSTACLE          | TsRobotAvoidObstacle |              | NULL                 | 0               |  设置避障状态
       CST_CMD_ROBOT_PARKING               | TsRobotParking       |              | NULL                 | 0               |  驻车控制
       CST_CMD_ROBOT_SCRAM                 | char RobotID[]       | ROBOT_ID_LEN | NULL                 | 0               |  急停控制
       CST_CMD_ROBOT_CLEAR                 | char RobotID[]       | ROBOT_ID_LEN | NULL                 | 0               |  清错
       CST_CMD_ROBOT_SHUTDOWN              | char RobotID[]       | ROBOT_ID_LEN | NULL                 | 0               |  关机
       CST_CMD_ROBOT_RESTART               | char RobotID[]       | ROBOT_ID_LEN | NULL                 | 0               |  重启
       CST_CMD_ROBOT_BACK_HOME             | char RobotID[]       | ROBOT_ID_LEN | NULL                 | 0               |  返航
       CST_CMD_ROBOT_CHARGE                | TsRobotChargeCtrl    |              | NULL                 | 0               |  充电控制
       CST_CMD_ROBOT_REVISE_LOCATION       | TsRobotLocation      |              | NULL                 | 0               |  位置校正
       CST_CMD_ROBOT_GOTO_LOCATION         | TsRobotLocation      |              | NULL                 | 0               |  一键定位
       CST_CMD_ROBOT_MANUAL_TOUR           | TsManualTourParam    |              | NULL                 | 0               |  手动巡检
       CST_CMD_SET_ROBOT_TOUR              | TsRobotTour          |              | NULL                 | 0               |  巡检策略配置
       CST_CMD_GET_ROBOT_TOUR              | char RobotID[]       | ROBOT_ID_LEN | TsRobotTour          |                 |  巡检策略查询
       CST_CMD_ROBOT_AUTO_TOUR             | TsRobotAutoTour      |              | NULL                 | 0               |  自动巡检
       CST_CMD_ROBOT_PTZ_CTRL              | TsRobotPtzCtrl       |              | NULL                 | 0               |  云台控制
       CST_CMD_ROBOT_PTZ_3DPOSITION        | TsPtz3DParam         |              | NULL                 | 0               |  云台3d位置控制
       CST_CMD_ROBOT_ARM_CTRL              | TsRobotArmCtrl       |              | NULL                 | 0               |  机械臂控制
       CST_CMD_GET_ALARM_POLICY            | char RobotID[]       | ROBOT_ID_LEN | TsAlarmPolicy        |                 |  获取报警参数
       CST_CMD_SET_ALARM_POLICY            | TsAlarmPolicy        |              | NULL                 | 0               |  设置报警参数
       CST_CMD_ROADBASE_STATUS             | TsRoadbase           |              | NULL                 | 0               |  路基状态
       CST_CMD_SET_TOUR_TASK               | TsTourTask           |              | NULL                 | 0               |  设置巡检任务
       CST_CMD_GET_MEDIA_SUMMARY_INFO      | char RobotID[]       | ROBOT_ID_LEN | TsMediaSummaryInfo   |                 |  获取流媒体概要信息
       CST_CMD_GET_VERSION                 | char RobotID[]       | ROBOT_ID_LEN | char version[]       | MAX_VERSION_LEN |  获取版本
       CST_CMD_SET_ROBOT_NAME              | char Name[]          | DEV_NAME_LEN |                      | 0               |  设置机器人名称
       CST_CMD_SUBSCRIBE_RT_TOUR_STATION   | NULL                 | 0            | NULL                 | 0               |  订阅站点巡检结果实时上传
       CST_CMD_UNSUBSCRIBE_RT_TOUR_STATION | NULL                 | 0            | NULL                 | 0               |  取消订阅站点巡检结果实时上传
       CST_CMD_ALARM_INFO                  | TsAlarmInfo          |              | NULL                 | 0               |  路基设备的报警信息
       CST_CMD_GET_TOUR_STATUS             | char RobotID[]       | ROBOT_ID_LEN | TsTourStatus         |                 |  获取巡检状态
    */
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
    int NotifyCarStatus(const TsCarStatus& carStatus);
    int NotifyBatteryInfo(const TsBatteryInfo& batteryInfo);
    int NotifyRunningLog(const TsRobotRunningLog& runningStatus);
    int NotifyArmStatus(const TsRobotArmStatus& armStatus);
    int NotifyPtzStatus(const TsRobotPtzStatus& ptzStatus);
    int NotifyAlarmInfo(const TsAlarmInfo& alarmInfo);
    int NotifyTourStatus(const TsTourStatus& tourStatus);
    int NotifyThermal(const TsRobotThermal& robotThermal);

    int GetRoadbase(ushort galleryID, ushort queryPos, TsRoadbaseQueryResult& queryResult);

    /************************************************************************
    概述：路基设备控制
    输入：
        s2eID,路基转换器ID
        roadbaseID，路基设备ID
        roadbaseType，路基设备类型，见 TeRoadbaseType
    	action，控制参数，根据路基类型，见 TeRoadbaseAction
    ************************************************************************/
    int RoadbaseCtrl(unsigned short s2eID, unsigned char roadbaseID, unsigned short roadbaseType, unsigned short action);

    /************************************************************************
    概述：获取巡检站点
    输入：
        arrID,站点ID列表，从线路中获取
        num，站点列表个数，超过10个站点时，需分页查询
    输出：
        queryResult,查询结果
    ************************************************************************/
    int GetTourStation(unsigned short* arrID, unsigned short num, TsTourStationQueryResult& queryResult);
    int GetTourLine(unsigned short lineID, TsTourLine& tourLine);

    /************************************************************************
    概述：巡检报告上传
    ************************************************************************/
    int UploadTourReport(const TsTourStatus& tourStatus, const char* reportFile, funcCallbackFileTransfer cbFun, unsigned long dwUser, bool singleStation = false);

    static int Snapshot(unsigned short channelID, unsigned short streamID, TsMediaFrame& mediaFrame, unsigned short timeout = 3/*秒*/);
    static int Snapshot(unsigned short channelID, unsigned short streamID, const char* jpgPath);
private:
    RobotSdk(const RobotSdk& p_objRobotSdk);
    RobotSdk& operator=(const RobotSdk& p_objRobotSdk);

private:
    RobotSdkImpl*		pRobotSdkImpl;
};

#endif //_TC_ROBOT_SDK_H_