#ifndef _SROD_LICENSE_API_H_
#define _SROD_LICENSE_API_H_

#include "SrodCallback.h"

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
* @param p_lpCallback [in]: 回调函数地址
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_License_Init();


/**
* @brief 反初始化
* @return void: 返回值
*/
SROD_C_API void SROD_License_UnInit();


/**
* @brief 生成机器码
* @param p_customData [in]:自定义数据LicenseCustomData，详见LicenseDefine
* @param p_inLength [in]:p_customData的缓冲区长度
* @param p_szMachineCode [out]:机器码字符串，Base64编码格式
* @param p_outLength [in,out]:szMachineCode的缓冲区长度,当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_License_GenerateMachineCode(void* p_customData, int p_inLength, char* p_szMachineCode, int* p_outLength);


/**
* @brief 生成注册码
* @param p_licenseData [in]:授权数据LicenseData，详见LicenseDefine
* @param p_inLength [in]:p_licenseData的缓冲区长度
* @param p_szMachineCode [in]:机器码字符串，Base64编码格式
* @param p_szRegisterCode [out]:注册码字符串，Base64编码格式
* @param p_outLength [in,out]:szRegisterCode的缓冲区长度,当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
/**
szLicenseData:json格式如下
{
	"licensedDays" : 90//授权天数
}
*/
SROD_C_API int SROD_License_GenerateRegisterCode(void* p_licenseData, int p_inLength, char* p_szMachineCode, char* p_szRegisterCode, int* p_outLength);


/**
* @brief 开始服务，开始后才能检测授权
* @param p_customData [in]:自定义数据LicenseCustomData，详见LicenseDefine
* @param p_inLength [in]:p_customData的缓冲区长度
* @param p_lpCallback [in]:回调函数地址
* @param p_pUser [in]:用户透明数据
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_License_StartService(void* p_customData, int p_inLength, lpLicenseCallback p_lpCallback, void* p_pUser);

/**
* @brief 停止服务
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_License_StopService();


/**
* @brief 激活
* @param p_customData [in]:自定义数据LicenseCustomData，详见LicenseDefine，使用这里传入的字段与注册码中的自定义数据字段进行校验，如果不传入字段，则表示不需要校验注册码中的自定义数据字段
* @param p_inLength [in]:p_customData的缓冲区长度
* @param p_szRegisterCode [in]:注册码字符串，Base64编码格式
* @param p_licenseInfo [out]:授权信息LicenseInfo，详见LicenseDefine
* @param p_outLength [in,out]:licenseInfo的缓冲区长度,当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_License_Register(void* p_customData, int p_inLength, char* p_szRegisterCode, void* p_licenseInfo, int* p_outLength);


/**
* @brief 修改自定义数据，用于修改需要校验的自定义数据，或者临时性的不校验某些字段
* @param p_customData [in]:自定义数据LicenseCustomData，详见LicenseDefine，使用这里传入的字段与机器码中的自定义数据字段进行校验，如果不传入字段，则表示不需要校验机器码中的自定义数据字段
* @param p_inLength [in]:p_customData的缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_License_ModifyCustomData(void* p_customData, int p_inLength);


/**
* @brief 把机器码解析为json
* @param p_szMachineCode [in]:机器码
* @param p_szJson [out]:输出json
* @param p_length [in,out]:输出json的长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_License_MachineCodeToJson(char* p_szMachineCode, char* p_szJson, int* p_outLength);


/**
* @brief 把注册码解析为json
* @param p_szRegisterCode [in]:注册码
* @param p_szJson [out]:输出json
* @param p_length [in,out]:输出json的长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_License_RegisterCodeToJson(char* p_szRegisterCode, char* p_szJson, int* p_outLength);



#endif //_SROD_LICENSE_API_H_

