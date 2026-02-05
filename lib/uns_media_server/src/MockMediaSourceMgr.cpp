#include "MockMediaSourceMgr.h"
#include <memory.h>

MockMediaSourceMgr* MockMediaSourceMgr::GetInstance()
{
    static MockMediaSourceMgr mgr;
    return &mgr;
}

MockMediaSourceMgr::MockMediaSourceMgr(void)
{
    SetThreadName("MockMediaSourceMgr");
}

MockMediaSourceMgr::~MockMediaSourceMgr(void)
{
}

void MockMediaSourceMgr::SetMediaSensitivity(ushort sencond)
{
    m_robotMediaSource.SetMediaSensitivity(sencond);
}
void MockMediaSourceMgr::SetStreamKeeping(bool keepingFlag)
{
    m_robotMediaSource.SetStreamKeeping(keepingFlag);
}
void MockMediaSourceMgr::SetMediaChannelInfo(const TsMediaChannelInfo& channelInfo)
{
    m_robotMediaSource.SetMediaChannelInfo(channelInfo);
}

PIRobotMediaSource MockMediaSourceMgr::GetMediaSource(const char* robotID)
{
    return &m_robotMediaSource;
}

