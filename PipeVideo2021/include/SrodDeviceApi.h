#ifndef _SROD_DEVICE_API_H_
#define _SROD_DEVICE_API_H_

#include "SrodCallback.h"
#include <iostream>

#if (defined _WIN32 || defined _WIN64)
    #define CALLBACK __stdcall
    #define STDCALL __stdcall
#else
    #define CALLBACK
    #define STDCALL
#endif

#ifndef SROD_C_API
    #define SROD_C_API  extern "C" __declspec(dllexport)
#endif

#define SROD_DEVICE_DIGITAL 1
#define SROD_DEVICE_ANALOG  2


/**
* @brief 初始化
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_Init(int p_DeviceType);


/**
* @brief 反初始化
* @return void: 返回值
*/
SROD_C_API void SROD_Device_UnInit();


/**
* @brief 打开设备
* @param p_DeviceInfo [in]:输入参数地址,指向DeviceInfo
* @param p_inLength [in]:输入参数缓冲区长度
* @param p_lpCallback [in]:回调地址
* @param p_pUser [in]:用户透明数据
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_OpenDevice(void* p_DeviceInfo, int p_inLength, lpDeviceCallback p_lpCallback, void* p_pUser, int p_type);

/**
* @brief 打开设备
* @param p_DeviceInfo [in]:输入参数地址,指向DeviceInfojson
* @param p_inLength [in]:输入参数缓冲区长度
* @param p_lpCallback [in]:回调地址
* @param p_pUser [in]:用户透明数据
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_OpenDeviceByJson(const char * p_DeviceInfo, int p_inLength, lpDeviceCallback p_lpCallback, void* p_pUser, int p_type);


/**
* @brief 关闭设备
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_CloseDevice();


/**
* @brief 线车控制
* @param p_pInParam [in]:输入参数地址，指向CableCarCtrlParam，详见DeviceDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_CableCarCtrl(void* p_pInParam, int p_inLength);


/**
* @brief 线车属性操作
* @param p_pInparam [in]:输入参数地址，指向CableCarAttributeParam，详见DeviceDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_CableCarAttribute(void* p_pInParam, int p_inLength);


/**
* @brief 车体控制
* @param p_pInparam [in]:输入参数地址，指向CarCtrlParam，详见DeviceDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_CarCtrl(void* p_pInParam, int p_inLength);


/**
* @brief 车体属性操作
* @param p_pInparam [in]:输入参数地址，指向CarAttributeParam，详见DeviceDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_CarAttribute(void* p_pInParam, int p_inLength);


/**
* @brief 云台控制
* @param p_pInparam [in]:输入参数地址，指向PtzCtrlParam，详见DeviceDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_PtzCtrl(void* p_pInParam, int p_inLength);




/**
* @brief 云台属性操作
* @param p_pInparam [in]:输入参数地址，指向PtzAttributeParam，详见DeviceDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_PtzAttribute(void* p_pInParam, int p_inLength);

/**
* @brief 设置设备TCP状态回调
* @param p_type       [in]设备类型 0收线车 1小车 2云台
* @param p_lpCallback [in]回调函数
* @param p_pUser      [in]用户数据
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_DeviceConnectCB(int p_type, lpDeviceConnectCallback p_lpCallback, void* p_pUser);

/**
* @brief 线车控制
* @param  json [in]:输入参数。
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_CableCarCtrlByJson(const char* json);

/**
* @brief 车体控制
* @param  json [in]:输入参数。
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_CarCtrlByJson(const char* json);

/**
* @brief 机头控制
* @param  json [in]:输入参数。
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_PtzCtrlByJson(const char* json);

/**
* @brief 线车属性操作
* @param  json [in]:输入参数。
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_CableCarAttributeByJson(const char* json);

/**
* @brief 车体属性操作
* @param  json [in]:输入参数。
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_CarAttributeByJson(const char* json);

/**
* @brief 机头属性操作
* @param  json [in]:输入参数。
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_PtzAttributeByJson(const char* json);



/**
* @brief 初始化遥控器
* @param p_type       [in]遥控器类型
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_InitJoystick(int p_type, lpJoystickCallback p_func, void* p_user, const char* p_serial, int p_baud);


/**
* @brief 反初始化遥控器
* @return void: 返回值
*/
SROD_C_API void SROD_Device_UnInitJoystick();

/**
* @brief 开始遥控器控制
* @param p_serial       [in]串口
* @param p_baud         [in]波特率
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_StartJoystick();


/**
* @brief 结束遥控器控制
* @return void: 返回值
*/
SROD_C_API void SROD_Device_StopJoystick();

/**
* @brief 设置遥控器串口
* @param p_type         [in]串口类型
* @param p_serial       [in]串口
* @param p_baud         [in]波特率
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_SetJoystick(int p_type, const char* p_serial, int p_baud);

/**
* @brief 遥控器状态
* @param p_pInparam [in]:输入参数地址，指向JoystickStatus，详见DeviceDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return 无
*/
SROD_C_API void SROD_Device_JoystickStatus(void* p_pInParam, int p_inLength);

/**
* @brief 设置遥控器信道
* @param p_channel [in]:输入参数地址，遥控盒信道
* @return 无
*/
SROD_C_API void SROD_Device_JoystickChannel(int p_channel);

/**
* @brief 获取遥控器信道
* @return 遥控器信道
*/
SROD_C_API int SROD_Device_GetJoystickChannel();

/**
* @brief 开始wincanVX
* @param p_func		    [in]:回调函数地址
* @param p_pUser		[in]:用户数据
* @param p_serial       [in]串口
* @param p_baud         [in]波特率
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Device_InitWincanVX(lpWincanVXCallback p_func, void* p_user, const char* p_serial, int p_baud);


/**
* @brief 反初始化WincanVX
* @return void: 返回值
*/
SROD_C_API void SROD_Device_UnInitWincanVX();

/**
* @brief 开始遥控器控制
* @param p_buf [in]:输入参数地址，详见PipeVideoDefine，输入包含图片名
* @param p_len [in]:输入参数缓冲区长度
* @return void: 返回值
*/
SROD_C_API void SROD_Device_WincanVXStatus(void* p_buf, int p_len);

/**
* @brief 修改模拟设备串口号
* @param p_type [in]:操作类型，1关闭串口 2修改串口
* @param p_cablecar [in]:输入参数地址，收线车串口号
* @param p_cablelen [in]:收线车串口号长度
* @param p_car [in]:输入参数地址，小车串口号
* @param p_carlen [in]:小车串口号长度
* @return int: 返回值
*/
SROD_C_API int SROD_Device_ChangeSerial(int p_type, const char* p_cablecar, int p_cablelen, const char* p_car, int p_carlen);

/**
* @brief usb摄像头控制
* @param p_type[in]:操作类型，0 set 1 get
* @param cmd[in]:命令
* @param p_elen[in]:长度
* @return int: 返回值
*/
SROD_C_API int SROD_Device_UsbPtzCtrl(int p_type, std::string cmd, int p_len);
#endif //_SROD_DEVICE_API_H_
