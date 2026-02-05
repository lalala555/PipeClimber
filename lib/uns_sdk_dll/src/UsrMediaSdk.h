#ifndef _USR_MEDIA_SDK_H_
#define _USR_MEDIA_SDK_H_

#include "UsrCommonConst.h"
#include "UsrDomain.h"

#ifndef USR_C_API
    #define USR_C_API  extern "C" __declspec(dllexport)
#endif

/**
* @brief 设置播放器硬件加速
* @param enable [in] 0 表示不启用硬件加速，非0 表示启用硬件加速
* @note 系统默认不启用硬件加速
*/
USR_C_API void USR_Player_Enable_Hardware_Acceleration(char enable);

/**
* @brief 初始化播放器（窗口方式）
* @param playWnd [in] 播放窗口句柄
* @return 返回播放器ID
*/
USR_C_API int USR_Player_Init(ulong playWnd);

/**
* @brief 设置播放状态回调
* @param playID [in] 播放器ID
* @param cbFun [in] 状态回调
* @param dwUser [in] 用户数据
*/
USR_C_API void USR_Player_SetCBPlayStatus(int playID, funcCBPlayStatus cbFun, ulong dwUser);

/**
* @brief 反初始化播放器
* @param playID [in] 播放器ID
*/
USR_C_API void USR_Player_Uninit(int playID);

/**
* @brief 窗口拉伸
* @param playerID [in] 播放器ID
* @param p_bStretch [in] 拉伸标志
* @note true表示拉伸播放，false表示原比例播放
*/
USR_C_API void USR_Player_SetStretch(int playerID, char p_bStretch);

/**
* @brief 窗口大小调整
* @param playerID [in] 播放器ID
* @param width [in] 宽
* @param height [in] 高
*/
USR_C_API void USR_Player_ResizeWindow(int playerID, int width, int height);

/**
* @brief 本地抓拍
* @param playerID   [in] 播放器ID
* @param filename   [in] 抓拍文件名称
* @param filterfont [in] 水印参数 包括字体类型，字体颜色，字体大小
* @param filtertext [in] 水印具体参数 包括水印类型，水印位置，水印内容
* @param size       [in] 水印数，一张图片上水印的数量
* @note  1、抓拍名称包含全路径
         2、根据文件后缀名确定抓拍图片类型，目前支持 bmp、jpg 格式抓拍
         3、不需要水印的话SrodFilterFont和SrodFilterText为NULL，size为0
*/
USR_C_API int USR_Player_Snapshot(int playerID, const char* filename, SrodFilterFont* filterfont, SrodFilterText* filtertext, int size);

/**
* @brief 本地解码
* @param playerID [in] 播放器ID
* @param data [in] 待解码的数据，一帧h264或者h265数据
* @param dataLen [in] 数据长度
* @param encodeType [in] 编码类型
*/
USR_C_API int USR_Player_Decode(int playerID, unsigned char* data, int dataLen, unsigned short encodeType);





/**
* @brief 设置实时预览的机器人信息
* @param robotID [in] 机器人ID
* @param cameraNum [in] 机器人视频通道个数
* @return 0表示成功，其他表示错误码
*/
USR_C_API int USR_LiveMedia_SetRobotInfo(const char* robotID, int cameraNum);

/**
* @brief 设置机器人流媒体状态
* @param mediaStats [in] 机器人流媒体状态
* @return 0表示成功，其他表示错误码
*/
USR_C_API void USR_LiveMedia_SetMediaStatus(const TsRobotMediaStatus* mediaStats);

/**
* @brief 设置视频断流检测的灵敏度
* @param seconds [in] 断流检测的灵敏度值，单位：秒
* @note  可选设置，系统默认10秒
*/
USR_C_API void USR_LiveMedia_SetMediaSensitivity(ushort seconds);

/**
* @brief 设置视频流保持标记
* @param keepingFlag [in] 视频流保持标记
* @note  可选设置，该标记控制没有视频消费时是否保持视频流，默认false
*/
USR_C_API void USR_LiveMedia_SetStreamKeeping(char keepingFlag);

/**
* @brief 设置视频流状态回调
* @param cbFunc [in] 视频流状态回调方法
* @param dwUser [in] 回调方法的用户数据
* @note  可选设置
*/
USR_C_API void USR_LiveMedia_SetCBMediaStatus(funcCBMediaStatusV2 cbFunc, ulong dwUser);

/**
* @brief 设置节点服务器地址
* @param unsIP [in] 服务器IP
* @param unsPort [in] 流媒体端口
*/
USR_C_API void USR_LiveMedia_SetUnsAddr(const char* unsIP, const int unsPort);

/**
* @brief 设置登录用户信息
* @param name [in] 用户名
* @param pwd [in] 密码
*/
USR_C_API void USR_LiveMedia_SetLoginUser(const char* name, const char* pwd);

/**
* @brief 设置连接超时时间
* @param timeout [in] 超时时间，单位：毫秒
* @note sdk默认超时时间 5 秒
*/
USR_C_API void USR_LiveMedia_SetTimeout(int timeout);

/**
* @brief 设置断线重连间隔
* @param interval [in] 重连间隔，单位：毫秒
* @note  可选设置，sdk默认重连间隔3s
*/
USR_C_API void USR_LiveMedia_SetConnectInterval(int interval);

/**
* @brief 打开视频流
* @param channelID [in] 通道ID
* @param streamID  [in] 流ID，0 主码流 1 字码流
* @param playID    [in] 播放器ID
*/
USR_C_API int USR_LiveMedia_OpenStream(int channelID, int streamID, int playID);

/**
* @brief 关闭视频流
* @param channelID [in] 通道ID
* @param streamID  [in] 流ID，0 主码流 1 字码流
* @param playID    [in] 播放器ID
*/
USR_C_API int USR_LiveMedia_CloseStream(int channelID, int streamID, int playID);

/**
* @brief 打开音频播放
* @param channelID [in] 通道ID
* @param streamID  [in] 流ID，0 主码流 1 字码流
* @param playID    [in] 播放器ID
*/
USR_C_API int USR_LiveMedia_AudioOn(int channelID, int streamID, int playID);

/**
* @brief 关闭音频播放
* @param channelID [in] 通道ID
* @param streamID  [in] 流ID，0 主码流 1 字码流
* @param playID    [in] 播放器ID
*/
USR_C_API int USR_LiveMedia_AudioOff(int channelID, int streamID, int playID);

/**
* @brief 开始对讲
* @param channelID [in] 通道ID
* @param streamID  [in] 流ID，0 主码流 1 字码流
* @param playID    [in] 播放器ID
*/
USR_C_API int USR_LiveMedia_StartTalkback(int channelID, int streamID, int playID);

/**
* @brief 停止对讲
* @param channelID [in] 通道ID
* @param streamID  [in] 流ID，0 主码流 1 字码流
* @param playID    [in] 播放器ID
*/
USR_C_API int USR_LiveMedia_StopTalkback(int channelID, int streamID, int playID);

/**
* @brief 停止流及资源释放
*/
USR_C_API void USR_LiveMedia_StopMediaSource();

/**
* @brief  初始化视频回放接口
* @param  robotID  [in] 机器人ID
* @param  mode     [in] 回放类型，0 回放 1 备份
* @return 回放句柄，0 表示失败
*/
USR_C_API INT64 USR_Playback_Init(const char* robotID, ushort mode);

/**
* @brief  释放回放资源
* @param  playbackHandle [in] 回放句柄
*/
USR_C_API void USR_Playback_Uninit(INT64 playbackHandle);

/**
* @brief  设置回放地址
* @param  playbackHandle [in] 回放句柄
* @param  unsIP          [in] 服务器IP
* @param  unsPort        [in] 服务器端口
*/
USR_C_API void USR_Playback_SetUnsAddr(INT64 playbackHandle, const char* unsIP, const int unsPort);

/**
* @brief  设置用户信息
* @param  playbackHandle [in] 回放句柄
* @param  name           [in] 用户名
* @param  pwd            [in] 密码
*/
USR_C_API void USR_Playback_SetLoginUser(INT64 playbackHandle, const char* name, const char* pwd);

/**
* @brief  设置超时时间
* @param  playbackHandle [in] 回放句柄
* @param  timeout        [in] 超时时间,单位：毫秒
*/
USR_C_API void USR_Playback_SetTimeout(INT64 playbackHandle, int timeout);

/**
* @brief  设置回放重连间隔
* @param  playbackHandle [in] 回放句柄
* @param  interval       [in] 重连间隔,单位：毫秒
*/
USR_C_API void USR_Playback_SetConnectInterval(INT64 playbackHandle, int interval);

/**
* @brief 设置回放状态回调
* @param  playbackHandle [in] 回放句柄
* @param cbFunc          [in] 录像状态回调
* @param dwUser          [in] 用户数据
*/
USR_C_API void USR_Playback_SetCBPlaybackStatus(INT64 playbackHandle, funcCBPlaybackStatus cbFunc, ulong dwUser);

/**
* @brief 设置回放开始、结束时间
* @param  playbackHandle [in] 回放句柄
* @param beginSecond     [in] 开始时间，单位秒
* @param endSecond       [in] 结束时间
* @return 0 表示成功，负值表示失败
* @note 结束时间设置为 0 时一直回放
*/
USR_C_API int USR_Playback_SetPlaybackTime(INT64 playbackHandle, uint beginSecond, uint endSecond);

/**
* @brief 设置是否跳过空白
* @param  playbackHandle [in] 回放句柄
* @param flag            [in] 跳过空白标记
* @return 0 表示成功，负值表示失败
* @note 可选设置，flag 为 true 时表示回放时跳过空白，默认为 false
*/
USR_C_API int USR_Playback_SetSkipBlankSpaceFlag(INT64 playbackHandle, bool flag);

/**
* @brief 设置回放速度
* @param  playbackHandle [in] 回放句柄
* @param rate            [in] 回放速度
* @return 0 表示成功，负值表示失败
*/
USR_C_API int USR_Playback_SetRate(INT64 playbackHandle, float rate);

/**
* @brief 开始通道回放
* @param  playbackHandle [in] 回放句柄
* @param channelID       [in] 通道ID
* @param playID          [in] 播放器ID
* @return 0 表示成功，负值表示失败
*/
USR_C_API int USR_Playback_AddPlayback(INT64 playbackHandle, int channelID, int playID);

/**
* @brief 开始通道备份
* @param  playbackHandle [in] 回放句柄
* @param channelID       [in] 通道ID
* @param playbackfile    [in] 文件全路径
* @return 0 表示成功，负值表示失败
*/
USR_C_API int USR_Playback_AddToBackup(INT64 playbackHandle, int channelID, const char* playbackfile);

/**
* @brief 停止通道回放
* @param  playbackHandle [in] 回放句柄
* @param channelID       [in] 通道ID
* @return 0 表示成功，负值表示失败
*/
USR_C_API int USR_Playback_StopPlayback(INT64 playbackHandle, int channelID);

/**
* @brief 停止所有通道回放
* @param  playbackHandle [in] 回放句柄
* @return 0 表示成功，负值表示失败
*/
USR_C_API int USR_Playback_StopAllPlayback(INT64 playbackHandle);

/**
* @brief 回放时间定位
* @param  playbackHandle [in] 回放句柄
* @param second          [in] 定位的时间点，秒
* @return 0 表示成功，负值表示失败
*/
USR_C_API int USR_Playback_LocateTime(INT64 playbackHandle, uint second);

/**
* @brief 暂停回放
* @param  playbackHandle [in] 回放句柄
* @return 0 表示成功，负值表示失败
*/
USR_C_API int USR_Playback_Pause(INT64 playbackHandle);

/**
* @brief 单帧回放下一帧
* @param  playbackHandle [in] 回放句柄
* @return 0 表示成功，负值表示失败
*/
USR_C_API int USR_Playback_PlayNextFrame(INT64 playbackHandle);

/**
* @brief 开始拖动
* @param  playbackHandle [in] 回放句柄
* @return 0 表示成功，负值表示失败
*/
USR_C_API int USR_Playback_BeginBrowse(INT64 playbackHandle);

/**
* @brief 停止拖动
* @param  playbackHandle [in] 回放句柄
* @return 0 表示成功，负值表示失败
*/
USR_C_API int USR_Playback_EndBrowse(INT64 playbackHandle);

/**
* @brief 拖动中时间设置
* @param  playbackHandle [in] 回放句柄
* @param browseSecond    [in] 拖动中要设置的时间
* @return 0 表示成功，负值表示失败
*/
USR_C_API int USR_Playback_Browse(INT64 playbackHandle, uint browseSecond);

#endif //_USR_MEDIA_SDK_H_