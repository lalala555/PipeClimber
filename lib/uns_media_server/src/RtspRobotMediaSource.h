#ifndef _RTSP_ROBOT_MEDIA_SOURCE_H_
#define _RTSP_ROBOT_MEDIA_SOURCE_H_

#include "IRobotMediaSource.h"
#include "RTSPMediaSource.h"

class RtspRobotMediaSource : public IRobotMediaSource
{
public:
    RtspRobotMediaSource();
    virtual ~RtspRobotMediaSource();

    virtual void SetMediaSensitivity(ushort sencond);
    virtual void SetStreamKeeping(bool keepingFlag);

    void SetMediaChannelInfo(const TsMediaChannelInfo& channelInfo);

    virtual void StopMedia();

    int Snapshot(ushort channelID, const char* file);

private:
    virtual PIMediaSource GetMediaSource(ushort channelID);

private:
    RtspMediaSource     m_arrSource[MAX_IPC_NUM];
};

#endif // _RTSP_ROBOT_MEDIA_SOURCE_H_

