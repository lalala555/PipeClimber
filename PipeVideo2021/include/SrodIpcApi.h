#ifndef _SROD_IPC_API_H_
#define _SROD_IPC_API_H_

#include "SrodCallback.h"

/**
* @brief 初始化机芯SDK
* @param p_type [in]:1 数字 2 模拟
* @param p_wid [in]:视频播放窗口ID
* @return bool: 返回值,true或false
*/
SROD_C_API bool SROD_Media_InitVideoProperty(long long p_wid);

/**
* @brief 反初始化机芯SDK
* @return void: 无
*/
SROD_C_API void SROD_Media_UninitVideoProperty();

/**
* @brief 设置机芯视频属性
* @param brightness [in]:亮度
* @param p_icontrastnLength [in]:对比度
* @param hue [in]:色度
* @param saturation [in]:饱和度
* @param sharpness [in]:锐度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Media_SetVideoProperty(const int brightness, const int contrast, const int hue, const int saturation, const int sharpness);

/**
* @brief 获取机芯视频属性
* @param brightness [out]:亮度
* @param p_icontrastnLength [out]:对比度
* @param hue [out]:色度
* @param saturation [out]:饱和度
* @param sharpness [out]:锐度
* @return int: 返回值,详见SrodError
*/
SROD_C_API int SROD_Media_GetVideoProperty(int& brightness, int& contrast, int& hue, int& saturation, int& sharpness);

/**
* @brief 开始机芯视频预览
* @return void: 无
*/
SROD_C_API int SROD_Media_StartVideoPreview();

/**
* @brief 停止机芯视频预览
* @return void: 无
*/
SROD_C_API void SROD_Media_StopVideoPreview();

/**
* @brief 设置机芯图像镜像
* @param p_pInparam [in]://镜像  0:无 1:左右 2:上下 3:中心
* @return bool: 是否设置成功
*/
SROD_C_API bool SROD_Media_SetVideoMirror(const int p_type);


#endif //_SROD_MEDIA_API_H_
