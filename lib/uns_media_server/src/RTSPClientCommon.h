#ifndef _RTSP_CLIENT_COMMON_H_
#define _RTSP_CLIENT_COMMON_H_

#include "UsrDomain.h"

// FrameCallback function definetion:
typedef int (*funRtspFrameCallback)(TsMediaFrame* frame, long dwUser);
typedef void(*funRtspConnectedCallback)(long dwUser);
typedef int (*funAudioCaptureCallback)(uchar* dst, int size, long dwUser);

#endif //_RTSP_CLIENT_COMMON_H_


