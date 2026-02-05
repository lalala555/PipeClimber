#ifndef _USR_SYSTEM_SDK_H_
#define _USR_SYSTEM_SDK_H_

#include "UsrDomain.h"

#ifndef USR_C_API
    #define USR_C_API  extern "C" __declspec(dllexport)
#endif

/**
* @brief   初始化sdk
* @return  sdk句柄
* @warning 必调接口，在其他接口之前
*/
USR_C_API ulong USR_InitSystemSdk();


/**
* @brief   反初始化sdk
* @param   usrHandle [in out] sdk句柄指针
* @note    接口中释放sdk分配的资源，句柄指针将置 0
* @warning 必调接口，释放资源
*/
USR_C_API void USR_UninitSystemSDK(ulong* usrHandle);

/**
* @brief  获取sdk库的版本号
* @param  version [out] sdk版本号接收缓存
* @param  size     [in] 接收缓存大小
* @return sdk版本号接收缓存
* @note   建议缓存大小 > 32 字节
*/
USR_C_API void USR_GetSdkVersion(char* version, int size);

/**
* @brief 错误码字符化
* @param error [in] 错误码
* @return 错误码的简要说明
*/
USR_C_API const char* USR_GetError(int error);

/**
* @brief 设置节点服务器地址
* @param usrHandle [in] sdk句柄
* @param unsIP     [in] 服务器IP
* @param unsPort   [in] 服务端口
*/
USR_C_API void USR_SetUnsAddr(ulong usrHandle, const char* unsIP, const int unsPort);

/**
* @brief 设置登录用户信息
* @param usrHandle [in] SDK 句柄
* @param userID    [in] 用户账号ID
* @param pwd       [in] 用户密码
*/
USR_C_API void USR_SetLoginUser(ulong usrHandle, const char* userID, const char* pwd);

/**
* @brief 设置连接超时时间
* @param usrHandle [in] SDK 句柄
* @param timeout   [in] 超时时间，单位：毫秒
* @note  SDK 默认超时时间 5 秒
*/
USR_C_API void USR_SetTimeout(ulong usrHandle, int timeout);

/**
* @brief 设置断线重连间隔
* @param usrHandle [in] SDK 句柄
* @param interval  [in] 重连间隔，单位：毫秒
* @note  SDK 默认重连间隔 5 秒
*/
USR_C_API void USR_SetConnectInterval(ulong usrHandle, int interval);

/**
* @brief 设置连接状态回调
* @param usrHandle [in] SDK 句柄
* @param cbFunc    [in] 连接状态回调函数
* @param dwUser    [in] 用户数据
*/
USR_C_API void USR_SetCallbackConnectStatus(ulong usrHandle, funcCallbackConnectStatus cbFunc, ulong dwUser);

/**
* @brief 设置消息处理回调
* @param usrHandle [in] SDK 句柄
* @param cbFunc    [in] 消息处理回调函数
* @param dwUser    [in] 用户数据
* @note
         1、不能在回调方法里面调用SDK \n
         2、需要处理的消息有,下表中 inParamLen = sizeof(inParam) \n
         当 outParam != NULL 时，outParamSize = sizeof(outParam) \n
         cmdID  |      inParam       | inParamLen | outParam | outParamSize |     说明
         -------|--------------------|------------|----------|--------------|---------------
         0x8000 | TsRobotStatus      |            | NULL     | 0            | 机器人在线状态
         0x8002 | TsCarStatus        |            | NULL     | 0            | 车体状态
         0x8003 | TsSensorInfo       |            | NULL     | 0            | 传感器状态
         0x8004 | TsBatteryInfo      |            | NULL     | 0            | 电池状态
         0x8005 | TsRobotThermal     |            | NULL     | 0            | 热成像最高温
         0x8006 | TsRobotRunningLog  |            | NULL     | 0            | 机器人运行日志
         0x8007 | TsRobotArmStatus   |            | NULL     | 0            | 机械臂状态
         0x8008 | TsTourStatus       |            | NULL     | 0            | 机器人巡检状态
         0x8009 | TsRobotPtzStatus   |            | NULL     | 0            | 机器人云台状态
         0x800A | TsRobotMediaStatus |            | NULL     | 0            | 机器人实时流状态
         0x800B | TsRobotMediaStatus |            | NULL     | 0            | 机器人录像状态
         0x800C | TsTourStatus       |            | NULL     | 0            | 巡检站点实时报告
         0x8200 | TsRoadbase         |            | NULL     | 0            | 路基设备状态
         0x8201 | TsLevelSensorStatus|            | NULL     | 0            | 液位传感器状态
         0x8300 | TsAlarmInfo        |            | NULL     | 0            | 报警状态
         0x8400 | TeBatteryStatus    |            | NULL     | 0            | 充电电池信息
*/
USR_C_API void USR_SetCallbackHandleMessage(ulong usrHandle, funcCallbackHandleMessage cbFunc, ulong dwUser);

/**
* @brief  打开 SDK
* @param  usrHandle [in] SDK 句柄
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_Open(ulong usrHandle);

/**
* @brief 关闭 SDK
* @param usrHandle [in] SDK 句柄
*/
USR_C_API void USR_Close(ulong usrHandle);

/**
* @brief  添加角色
* @param  usrHandle [in] SDK 句柄
* @param  roleInfo  [in] 新增角色信息，不设置 roleID
* @param  roleID   [out] 服务器返回的新增角色的ID
* @return 0 表示操作成功，负值表示失败
* @note   角色ID由服务器生成，不可修改
*/
USR_C_API int USR_AddRoleInfo(ulong usrHandle, const TsRoleInfo* roleInfo, uint* roleID);
/**
* @brief  指定ID获取角色信息
* @param  usrHandle [in] SDK 句柄
* @param  roleID    [in] 角色ID
* @param  roleInfo [out] 角色信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetRoleInfo(ulong usrHandle, uint roleID, TsRoleInfo* roleInfo);
/**
* @brief  获取角色列表信息
* @param  usrHandle    [in] SDK 句柄
* @param  queryPos     [in] 查询起始位置
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_GetRoleInfoList(ulong usrHandle, ushort queryPos, TsRoleInfoQueryResult* queryResult);
/**
* @brief  修改角色信息
* @param  usrHandle [in] SDK 句柄
* @param  roleInfo  [in] 修改的角色信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_SetRoleInfo(ulong usrHandle, const TsRoleInfo* roleInfo);
/**
* @brief  删除角色信息
* @param  usrHandle [in] SDK 句柄
* @param  roleID    [in] 角色ID
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_DeleteRoleInfo(ulong usrHandle, uint roleID);

/**
* @brief  设置角色权限
* @param  usrHandle     [in] SDK 句柄
* @param  rolePrivilege [in] 角色权限
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_SetRolePrivilege(ulong usrHandle, const TsRolePrivilege* rolePrivilege);
/**
* @brief  获取角色权限
* @param  usrHandle      [in] SDK 句柄
* @param  roleID         [in] 角色ID
* @param  rolePrivilege [out] 角色权限
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetRolePrivilege(ulong usrHandle, uint roleID, TsRolePrivilege* rolePrivilege);

/**
* @brief  检测用户是否存在
* @param  usrHandle    [in] SDK 句柄
* @param  userID       [in] 用户ID
* @param  existedFlag [out] 用户是否存在的标记
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_IsUserExisted(ulong usrHandle, const char* userID, uchar* existedFlag);
/**
* @brief  新增用户
* @param  usrHandle [in] SDK 句柄
* @param  userInfo  [in] 新增用户信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_AddUserInfo(ulong usrHandle, const TsUserInfo* userInfo);
/**
* @brief  获取用户信息
* @param  usrHandle [in] SDK 句柄
* @param  userID    [in] 用户账号ID
* @param  userInfo [out] 用户信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetUserInfo(ulong usrHandle, const char* userID, TsUserInfo* userInfo);
/**
* @brief  获取用户列表
* @param  usrHandle    [in] SDK 句柄
* @param  queryPos     [in] 查询起始位置
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_GetUserInfoList(ulong usrHandle, ushort queryPos, TsUserInfoQueryResult* queryResult);
/**
* @brief  设置用户信息
* @param  usrHandle [in] SDK 句柄
* @param  userInfo  [in] 用户信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_SetUserInfo(ulong usrHandle, const TsUserInfo* userInfo);
/**
* @brief  删除用户信息
* @param  usrHandle [in] SDK 句柄
* @param  userID    [in] 用户账号ID
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_DeleteUserInfo(ulong usrHandle, const char* userID);

/**
* @brief  获取服务器的版本号
* @param  usrHandle   [in] SDK 句柄
* @param  unsVersion [out] 服务器版本号存放缓存
* @param  size        [in] 缓存大小
* @return 0 表示操作成功，负值表示失败
* @note   建议缓存大小 > 32 字节
*/
USR_C_API int USR_GetVersion(ulong usrHandle, char* unsVersion, int size);

/**
* @brief  查询机器人列表
* @param  usrHandle    [in] SDK 句柄
* @param  queryPos     [in] 查询起始位置
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_GetRobotInfoList(ulong usrHandle, unsigned short queryPos, TsRobotInfoQueryResult* queryResult);
/**
* @brief  查询机器人信息
* @param  usrHandle   [in] SDK 句柄
* @param  robotID     [in] 机器人ID
* @param  pRobotInfo [out] 机器人信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetRobotInfo(ulong usrHandle, const char* robotID, TsRobotInfo* pRobotInfo);
/**
* @brief  查询机器人状态
* @param  usrHandle    [in] SDK 句柄
* @param  queryPos     [in] 查询起始位置
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_GetRobotStatus(ulong usrHandle, unsigned short queryPos, TsRobotStatusQueryResult* queryResult);
/**
* @brief  查询指定机器人状态
* @param  usrHandle     [in] SDK 句柄
* @param  robotID       [in] 机器人ID
* @param  pRobotStatus [out] 机器人状态
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetRobotStatusByID(ulong usrHandle, const char* robotID, TsRobotStatus* pRobotStatus);
/**
* @brief  查询指定机器人状态
* @param  usrHandle     [in] SDK 句柄
* @param  robotID       [in] 机器人ID
* @param  pRobotStatus [out] 机器人状态
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetRobotMediaStatus(ulong usrHandle, const char* robotID, TsRobotMediaStatus* mediaStatus);

/**
* @brief  查询机器人媒体通道概要
* @param  usrHandle     [in] SDK 句柄
* @param  robotID       [in] 机器人ID
* @param  pSummaryInfo [out] 机器人媒体通道概要信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetMediaChannelSummaryInfo(ulong usrHandle, const char* robotID, TsMediaSummaryInfo* pSummaryInfo);

/**
* @brief  查询机器人媒体通道概要
* @param  usrHandle     [in]  SDK 句柄
* @param  robotID       [in]  机器人ID
* @param  channelID     [in]  通道ID
* @param  protocol      [in]  传输协议，0 表示http/hls  1 rtmp
* @param  url           [out] Url存放缓存
* @param  size          [in]  Url存放缓存的大小
int size
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetLiveMediaUrl(ulong usrHandle, const char* robotID, int channelID, int protocol, char* url, int size);

/**
* @brief  获取机器人的版本号
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @param  version  [out] 机器人版本号接收缓存
* @param  size      [in] 接收缓存大小
* @return 0 表示操作成功，负值表示失败
* @note   建议接收缓存 > 32 字节
*/
USR_C_API int USR_GetRobotVersion(ulong usrHandle, const char* robotID, char* version, int size);
/**
* @brief  设置机器人名称
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @param  name      [in] 机器人名称，最长 30 个字节
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_SetRobotName(ulong usrHandle, const char* robotID, const char* name);

/**
* @brief  删除机器人
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @return 0 表示操作成功，负值表示失败
* @note   只能删除离线的机器人
*/
USR_C_API int USR_DelRobot(ulong usrHandle, const char* robotID);

/**
* @brief  获取服务器日期时间
* @param  usrHandle [in] SDK 句柄
* @param  seconds  [out] 服务器当前时间，从1970年1月1日到当前时间的秒数
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetUnsDateTime(ulong usrHandle, unsigned int* seconds);

/**
* @brief  设置录像策略
* @param  usrHandle    [in] SDK 句柄
* @param  recordPolicy [in] 录像策略
* @return 0 表示操作成功，负值表示失败
* @note   机器人上线后默认始终录像
*/
USR_C_API int USR_SetRecordPolicy(ulong usrHandle, const TsRecordPolicy* recordPolicy);
/**
* @brief  获取录像策略
* @param  usrHandle     [in] SDK 句柄
* @param  robotID       [in] 机器人ID
* @param  recordPolicy [out] 录像策略
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetRecordPolicy(ulong usrHandle, const char* robotID, TsRecordPolicy* recordPolicy);

/**
* @brief  获取录像状态
* @param  usrHandle     [in] SDK 句柄
* @param  robotID       [in] 机器人ID
* @param  recordStatus [out] 录像策略
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetRecordStatus(ulong usrHandle, const char* robotID, TsRobotMediaStatus* recordStatus);

/**
* @brief  获取录像过期时间
* @param  usrHandle   [in] SDK 句柄
* @param  expireTime [out] 录像过期时间，小时
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetRecordExpireTime(ulong usrHandle, uint* expireTime);
/**
* @brief  设置录像过期时间
* @param  usrHandle  [in] SDK 句柄
* @param  expireTime [in] 录像过期时间，小时
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_SetRecordExpireTime(ulong usrHandle, uint expireTime);

/**
* @brief  获取录像机器人信息
* @param  usrHandle    [in] SDK 句柄
* @param  queryPos     [in] 查询起始位置
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_GetRecordRobotInfo(ulong usrHandle, unsigned short queryPos, TsRobotInfoQueryResult* queryResult);
/**
* @brief  获取录像机器人媒体通道概要信息
* @param  usrHandle     [in] SDK 句柄
* @param  robotID       [in] 机器人ID
* @param  pSummaryInfo [out] 机器人媒体通道概要信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetRecordChannelSummaryInfo(ulong usrHandle, const char* robotID, TsMediaSummaryInfo* pSummaryInfo);
/**
* @brief  获取录像机器人录像日历
* @param  usrHandle        [in] SDK 句柄
* @param  robotID          [in] 机器人ID
* @param  yearMonth        [in] 查询的年月，如201808
* @param  recordCanlendar [out] 录像日历
* @return 0 表示操作成功，负值表示失败
* @note   recordCanlendar 没个位对应一天，最低位对应 1 号，当前位为 1 表示有录像，0 表示无录像
*/
USR_C_API int USR_GetRecordCalendar(ulong usrHandle, const char* robotID, unsigned int yearMonth, unsigned int* recordCanlendar);

/**
* @brief  查询录像详细时间段
* @param  usrHandle      [in] SDK 句柄
* @param  queryCondition [in] 查询条件
* @param  queryResult    [in] 查询结果
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_QueryStorage(ulong usrHandle, const TsStorageQueryCondition* queryCondition, TsStorageQueryResult* queryResult);

/**
* @brief  查询报警日志
* @param  usrHandle      [in] SDK 句柄
* @param  queryCondition [in] 查询条件
* @param  queryResult    [in] 查询结果
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_QueryAlarmLog(ulong usrHandle, const TsAlarmLogQueryCondition* queryCondition, TsAlarmLogQueryResult* queryResult);

/**
* @brief  查询报警统计数据
* @param  usrHandle      [in] SDK 句柄
* @param  queryCondition [in] 查询条件
* @param  queryResult    [in] 查询结果
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_QueryAlarmSummary(ulong usrHandle, const TsAlarmLogQueryCondition* queryCondition, TsAlarmSummaryQueryResult* queryResult);

/**
* @brief  机器人运动控制
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @param  speed     [in] 机器人运行速度
* @return 0 表示操作成功，负值表示失败
* @note   速度值的意义
          = 0  停止
          > 0  前进
          < 0  后退
*/
USR_C_API int USR_CtrlRobotMotion(ulong usrHandle, const char* robotID, short speed);

/**
* @brief  机器人压力轮控制
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @param  pressure  [in] 压力值,取值[0,100]
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_SetRobotPressure(ulong usrHandle, const char* robotID, ushort pressure);

/**
* @brief  查询机器人灯光状态
* @param  usrHandle   [in] SDK 句柄
* @param  robotID     [in] 机器人ID
* @param  lampStatus [out] 灯光状态
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetRobotLamp(ulong usrHandle, const char* robotID, TsRobotLampStatus* lampStatus);
/**
* @brief 机器人灯光控制
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @param  lampID    [in] 灯光编号
* @param  lamp      [in] 灯光亮度
* @return 0 表示操作成功，负值表示失败
* @note   lamp为0表示关闭，取值越大，灯光越亮
*/
USR_C_API int USR_SetRobotLamp(ulong usrHandle, const char* robotID, ushort lampID, unsigned char lamp);

/**
* @brief  查询机器人避障状态
* @param  usrHandle      [in] SDK 句柄
* @param  robotID        [in] 机器人ID
* @param  avoidObstacle [out] 避障状态
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetRobotAvoidObstacle(ulong usrHandle, const char* robotID, ushort* avoidObstacle);
/**
* @brief  机器人避障控制
* @param  usrHandle     [in] SDK 句柄
* @param  robotID       [in] 机器人ID
* @param  avoidObstacle [in] 避障开关
* @return 0 表示操作成功，负值表示失败
* @note   avoidObstacle为 0 表示关闭，1 表示打开
*/
USR_C_API int USR_SetRobotAvoidObstacle(ulong usrHandle, const char* robotID, ushort avoidObstacle);

/**
* @brief 机器人巡检参数获取/设置，旧版本
* @note 已废弃
*/
USR_C_API int USR_SetRobotTour(ulong usrHandle, const TsRobotTour* robotTour);
USR_C_API int USR_GetRobotTour(ulong usrHandle, const char* robotID, TsRobotTour* robotTour);

/**
* @brief  机器人驻车控制
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @param  parking   [in] 驻车控制标记
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_RobotParking(ulong usrHandle, const char* robotID, unsigned char parking);

/**
* @brief  机器人巡检控制
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @param  action   [in] 巡检控制标记  TeRobotTourCtrl
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_RobotTourCtr(ulong usrHandle, const char* robotID, unsigned char action);

/**
* @brief  机器人急停控制
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_RobotScram(ulong usrHandle, const char* robotID);

/**
* @brief  机器人清错
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_RobotClear(ulong usrHandle, const char* robotID);

/**
* @brief  机器人充电控制
* @param  usrHandle  [in] SDK 句柄
* @param  chargeCtrl [in] 充电控制参数
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_RobotCharge(ulong usrHandle, const TsRobotChargeCtrl* chargeCtrl);

/**
* @brief  机器人位置校正
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @param  location  [in] 校正的位置
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_RobotReviseLocation(ulong usrHandle, const char* robotID, int location);

/**
* @brief  机器人自动巡检
* @param  usrHandle [in] SDK 句柄
* @param  autoTour  [in] 自动巡检参数
* @return 0 表示操作成功，负值表示失败
* @note   接口已废弃
*/
USR_C_API int USR_RobotAutoTour(ulong usrHandle, const TsRobotAutoTour* autoTour);

/**
* @brief  机器人云台控制
* @param  usrHandle [in] SDK 句柄
* @param  ptzCtrl   [in] 云台控制参数
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_RobotPtzCtrl(ulong usrHandle, const TsRobotPtzCtrl* ptzCtrl);

/**
* @brief  机器人关机
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_RobotShutdown(ulong usrHandle, const char* robotID);

/**
* @brief  机器人重启
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_RobotRestart(ulong usrHandle, const char* robotID);

/**
* @brief  机器人机械臂控制
* @param  usrHandle [in] SDK 句柄
* @param  armCtrl   [in] 机械臂控制参数
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_RobotArmCtrl(ulong usrHandle, const TsRobotArmCtrl* armCtrl);

/**
* @brief  机器人返航
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_RobotBackhome(ulong usrHandle, const char* robotID);

/**
* @brief  机器人一键定位
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @param  location  [in] 定位位置
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_RobotGotoLocation(ulong usrHandle, const char* robotID, int location);

/**
* @brief  手动巡检
* @param  usrHandle [in] SDK 句柄
* @param  robotID   [in] 机器人ID
* @param  action    [in] 巡检动作
* @return 0 表示操作成功，负值表示失败
* @note   巡检动作值的意义
          0    停止手动巡检
          1    开始手动巡检
          2    气体传感器采集
          3    抓拍
          4    热成像温度采集
*/
USR_C_API int USR_RobotManualTour(ulong usrHandle, const char* robotID, ushort action);

/**
* @brief  获取报警策略
* @param  usrHandle    [in] SDK 句柄
* @param  robotID      [in] 机器人ID
* @param  alarmPolicy [out] 报警策略
* @return 0 表示操作成功，负值表示失败
* @note   robotID 为 "" 时，获取服务器上通用报警配置
          指定机器人时，获取机器人的报警配置
*/
USR_C_API int USR_GetAlarmPolicy(ulong usrHandle, const char* robotID, TsAlarmPolicy* alarmPolicy);

/**
* @brief  设置报警策略
* @param  usrHandle   [in] SDK 句柄
* @param  alarmPolicy [in] 报警策略
* @return 0 表示操作成功，负值表示失败
* @note   robotID 为 "" 时，设置服务器上通用报警配置
          指定机器人时，获取机器人的报警配置
*/
USR_C_API int USR_SetAlarmPolicy(ulong usrHandle, const TsAlarmPolicy* alarmPolicy);

/**
* @brief  获取被检测设备报警策略
* @param  usrHandle    [in] SDK 句柄
* @param  alarmPolicy [out] 报警策略
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetMonitoredDvsAlarmPolicy(ulong usrHandle, TsAlarmPolicy* alarmPolicy);

/**
* @brief  设置被检测设备报警策略
* @param  usrHandle   [in] SDK 句柄
* @param  alarmPolicy [in] 报警策略
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_SetMonitoredDvsAlarmPolicy(ulong usrHandle, const TsAlarmPolicy* alarmPolicy);

/**
* @brief  新增管廊
* @param  usrHandle   [in] SDK 句柄
* @param  pipeGallery [in] 管廊信息，不设置 galleryID
* @param  galleryID   [out] 管廊ID，服务器返回的新增管廊的ID
* @return 0 表示操作成功，负值表示失败
* @note   管廊ID由服务器生成，不可修改
*/
USR_C_API int USR_AddPipeGallery(ulong usrHandle, const TsPipeGallery* pipeGallery, unsigned short* galleryID);
/**
* @brief  获取管廊信息
* @param  usrHandle    [in] SDK 句柄
* @param  galleryID    [in] 管廊ID
* @param  pipeGallery [out] 管廊信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetPipeGallery(ulong usrHandle, unsigned short galleryID, TsPipeGallery* pipeGallery);
/**
* @brief  获取管廊列表
* @param  usrHandle    [in] SDK 句柄
* @param  queryPos     [in] 查询起始位置
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_GetPipeGalleryList(ulong usrHandle, unsigned short queryPos, TsPipeGalleryQueryResult* queryResult);
/**
* @brief  设置管廊信息
* @param  usrHandle   [in] SDK 句柄
* @param  pipeGallery [in] 管廊信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_SetPipeGallery(ulong usrHandle, const TsPipeGallery* pipeGallery);
/**
* @brief  删除管廊信息
* @param  usrHandle [in] SDK 句柄
* @param  galleryID [in] 管廊ID
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_DelPipeGallery(ulong usrHandle, unsigned short galleryID);

/**
* @brief  新增巡检站点
* @param  usrHandle   [in] SDK 句柄
* @param  tourStation [in] 站点信息，不设置 stationID
* @param  stationID  [out] 服务器返回的新增站点的ID
* @return 0 表示操作成功，负值表示失败
* @note   站点 ID 由服务器生成，不可修改
*/
USR_C_API int USR_AddTourStation(ulong usrHandle, const TsTourStation* tourStation, unsigned short* stationID);
/**
* @brief  获取站点信息
* @param  usrHandle    [in] SDK 句柄
* @param  stationID    [in] 站点ID
* @param  tourStation [out] 站点信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetTourStation(ulong usrHandle, unsigned short stationID, TsTourStation* tourStation);
/**
* @brief  获取巡检站点列表
* @param  usrHandle    [in] SDK 句柄
* @param  arrID        [in] 站点 ID 列表，超过 10 个时，分页查询
* @param  num          [in] arrID 中元素个数
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetSelectedTourStation(ulong usrHandle, unsigned short* arrID, unsigned short num, TsTourStationQueryResult* queryResult);
/**
* @brief  查询巡检站点列表
* @param  usrHandle    [in] SDK 句柄
* @param  queryPos     [in] 查询起始位置
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_GetTourStationList(ulong usrHandle, unsigned short queryPos, TsTourStationQueryResult* queryResult);
/**
* @brief  查询管廊内的站点列表
* @param  usrHandle    [in] SDK 句柄
* @param  galleryID    [in] 管廊ID
* @param  queryPos     [in] 查询起始位置
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_GetTourStationListByPipeGallery(ulong usrHandle, unsigned short galleryID, unsigned short queryPos, TsTourStationQueryResult* queryResult);
/**
* @brief 设置站点信息
* @param  usrHandle   [in] SDK 句柄
* @param  tourStation [in] 站点信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_SetTourStation(ulong usrHandle, const TsTourStation* tourStation);
/**
* @brief  删除站点
* @param  usrHandle [in] SDK 句柄
* @param  stationID [in] 站点ID
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_DelTourStation(ulong usrHandle, unsigned short stationID);

/**
* @brief 新增巡检线路
* @param  usrHandle [in] SDK 句柄
* @param  tourLine  [in] 线路信息，不设置 lineID
* @param  lineID   [out] 服务器返回的新增线路的ID
* @return 0 表示操作成功，负值表示失败
* @note   线路 ID 由服务器生成，不可修改
*/
USR_C_API int USR_AddTourLine(ulong usrHandle, const TsTourLine* tourLine, unsigned short* lineID);
/**
* @brief  获取线路信息
* @param  usrHandle [in] SDK 句柄
* @param  lineID    [in] 线路ID
* @param  tourLine [out] 线路信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetTourLine(ulong usrHandle, unsigned short lineID, TsTourLine* tourLine);
/**
* @brief  获取线路列表
* @param  usrHandle    [in] SDK 句柄
* @param  queryPos     [in] 查询起始位置
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_GetTourLineList(ulong usrHandle, unsigned short queryPos, TsTourLineQueryResult* queryResult);
/**
* @brief  设置线路信息
* @param  usrHandle [in] SDK 句柄
* @param  tourLine  [in] 线路信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_SetTourLine(ulong usrHandle, const TsTourLine* tourLine);
/**
* @brief  删除线路信息
* @param  usrHandle [in] SDK 句柄
* @param  lineID    [in] 线路ID
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_DelTourLine(ulong usrHandle, unsigned short lineID);

/**
* @brief 新增巡检任务
* @param  usrHandle [in] SDK 句柄
* @param  tourTask  [in] 任务详情，不设置taskID
* @param  taskID   [out] 服务器返回的新增任务ID
* @return 0 表示操作成功，负值表示失败
* @note   任务 ID 由服务器生成，不可修改
*/
USR_C_API int USR_AddTourTask(ulong usrHandle, const TsTourTask* tourTask, unsigned short* taskID);
/**
* @brief  获取任务信息
* @param  usrHandle [in] SDK 句柄
* @param  taskID    [in] 任务ID
* @param  tourTask [out] 任务信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_GetTourTask(ulong usrHandle, unsigned short taskID, TsTourTask* tourTask);
/**
* @brief  获取任务列表
* @param  usrHandle    [in] SDK 句柄
* @param  queryPos     [in] 查询起始位置
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_GetTourTaskList(ulong usrHandle, unsigned short queryPos, TsTourTaskQueryResult* queryResult);
/**
* @brief  设置巡检任务
* @param  usrHandle [in] SDK 句柄
* @param  tourTask  [in] 任务信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_SetTourTask(ulong usrHandle, const TsTourTask* tourTask);
/**
* @brief  删除任务
* @param  usrHandle [in] SDK 句柄
* @param  taskID    [in] 任务ID
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_DelTourTask(ulong usrHandle, unsigned short taskID);

/**
* @brief  查询巡检报告统计
* @param  usrHandle      [in] SDK 句柄
* @param  queryCondition [in] 查询条件
* @param  queryResult   [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_QuerySummaryTourStatus(ulong usrHandle, const TsTourReportQueryCondition* queryCondition, TsSummaryTourReportQueryResult* queryResult);

/**
* @brief  查询巡检报告
* @param  usrHandle      [in] SDK 句柄
* @param  queryCondition [in] 查询条件
* @param  queryResult   [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_QueryTourStatus(ulong usrHandle, const TsTourReportQueryCondition* queryCondition, TsTourReportQueryResult* queryResult);

/**
* @brief  订阅实时站点巡检结果
* @param  usrHandle    [in] SDK 句柄
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_SubscribeRealTimeTourStation(ulong usrHandle);

/**
* @brief  下载巡检报告
* @param  usrHandle    [in] SDK 句柄
* @param  reportFile   [in] 要下载的报告文件名
* @param  savePath     [in] 报告文件存储路径，不含文件名
* @param  getImage     [in] 是否下载图片
* @param  cbFun        [in] 下载状态回调函数
* @param  dwUser       [in] 用户数据
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_DownloadTourReport(ulong usrHandle, const char* reportFile, const char* savePath, char getImage, funcCallbackFileTransfer cbFun, ulong dwUser);


/**
* @brief  路基设备控制
* @param  usrHandle    [in] SDK 句柄
* @param  s2eID        [in] 路基转换器ID
* @param  roadbaseID   [in] 路基设备ID
* @param  roadbaseType [in] 路基设备类型，见 TeRoadbaseType
* @param  action       [in] 控制指令，见 TeRoadbaseAction
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_RoadbaseCtrl(ulong usrHandle, ushort s2eID, uchar roadbaseID, ushort roadbaseType, ushort action, int param);

/**
* @brief  新增路基转换器
* @param  usrHandle   [in] SDK 句柄
* @param  roadbaseS2E [in] 路基转换器信息，不设置 s2eID
* @param  s2eID      [out] 服务器返回的新增路基转换器的ID
* @return 0 表示操作成功，负值表示失败
* @note   转换器 ID 由服务器生成，不可修改
*/
USR_C_API int USR_AddRoadbaseS2E(ulong usrHandle, const TsRoadbaseS2E* roadbaseS2E, ushort* s2eID);
/**
* @brief  获取路基转换器列表
* @param  usrHandle    [in] SDK 句柄
* @param  queryPos     [in] 查询起始位置
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_GetRoadbaseS2EList(ulong usrHandle, ushort queryPos, TsRoadbaseS2EQueryResult* queryResult);
/**
* @brief  查询管廊内的路基转换器列表
* @param  usrHandle    [in] SDK 句柄
* @param  galleryID    [in] 管廊ID
* @param  queryPos     [in] 查询起始位置
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_GetRoadbaseS2EByGallery(ulong usrHandle, ushort galleryID, ushort queryPos, TsRoadbaseS2EQueryResult* queryResult);
/**
* @brief  设置路基转换器信息
* @param  usrHandle   [in] SDK 句柄
* @param  roadbaseS2E [in] 路基转换器信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_SetRoadbaseS2E(ulong usrHandle, const TsRoadbaseS2E* roadbaseS2E);
/**
* @brief  删除路基转换器信息
* @param  usrHandle [in] SDK 句柄
* @param  s2eID     [in] 路基转换器
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_DeleteRoadbaseS2E(ulong usrHandle, ushort s2eID);

/**
* @brief  新增/设置路基设备
* @param  usrHandle [in] SDK 句柄
* @param  roadbase  [in] 路基设备信息
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_SetRoadbase(ulong usrHandle, const TsRoadbase* roadbase);

/**
* @brief  查询路基设备列表
* @param  usrHandle    [in] SDK 句柄
* @param  queryPos     [in] 查询起始位置
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_GetRoadbaseList(ulong usrHandle, ushort queryPos, TsRoadbaseQueryResult* queryResult);

/**
* @brief  查询管廊内的路基设备
* @param  usrHandle    [in] SDK 句柄
* @param  galleryID    [in] 管廊ID
* @param  queryPos     [in] 查询起始位置
* @param  queryResult [out] 查询结果
* @return 0 表示操作成功，负值表示失败
* @note   该接口为分页查询
*/
USR_C_API int USR_GetRoadbaseByGallery(ulong usrHandle, ushort galleryID, ushort queryPos, TsRoadbaseQueryResult* queryResult);

/**
* @brief  删除路基设备
* @param  usrHandle  [in] SDK 句柄
* @param  s2eID      [in] 路基转换器ID
* @param  roadbaseID [in] 路基设备ID
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_DeleteRoadbase(ulong usrHandle, ushort s2eID, ushort roadbaseID);

/**
* @brief  获取分析模块的状态
* @details Ivas 是 intelligent video analytics service 的简写
* @param  usrHandle [in] SDK句柄
* @param  status   [out] 模块状态

* @return 0 表示操作成功，负值表示失败
* @note   分析模块状态定义
*         状态值 | 意义
*         ------ |-------
*         0      | 未连接
*         1      | 学习中
*         2      | 就绪
*         3      | 异常
*/
USR_C_API int USR_IvasGetStatus(ulong usrHandle, int* status);
/**
* @brief  添加样本
* @param  usrHandle [in] SDK句柄
* @param  imageFile [in] 样本图片路径
* @param  level     [in] 样本级别
* @return 0 表示操作成功，负值表示失败
* @note   样本状态级别
*         样本级别          | 描述
*         -----------------|------
*         level < 60       | 不正常
*         60 <= level < 80 | 稍不正常
*         80 <= level      | 正常
*/
USR_C_API int USR_IvasAddSample(ulong usrHandle, const char* imageFile, int level);
/**
* @brief 清空样本
* @param usrHandle [in] SDK句柄
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_IvasClearSamples(ulong usrHandle);
/**
* @brief 重新学习
* @param usrHandle [in] SDK句柄
* @return 0 表示操作成功，负值表示失败
*/
USR_C_API int USR_IvasRelearn(ulong usrHandle);
/**
* @brief  测试分析
* @param  usrHandle [in] SDK句柄
* @param  imageFile [in] 图片路径
* @param  level     [out] 图片级别（分析结果）
* @return 0 表示操作成功，负值表示失败
* @note   图像级别
*         图像级别          | 描述
*         -----------------|------
*         level < 60       | 不正常
*         60 <= level < 80 | 稍不正常
*         80 <= level      | 正常
*/
USR_C_API int USR_IvasAnalyze(ulong usrHandle, const char* imageFile, int* level);
/**
* @brief  查询机器人上下线统计
* @param  usrHandle [in] SDK句柄
* @param  TsRobotOnlineQueryCondition [in]查询条件
* @param  queryCondition     [out] 查询结果
*/
USR_C_API int USR_Get_RobotOnlineTimeCount(ulong usrHandle, const TsRobotOnlineQueryCondition* queryCondition, TsRobotOnlineCountQueryResult& queryResult);


/**
* @brief  查询操作记录
* @param  usrHandle [in] SDK句柄
* @param  TsRobotOnlineQueryCondition [in]查询条件
* @param  TsOperationRecordQueryResult     [out] 查询结果
*/
USR_C_API int USR_Get_OperationRecord(ulong usrHandle, const TsOperationRecordQueryCondition* queryCondition, TsOperationRecordQueryResult& queryResult);

/**
* @brief  查询传感器数据记录
* @param  usrHandle [in] SDK句柄
* @param  TsCarStatusQueryCondition [in]查询条件
* @param  TsCarStatusRecordQueryResult     [out] 查询结果
*/
USR_C_API int USR_Get_SensorRecord(ulong usrHandle, const TsCarStatusQueryCondition* queryCondition, TsCarStatusRecordQueryResult& queryResult);

/**
* @brief  查询传感器数据记录统计
* @param  usrHandle [in] SDK句柄
* @param  TsCarStatusQueryCondition [in]查询条件
* @param  TsCarStatusRecordQueryResult     [out] 查询结果
*/
USR_C_API int USR_Get_SensorRecordSummary(ulong usrHandle, const TsCarStatusQueryCondition* queryCondition, TsCarStatusRecordQueryResult& queryResult);


/**
* @brief  查询传感器数据记录
* @param  usrHandle [in] SDK句柄
* @param  TsMonitoredDvsRecrdQueryCondition [in]查询条件
* @param  TsMonitoredDvsRecordQueryResult     [out] 查询结果
*/
USR_C_API int USR_Get_MonitoredDvsRecord(ulong usrHandle, const TsMonitoredDvsRecrdQueryCondition* queryCondition, TsMonitoredDvsRecordQueryResult& queryResult);


/**
* @brief  查询传感器数据记录
* @param  usrHandle [in] SDK句柄
* @param  TsMonitoredDvsRecrdQueryCondition [in]查询条件
* @param  TsMonitoredDvsRecordQueryResult     [out] 查询结果
*/
USR_C_API int USR_Get_MonitoredDvsRecordSummary(ulong usrHandle, const TsMonitoredDvsRecrdQueryCondition* queryCondition, TsMonitoredDvsRecordQueryResult& queryResult);


/**
* @brief  查询机器人位置记录
* @param  usrHandle [in] SDK句柄
* @param  TsMonitoredDvsRecrdQueryCondition [in]查询条件
* @param  TsMonitoredDvsRecordQueryResult     [out] 查询结果
*/
USR_C_API int USR_Get_LocationRecord(ulong usrHandle, const TsCarStatusQueryCondition* queryCondition, TsCarStatusRecordQueryResult& queryResult);


/**
* @brief  云台3d定位
* @param  usrHandle         [in] SDK句柄
* @param  robotID           [in]机器人ID
* @param  ptz3DParam        [in] 云台位置信息
*/
USR_C_API int USR_PtzThreeDimensionalPos(ulong usrHandle, const TsPtz3DParam* ptz3DParam);


/**
* @brief  设置语言
* @param  usrHandle [in] SDK句柄
* @param  languageType [in]语言类型  不调用该函数 ,默认是中文
*/
int USR_SetLanguage(ulong usrHandle, const int languegeType);

#endif //_USR_SYSTEM_SDK_H_