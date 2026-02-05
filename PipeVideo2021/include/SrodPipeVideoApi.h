#ifndef _SROD_PIPE_VIDEO_API_H_
#define _SROD_PIPE_VIDEO_API_H_

#include "SrodCallback.h"
#include <string>
using namespace std;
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



/**
* @brief 初始化
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_Init();


/**
* @brief 反初始化
* @return void: 返回值
*/
SROD_C_API void SROD_PV_UnInit();


/**
* @brief 开始服务，开始底层所有后台服务
* @param p_
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_StartService(lpPipeVideoCallback p_lpCallback, void* p_pUser);


/**
* @brief 停止服务，停止底层所有后台服务
* @param p_
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_StopService();


/**
* @brief 加载配置数据，返回所有配置数据
* @param p_pConfig [out]:配置数据保存的缓冲区
* @param p_length [in,out]:pConfig的缓冲区长度,当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_LoadConfig(void* p_pConfig, int* p_length);


/**
* @brief 保存配置数据，全量保存
* @param p_pConfig [out]:配置数据缓冲区
* @param p_length [in]:pConfig的缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_SaveConfig(void* p_pConfig, int p_length);

/**
* @brief 设置标定数据保存，为100a定制
* @param index [in]:索引
* @param p_pConfig [in]:配置数据缓冲区
* @param p_length [in]:pConfig的缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_SaveCalib(int index, void* p_pConfig, int p_length);

/**
* @brief 查询标定数据，为100a定制
* @param index [in]:索引
* @param p_pConfig [in]:配置数据缓冲区
* @param p_length [in]:pConfig的缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_GetCalib(int index, void* p_pConfig, int p_length);


/**
* @brief 登录，如果返回成功或失败，则是同步调用，如果返回PENDING，则登录结果通过回调通知返回
* @param p_szUsername [in]:用户名，为空表示匿名登录
* @param p_szPassword [in]:密码，明文
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_Login(const char* p_szUsername, char* p_szPassword);


/**
* @brief 注销
* @param p_
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_Logout();


/**
* @brief 获取当前已登录的用户信息
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，指向User，详见PipeVideoDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_GetCurrentUser(void* p_pOutParam, int* p_outLength);


/**
* @brief 用户操作，支持增删改查
* @param p_opType [in]:资源操作类型，详见PipeVideoDefine
* @param p_pInparam [in]:输入参数地址，指向Title，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，指向Title，详见PipeVideoDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_UserOperation(int p_opType, void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength);


/**
* @brief 生成机器码
* @param p_szMachineCode [out]:机器码字符串，Base64编码格式
* @param p_len [in,out]:szMachineCode的缓冲区长度,当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_GenerateMachineCode(char* p_szMachineCode, int* p_length);


/**
* @brief 注册
* @param p_szRegisterCode [in]:注册码字符串，Base64编码格式
* @param p_licenseInfo [out]:授权数据licenseInfo，详见LicenseDefine
* @param p_length [in,out]:licenseInfo的缓冲区长度,当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_Register(char* p_szRegisterCode, void* p_licenseInfo, int* p_length);


/**
* @brief 片头操作，支持增删改查
* @param p_opType [in]:资源操作类型，详见PipeVideoDefine
* @param p_pInparam [in]:输入参数地址，指向Title，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，指向Title，详见PipeVideoDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_TitleOperation(int p_opType, void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength);


/**
* @brief 设置当前使用片头
* @param p_pInparam [in]:输入参数地址，指向Title，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_SetCurrentTitle(void* p_pInParam, int p_inLength);


/**
* @brief 获取当前使用片头
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，指向Title，详见PipeVideoDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_GetCurrentTitle(void* p_pOutParam, int* p_outLength);


/**
* @brief 视频字幕操作，支持增删改查
* @param p_opType [in]:资源操作类型，详见PipeVideoDefine
* @param p_pInparam [in]:输入参数地址，指向VideoOSD，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，指向VideoOSD，详见PipeVideoDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_VideoOSDOperation(int p_opType, void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength);


/**
* @brief 录像操作
* @param p_opType [in]:资源操作类型，详见PipeVideoDefine
* @param p_pInparam [in]:输入参数地址，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，指向VideoRecordList，详见PipeVideoDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_VideoRecordOperation(int p_opType, void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength);


/**
* @brief 图片操作
* @param p_opType [in]:资源操作类型，详见PipeVideoDefine
* @param p_pInparam [in]:输入参数地址，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，指向ImageList，详见PipeVideoDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_ImageOperation(int p_opType, void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength);


/**
* @brief 缺陷操作
* @param p_opType [in]:资源操作类型，详见PipeVideoDefine
* @param p_pInparam [in]:输入参数地址，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，指向DefectList，详见PipeVideoDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_BugOperation(int p_opType, void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength);

/**
* @brief 初始化播放器
* @param p_wndId [in]:窗口句柄
* @param p_lpCallback [in]:回调函数地址
* @param p_pUser [in]:用户数据
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_InitPlayback(unsigned long p_wndId, lpPipeVideoCallback p_lpCallback, void* p_pUser);

/**
* @brief 释放播放器
* @return void
*/
SROD_C_API void SROD_PV_UninitPlayback();

/**
* @brief 开始回放播放
* @param p_pInparam [in]:输入参数地址，指向null，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @param p_wndId [in]:窗口句柄
* @param p_lpCallback [in]:回调函数地址
* @param p_pUser [in]:用户数据
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_StartPlayback(void* p_pInParam, int p_inLength);


/**
* @brief 停止回放播放
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_StopPlayback();


/**
* @brief 回放抓拍
* @param p_fileName [in]:文件名
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，指向Image，详见PipeVideoDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_PlaybackSnapshot(const char* p_fileName, void* p_pOutParam, int* p_outLength);


/**
* @param p_handle [in]:播放器句柄
* @param p_pInparam [in]:输入参数地址，指向PlaybackCtrlParam，详见PlaybackDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_PlaybackCtrl(void* p_pInParam, int p_inLength);


/**
* @brief 打开设备
* @param p_type [in]:打开设备类型 0全部 1线车 2小车 3云台
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_OpenDevice(int p_type = 0);


/**
* @brief 关闭设备
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_CloseDevice();

/**
* @brief 获取设备属性
* @param p_type [in]:设备类型 0全部 1线车 2小车 3云台
* @return int: 返回值,详见SrodError
*/
SROD_C_API void SROD_PV_GetDeviceAttribute(int p_type = 0);

/**
* @brief 设备线车控制
* @param p_pInparam [in]:输入参数地址，指向CableCarCtrlParam，详见DeviceDefine
*/
SROD_C_API int SROD_PV_CableCarCtrl(void* p_pInParam, int p_inLength);


/**
* @brief 设备线车属性管理
* @param p_pInparam [in]:输入参数地址，指向CableCarAttributeParam，详见DeviceDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，详见DeviceDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_CableCarAttribute(void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength);


/**
* @brief 设备车体控制
* @param p_pInparam [in]:输入参数地址，指向CarCtrlParam，详见DeviceDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_CarCtrl(void* p_pInParam, int p_inLength);


/**
* @brief 设备车体属性管理
* @param p_pInparam [in]:输入参数地址，指向CarAttributeParam，详见DeviceDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，详见DeviceDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_CarAttribute(void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength);


/**
* @brief 设备PTZ控制
* @param p_pInparam [in]:输入参数地址，指向PtzCtrlParam，详见DeviceDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_PtzCtrl(void* p_pInParam, int p_inLength);


/**
* @brief 设备PTZ属性管理
* @param p_pInparam [in]:输入参数地址，指向PtzAttributeParam，详见DeviceDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，详见DeviceDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_PtzAttribute(void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength);

/**
* @brief 修改模拟设备串口号
* @param p_type [in]:操作类型，1关闭串口 2修改串口
* @param p_cablecar [in]:输入参数地址，收线车串口号
* @param p_cablelen [in]:收线车串口号长度
* @param p_car [in]:输入参数地址，小车串口号
* @param p_carlen [in]:小车串口号长度
* @return int: 返回值
*/
SROD_C_API int SROD_PV_ChangeSerial(int p_type, const char* p_cablecar, int p_cablelen, const char* p_car, int p_carlen);

/**
* @brief 初始化遥控器
* @param p_type         [in]遥控器类型
* @param p_func		    [in]:回调函数地址
* @param p_pUser		[in]:用户数据
* @param p_serial       [in]串口
* @param p_baud         [in]波特率
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_InitJoystick(int p_type, lpJoystickCallback p_func, void* p_user, const char* p_serial, int p_baud);


/**
* @brief 反初始化遥控器
* @return void: 返回值
*/
SROD_C_API void SROD_PV_UnInitJoystick();

/**
* @brief 开始遥控器控制
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_StartJoystick();

/**
* @brief 结束遥控器控制
* @return void: 返回值
*/
SROD_C_API void SROD_PV_StopJoystick();

/**
* @brief 设置遥控器串口
* @param p_type         [in]串口类型
* @param p_serial       [in]串口
* @param p_baud         [in]波特率
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_SetJoystick(int p_type, const char* p_serial, int p_baud);

/**
* @brief 遥控器状态
* @param p_pInparam [in]:输入参数地址，指向JoystickStatus，详见DeviceDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return 无
*/
SROD_C_API void SROD_PV_JoystickStatus(void* p_pInParam, int p_inLength);

/**
* @brief 设置遥控器信道
* @param p_channel [in]:输入参数地址，遥控盒信道
* @return 无
*/
SROD_C_API void SROD_PV_JoystickChannel(int p_channel);

/**
* @brief 获取遥控器信道
* @return 遥控盒信道
*/
SROD_C_API int SROD_PV_GetJoystickChannel();

/**
* @brief 设备摄像机控制
* @param p_pInparam [in]:输入参数地址，指向CameraCtrlParam，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_CameraCtrl(void* p_pInParam, int p_inLength);


/**
* @brief 开始实时播放
* @param p_handle [out]:返回播放器句柄
* @param p_wndId [in]:窗口句柄
* @param p_lpCallback [in]:回调函数地址
* @param p_pUser [in]:用户数据
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_StartLivePlay(
    int* p_handle,
    unsigned long p_wndId,
    lpPipeVideoCallback p_lpCallback,
    void* p_pUser);


/**
* @brief 停止实时播放
* @param p_handle [in]:播放器句柄
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_StopLivePlay(int p_handle);


/**
* @brief 开始录像
* @param p_handle [in]:播放器句柄
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，指向Image，详见PipeVideoDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_StartRecord(int p_handle, void* p_pOutParam, int* p_outLength);


/**
* @brief 暂停/恢复录像
* @param p_handle [in]:播放器句柄
* @param p_pause [in]:暂停标记
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_PauseRecord(int p_handle, bool p_pause);


/**
* @brief 停止录像
* @param p_handle [in]:播放器句柄
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_StopRecord(int p_handle);


/**
* @brief 实时抓拍
* @param p_handle [in]:播放器句柄
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，指向Image，详见PipeVideoDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_LiveSnapshot(int p_handle, void* p_pOutParam, int* p_outLength);


/**
* @brief 在图片上绘制线框OSD
* @param p_pPicFile [in]:图片文件名
* @param p_pInparam [in]:输入参数地址，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_DrawOsdInFile(char* p_pPicFile, void* p_pInParam, int p_inLength);


/**
* @brief 在图片上绘制线框OSD
* @param p_pPicData [in]:图片数据
* @param p_pInparam [in]:输入参数地址，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，指向，详见PipeVideoDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_DrawOsdInPicture(char* p_pPicData, void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength);

/**
* @brief 初始化数据库并打开db
* @param p_type [in]:输入数据库类型 1中文版 2英文版
* @param p_db [in]:输入参数 数据库全路径
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_InitDataService(int p_type, const char* p_db);

/**
* @brief 初始化数据库并打开db
* @param p_type [in]:输入数据库类型 1中文版 2英文版
* @param p_db [in]:输入参数 数据库全路径
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_InitTitleService( const char* p_titledb);


/**
* @brief 反初始化数据库类
*/
SROD_C_API void SROD_PV_UninitDataService();

/**
* @brief 插入bug数据
* @param p_pInparam [in]:输入参数地址，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_InsertBug(int p_type, void* p_pInParam, int p_inLength);

/**
* @brief 插入bug数据
* @param p_pInparam [in]:输入参数地址，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_InsertBugOther(void* p_pInParam, int p_inLength);

/**
* @brief 查询bug数据
* @param p_type [in]:输入数据库类型 1中文版 2英文版
* @param p_pOutParam [in/out]:输入参数地址，详见PipeVideoDefine，输入包含图片名
* @param p_outLength [in/out]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_QueryBug(int p_type, const char* p_name, void* p_pOutParam, int* p_outLength);
/**
* @brief 查询bug数据
* @param p_type [in]:输入数据库类型 1中文版 2英文版
* @param p_pOutParam [in/out]:输入参数地址，详见PipeVideoDefine，输入包含图片名
* @param p_outLength [in/out]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_QueryBugOther(const char* p_name, void* p_pOutParam, int* p_outLength);

/**
* @brief 查询bug数据
* @param p_type [in]:输入数据库类型 1中文版 2英文版
* @param p_pOutParam [in/out]:输入参数地址，详见PipeVideoDefine，输入包含图片名
* @param p_outLength [in/out]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_QueryDbByJpg(const char* p_name, void* p_pOutParam, int* p_outLength);
/**
* @brief 排序bug数据
* @param p_type [in]:输入数据库类型 1中文版 2英文版
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_SortBug(int p_type, void* p_pOutParam, int* p_outLength);

/**
* @brief 更新bug数据
* @param p_type [in]:输入数据库类型 1中文版 2英文版
* @param p_pInparam [in]:输入参数地址，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_UpdateBug(int p_type, void* p_pInParam, int p_inLength);
/**
* @brief 更新bug数据
* @param p_type [in]:输入数据库类型 1中文版 2英文版
* @param p_pInparam [in]:输入参数地址，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_UpdateBugOther(void* p_pInParam, int p_inLength);

/**
* @brief 删除bug数据
* @param p_type [in]:输入数据库类型 1中文版 2英文版
* @param p_name [in]:输入图片名
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_DeleteBug(int p_type, const char* p_name);
/**
* @brief 删除bug数据
* @param p_type [in]:输入数据库类型 1中文版 2英文版
* @param p_name [in]:输入图片名
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_DeleteBugOther(const char* p_name);

/**
* @brief 删除report数据
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_DeleteReport();

/**
* @brief 查询所有bug数据
* @param p_type [in]:输入数据库类型 1中文版 2英文版
* @param p_pOutParam [in/out]:输入参数地址，详见PipeVideoDefine，输入包含图片名
* @param p_outLength [in/out]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_QueryAllBugs(int p_type, const char* p_name, void* p_pOutParam, int* p_outLength);

/**
* @brief 插入title数据
* @param p_db [in]:输入参数 数据库全路径
* @param p_pInparam [in]:输入参数地址，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_InsertTitle(const char* p_db, void* p_pInParam, int p_inLength);

/**
* @brief 插入title数据(总表)
* @param p_db [in]:输入参数 数据库全路径
* @param p_pInparam [in]:输入参数地址，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_InsertMovie(void* p_pInParam, int p_inLength);
/**
* @brief 插入title数据(总表)
* @param p_db [in]:输入参数 数据库全路径
* @param p_pInparam [in]:输入参数地址，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_DeleteMovie(const char* p_name);

/**
* @brief 更新Title数据，主要更新管道长度（录像长度）
* @param pipeLength [in]:输入参数 管道长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_UpdateTitle(double pipeLength);

/**
* @brief 插入report数据
* @param p_db [in]:输入参数 数据库全路径
* @param imagepath [in]:输入参数 图片路径
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_InsertReport(const char* p_db, const char* imagepath);

/**
* @brief 插入调查点数据
* @param meter [in]:输入参数 记米
* @param height [in]:输入参数 高程
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_InsertSurPos(const char* p_db, double meter, double height, int time);
/**
* @brief 查找调查点数据
*
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_QueryAllSurPos(void* p_pOutParam, int* p_outLength);

/**
* @brief 查找title数据
* @param p_pInparam [in]:输入参数地址，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_QueryTitle(void* p_pOutParam, int* p_outLength);

/**
* @brief 设置设备TCP状态回调
* @param p_type 设备类型 0收线车 1小车 2云台
* @param p_lpCallback 回调函数
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_SetDeviceCallback(int p_type, lpDeviceConnectCallback p_lpCallback, void* p_pUser);

/**
* @brief 查询主机电池状态
* @param p_pOutParam [in/out]:输入参数地址，详见PipeVideoDefine，输入包含图片名
* @param p_outLength [in/out]:输入参数缓冲区长度
* @return 无
*/
SROD_C_API void SROD_PV_GetPowerStatus(void* p_pOutParam, int* p_outLength);

/**
* @brief 开始wincanVX
* @param p_func		    [in]:回调函数地址
* @param p_pUser		[in]:用户数据
* @param p_serial       [in]串口
* @param p_baud         [in]波特率
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_PV_InitWincanVX(lpWincanVXCallback p_func, void* p_user, const char* p_serial, int p_baud);


/**
* @brief 反初始化WincanVX
* @return void: 返回值
*/
SROD_C_API void SROD_PV_UnInitWincanVX();

/**
* @brief 开始遥控器控制
* @param p_buf [in]:输入参数地址，详见PipeVideoDefine，输入包含图片名
* @param p_len [in]:输入参数缓冲区长度
* @return void: 返回值
*/
SROD_C_API void SROD_PV_WincanVXStatus(void* p_buf, int p_len);
/**
* @brief usb摄像头控制
* @param p_type[in]:操作类型，0 set 1 get
* @param cmd[in]:命令
* @param p_elen[in]:长度
* @return int: 返回值
*/
SROD_C_API int SROD_PV_UsbPtzCtrl(int p_type, std::string cmd, int p_len);

#endif //_SROD_PIPE_VIDEO_API_H_
