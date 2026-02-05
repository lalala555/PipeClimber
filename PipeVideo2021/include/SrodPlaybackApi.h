#ifndef _SROD_MEDIA_PLAYBACK_API_H_
#define _SROD_MEDIA_PLAYBACK_API_H_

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
* @param p_wndId [in]:窗口句柄
* @param p_lpCallback [in]:回调函数地址
* @param p_pUser [in]:用户数据
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Playback_Init(unsigned long p_wndId, lpMediaPlaybackCallback p_lpCallback, void* p_pUser);


/**
* @brief 反初始化
* @return void: 返回值
*/
SROD_C_API void SROD_Playback_UnInit();


/**
* @brief 开始回放播放
* @param p_fileName [in]:文件名
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Playback_StartPlayback( char* p_fileName);


/**
* @brief 停止回放播放
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Playback_StopPlayback();


/**
* @brief 回放抓拍
* @param p_fileName [in]:文件名
* @param p_pOutparam [out]:输出参数地址，用于保存输出数据，指向SnapshotInfo，详见PlaybackDefine
* @param p_outLength [in,out]:pOutParam缓冲区长度，当长度不足时填写需要的长度，并且函数要返回错误
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Playback_Snapshot(char* p_fileName, void* p_pOutParam, int* p_outLength);


/**
* @brief 回放控制
* @param p_pInparam p_[in]:输入参数地址，指向null，详见PipeVideoDefine
* @param p_inLength [in]:输入参数缓冲区长度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Playback_PlaybackCtrl(void* p_pInParam, int p_inLength);


#endif //_SROD_MEDIA_PLAYBACK_API_H_
