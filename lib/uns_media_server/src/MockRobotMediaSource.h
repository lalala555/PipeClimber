#ifndef _MOCKROBOTMEDIASOURCE_H_
#define _MOCKROBOTMEDIASOURCE_H_

#include "IRobotMediaSource.h"
#include "MockMediaSource.h"

class MockRobotMediaSource : public IRobotMediaSource
{
public:
    MockRobotMediaSource(void);
    virtual ~MockRobotMediaSource(void);

    virtual void SetMediaSensitivity(ushort sencond);
    virtual void SetStreamKeeping(bool keepingFlag);

    void SetMediaChannelInfo(const TsMediaChannelInfo& channelInfo);
    virtual void StopMedia();

private:
    virtual PIMediaSource GetMediaSource(ushort channelID);

private:
    MockRobotMediaSource(const MockRobotMediaSource& p_objMockRobotMediaSource);
    MockRobotMediaSource& operator=(const MockRobotMediaSource& p_objMockRobotMediaSource);

private:
    MockMediaSource         m_arrSource[MAX_IPC_NUM];
};

#endif //_MOCKROBOTMEDIASOURCE_H_