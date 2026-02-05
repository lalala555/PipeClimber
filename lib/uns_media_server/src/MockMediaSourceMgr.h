#ifndef _MOCK_MEDIA_SOURCE_MGR_H_
#define _MOCK_MEDIA_SOURCE_MGR_H_

#include "IMediaSourceMgrV2.h"
#include "MockRobotMediaSource.h"

class MockMediaSourceMgr : public IMediaSourceMgrV2
{
private:
    MockMediaSourceMgr(void);

public:
    static MockMediaSourceMgr*	GetInstance();
    virtual ~MockMediaSourceMgr(void);

    virtual void SetMediaSensitivity(ushort sencond);
    virtual void SetStreamKeeping(bool keepingFlag);
    void SetMediaChannelInfo(const TsMediaChannelInfo& channelInfo);

private:
    MockMediaSourceMgr(const MockMediaSourceMgr&);
    virtual PIRobotMediaSource GetMediaSource(const char* robotID);

private:
    MockRobotMediaSource        m_robotMediaSource;
};
typedef MockMediaSourceMgr* PMockMediaSourceMgr;

#endif // _MOCK_MEDIA_SOURCE_MGR_H_

