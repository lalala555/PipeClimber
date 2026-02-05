#ifndef _UNS_ROBOT_MEDIA_SOURCE_H_
#define _UNS_ROBOT_MEDIA_SOURCE_H_

#include "IRobotMediaSource.h"
#include "UnsMediaSource.h"

class UnsRobotMediaSource : public IRobotMediaSource
{
public:
    UnsRobotMediaSource();
    virtual ~UnsRobotMediaSource();

    virtual void SetMediaSensitivity(ushort sencond);
    virtual void SetStreamKeeping(bool keepingFlag);
    void EnableRtmp();

    void RobotOnline(const TsRobotInfo& robotInfo);

    int StartMediaSource(const TsMediaSourceID& mediaSourceID, const TcUnsSocket& mediaSocket);
    int StopMediaSource(const char* robotID);

    virtual void StopMedia();
    virtual void StopMedia(ushort channelID);

private:
    virtual PIMediaSource GetMediaSource(ushort channelID);

private:
    UnsMediaSource      m_arrSource[MAX_IPC_NUM];
};

#endif // _UNS_ROBOT_MEDIA_SOURCE_H_

