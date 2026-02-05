#include "RtspMediaSourceMgrV2.h"
#include "RtspRobotMediaSource.h"
#include "USRError.h"

RtspMediaSourceMgrV2* RtspMediaSourceMgrV2::GetInstance()
{
    static RtspMediaSourceMgrV2 mgr;
    return &mgr;
}

RtspMediaSourceMgrV2::RtspMediaSourceMgrV2(void)
{
    m_MediaSource = new RtspRobotMediaSource();
    m_MediaSource->SetMediaSensitivity(10);   //默认10秒无数据断流
    m_MediaSource->SetStreamKeeping(true);    //默认保持流
    m_MediaSource->SetMediaSourceMgr(this);
}

RtspMediaSourceMgrV2::~RtspMediaSourceMgrV2(void)
{
}

void RtspMediaSourceMgrV2::SetMediaSensitivity(ushort sencond)
{
    m_MediaSource->SetMediaSensitivity(sencond);
}
void RtspMediaSourceMgrV2::SetStreamKeeping(bool keepingFlag)
{
    m_MediaSource->SetStreamKeeping(keepingFlag);
}

void RtspMediaSourceMgrV2::SetMediaChannelInfo(const TsMediaChannelInfo& channelInfo)
{
    m_MediaSource->SetMediaSensitivity(m_nMediaSensitivity);
    m_MediaSource->SetMediaChannelInfo(channelInfo);
}

int RtspMediaSourceMgrV2::Snapshot(ushort channelID, const char* file)
{
    return m_MediaSource->Snapshot(channelID, file);
}

PIRobotMediaSource RtspMediaSourceMgrV2::GetMediaSource(const char* robotID)
{
    if (NULL == robotID)
        return NULL;

    if (0 != strcmp(robotID, m_MediaSource->GetRobotID()))
        return NULL;

    return m_MediaSource;
}