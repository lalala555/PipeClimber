#ifndef _THIRD_DEVICE_TEST_TOOL_H_
#define _THIRD_DEVICE_TEST_TOOL_H_

#ifndef USR_C_API
    #define USR_C_API  extern "C" __declspec(dllexport)
#endif

/**
* @brief  设置设备日期时间
* @param  dvsIP   [in] 设备IP
* @param  seconds [in] 设置的时间值，从1970年1月1日开始的秒
* @return 设置结果，0 表示成功，其他表示失败
* @note   该接口通过Onvif协议修改IPC时间
*/
USR_C_API int TDTT_SetDateAndTime(const char* dvsIP, const char* user, const char* pwd, unsigned int seconds);

enum PtzCtrlType
{
    PTZ_CTRL_485 = 0,		//通过 485 控制云台
    CTRL_SUNELL,		    //通过 sdk 控制云台
    CTRL_ONVIF = 3,         //通过 Onvif 控制云台
};
/**
* @brief  打开控制句柄
* @param  ptzCtrlType [in] 云台控制类型，见PtzCtrlType
* @param  dvsIP       [in] 控制地址，当ptzCtrlType为485时填转换器IP，否则填sdk对应设备的IP
* @param  port        [in] 控制端口，当ptzCtrlType为485时填转换器Port，否则填sdk对应设备的Port
* @param  addr485     [in] 485串口地址，当ptzCtrlType为485时有效
* @param  user		  [in] 用户名，当ptzCtrlType为sdk时有效
* @param  pwd		  [in] 密码，当ptzCtrlType为sdk时有效
* @return 控制句柄，0 表示失败
* @note   程序退出时必须调用TDTT_Close释放资源，否则将导致内存泄漏
*/
USR_C_API unsigned int TDTT_Open(int ptzCtrlType, const char* dvsIP, int port, int addr485, const char* user, const char* pwd);

/**
* @brief  关闭云台控制
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API void TDTT_Close(unsigned int handle);

/**
* @brief  设置消息上报频率
* @param  handle [in] TDTT_Open返回的控制句柄
* @param  msec [in] 消息上报频率，默认1000，单位：毫秒
*/
USR_C_API int TDTT_SetMessageFrequency(unsigned int handle, int msec);

/**
* @brief  关闭云台控制
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_PtzStop(unsigned int handle);

/**
* @brief  镜头近焦控制
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_FocusNear(unsigned int handle);
/**
* @brief  镜头远焦控制
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_FocusFar(unsigned int handle);
/**
* @brief  镜头自动聚焦
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_FocusAuto(unsigned int handle);

/**
* @brief  镜头拉近
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_ZoomIn(unsigned int handle);
/**
* @brief  镜头拉远
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_ZoomOut(unsigned int handle);

/**
* @brief  云台角度回调接口定义
* @param  horizontal [in] 水平角度
* @param  vertical   [in] 垂直角度
* @param  dwUser     [in] 回调用户数据
*/
typedef void (__stdcall* funcCallbackPtzPos)(int horizontal, int vertical, int zoom, unsigned long dwUser);

/**
* @brief  设置云台角度回调接口
* @param  handle [in] TDTT_Open返回的控制句柄
* @param  func   [in] 云台角度回调接口
* @param  dwUser [in] 回调用户数据
*/
USR_C_API int TDTT_SetPtzPosCallback(unsigned int handle, funcCallbackPtzPos func, unsigned long dwUser);
/**
* @brief  云台左转
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_PtzTurnLeft(unsigned int handle);
/**
* @brief  云台右转
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_PtzTurnRight(unsigned int handle);
/**
* @brief  云台上转
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_PtzTurnUp(unsigned int handle);
/**
* @brief  云台下转
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_PtzTurnDown(unsigned int handle);
/**
* @brief  云台复位
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_PtzReset(unsigned int handle);
/**
* @brief  设置云台转动角度
* @param  handle [in] TDTT_Open返回的控制句柄
* @param  horizontal [in] 水平角度
* @param  vertical   [in] 垂直角度
* @param  zoom       [in] 设置的变倍值
* @return 0 表示成功，其他表示失败
*/
USR_C_API int TDTT_SetPtz(unsigned int handle, int horizontal, int vertical, int zoom);

/**
* @brief  打开雨刷
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_PtzRunBrush(unsigned int handle);
/**
* @brief  关闭雨刷
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_PtzStopBrush(unsigned int handle);
/**
* @brief  开灯
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_PtzOpenLight(unsigned int handle);
/**
* @brief  关灯
* @param  handle [in] TDTT_Open返回的控制句柄
*/
USR_C_API int TDTT_PtzCloseLight(unsigned int handle);
/**
* @brief  调用预置位
* @param  handle [in] TDTT_Open返回的控制句柄
* @param  presetID [in] 预置位编号
*/
USR_C_API int TDTT_PtzGotoPreset(unsigned int handle, unsigned int presetID);

/**
* @brief  热成像最高温回调接口定义
* @param  thermal [in] 热成像最高温
* @param  dwUser  [in] 回调用户数据
*/
typedef void(__stdcall* funcCallbackThermalTemperature)(int thermal, unsigned long dwUser);

/**
* @brief  设置热成像最高温回调接口
* @param  handle [in] TDTT_Open返回的控制句柄
* @param  func   [in] 热成像最高温回调接口
* @param  dwUser [in] 回调用户数据
*/
USR_C_API int TDTT_SetThermalTemperatureCallback(unsigned int handle, funcCallbackThermalTemperature func, unsigned long dwUser);

#endif //_THIRD_DEVICE_TEST_TOOL_H_