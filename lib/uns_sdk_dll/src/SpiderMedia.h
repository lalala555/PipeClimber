#ifndef _SPIDER_MEDIA_H_
#define _SPIDER_MEDIA_H_

#include "UsrCommonConst.h"
#include "UsrDomain.h"

#ifndef SROD_C_API
	#define SROD_C_API  extern "C" __declspec(dllexport)
#endif

typedef unsigned long   ulong;
typedef unsigned int	uint;

SROD_C_API int Spider_Media_Init(TsMediaChannelInfo channelInfo, ushort mediaSensitivitySecond);
SROD_C_API void Spider_Media_Uninit();

SROD_C_API void Spider_Media_SetCBMediaStatus(funcCBMediaStatusV2 cbFunc, ulong dwUser);

/**
* @brief 设置播放器硬件加速
* @param enable [in] 0 表示不启用硬件加速，非0 表示启用硬件加速
* @note 系统默认不启用硬件加速
*/
SROD_C_API void Spider_Media_Enable_Hardware_Acceleration(char enable);

SROD_C_API int Spider_Media_Open_Player(ulong wndID);
SROD_C_API void Spider_Media_Close_Player(int playID);

/**
* @brief 本地抓拍
* @param playerID [in] 播放器ID
* @param filename [in] 抓拍文件名称，全路径
* @note  本地抓拍的是在播放器中经过解码叠加处理后的图片
*/
SROD_C_API int Spider_Media_Snapshot(int playerID, const char* filename);

/**
* @brief 远程抓拍
* @param channelID [in] 通道ID
* @param filename [in] 抓拍文件名称，全路径
* @note  远程抓拍的是直接从IPC上获取到的图片
*/
SROD_C_API int Spider_Media_Remote_Snapshot(int channelID, const char* filename);

SROD_C_API int Spider_Media_SetFilterText(int playerID, SrodFilterType filterType, SrodFilterFont* font, SrodFilterText* parrText, int size, int showFrameCnt);
SROD_C_API int Spider_Media_ModifyFilterText(int playerID, SrodFilterType filterType, int textIndex, char* newText);
SROD_C_API int Spider_Media_DisableFilterText(int playerID, SrodFilterType filterType, char disable);

SROD_C_API int Spider_Media_SetCBRecordStatus(int playID, funcCBRecordStatus cbFunc, ulong dwUser);
SROD_C_API int Spider_Media_StartRecord(int playID, const char* file);
SROD_C_API int Spider_Media_PauseRecord(int playID, char pause);
SROD_C_API int Spider_Media_StopRecord(int playID, int forceStop = 0);

SROD_C_API void Spider_Media_SetCBStreamYUV(int playID, funcCBStreamYUV func, ulong dwUser);

SROD_C_API void Spider_Media_SetCBPlayStatus(int playID, funcCBPlayStatus cbFun, ulong dwUser);

SROD_C_API void Spider_Media_Stretch(int playerID, char stretch);
SROD_C_API void Spider_Media_ResizeWindow(int playerID, int width, int height);

SROD_C_API int Spider_Media_Open(int channelID, int streamID, int playID);
SROD_C_API int Spider_Media_Close(int channelID, int streamID, int playID);

SROD_C_API int Spider_Media_AudioOn(int channelID, int streamID, int playID);
SROD_C_API int Spider_Media_AudioOff(int channelID, int streamID, int playID);
SROD_C_API int Spider_Media_StartTalkback(int channelID, int streamID, int playID);
SROD_C_API int Spider_Media_StopTalkback(int channelID, int streamID, int playID);

#endif //_SPIDER_MEDIA_H_