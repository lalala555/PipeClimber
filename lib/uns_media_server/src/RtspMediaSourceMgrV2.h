#ifndef _RTSP_MEDIA_SOURCE_MGR_V2_H_
#define _RTSP_MEDIA_SOURCE_MGR_V2_H_

#include "IMediaSourceMgrV2.h"

class RtspRobotMediaSource;
class RtspMediaSourceMgrV2 : public IMediaSourceMgrV2
{
public:
    static RtspMediaSourceMgrV2* GetInstance();
    virtual ~RtspMediaSourceMgrV2();

    virtual void SetMediaSensitivity(ushort sencond);
    virtual void SetStreamKeeping(bool keepingFlag);

    void SetMediaChannelInfo(const TsMediaChannelInfo& channelInfo);

    int Snapshot(ushort channelID, const char* file);

private:
    RtspMediaSourceMgrV2();
    virtual PIRobotMediaSource GetMediaSource(const char* robotID);

private:
    RtspRobotMediaSource*        m_MediaSource;
};

#endif // _RTSP_MEDIA_SOURCE_MGR_V2_H_

