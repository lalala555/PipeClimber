#ifndef _UNS_MEDIA_SOURCE_MGR_V2_H_
#define _UNS_MEDIA_SOURCE_MGR_V2_H_

#include "IMediaSourceMgrV2.h"
#include "UnsRobotMediaSource.h"
#include "RtspRobotMediaSource.h"
#include <vector>

typedef RtspRobotMediaSource* PRtspRobotMediaSource;
typedef std::vector<PRtspRobotMediaSource> PRtspRobotMediaSourceVec;

class UnsMediaSourceMgrV2 : public IMediaSourceMgrV2
{
public:
    UnsMediaSourceMgrV2();
    virtual ~UnsMediaSourceMgrV2();

    virtual void SetMediaSensitivity(ushort sencond);
    virtual void SetStreamKeeping(bool keepingFlag);
    void EnableRtmp();

    int RobotOnline(const TsRobotInfo& robotInfo);

    int StartMediaSource(const TsMediaSourceID& mediaSourceID, const TcUnsSocket& mediaSocket);
    int StartMediaSource(const TsMediaChannelInfo& channelInfo);
    int StopMediaSource(const TsMediaSourceID& mediaSourceID);
    int StopMediaSource(const char* robotID);

private:
    virtual PIRobotMediaSource GetMediaSource(const char* robotID);

private:
    UnsRobotMediaSource        m_arrMediaSource[MAX_ROBOT_NUM];

    PRtspRobotMediaSourceVec   m_rtspMediaSourceVec;
    PRtspRobotMediaSourceVec   m_idleRtspMediaSourceVec;
};
typedef UnsMediaSourceMgrV2* PUnsMediaSourceMgrV2;

#endif // _UNS_MEDIA_SOURCE_MGR_V2_H_

