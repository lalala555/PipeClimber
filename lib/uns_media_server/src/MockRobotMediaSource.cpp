#include "MockRobotMediaSource.h"

MockRobotMediaSource::MockRobotMediaSource(void)
{
}

MockRobotMediaSource::~MockRobotMediaSource(void)
{
}


void MockRobotMediaSource::SetMediaSensitivity(ushort sencond)
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrSource[i].SetMediaSensitivity(sencond);
}
void MockRobotMediaSource::SetStreamKeeping(bool keepingFlag)
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrSource[i].SetStreamKeeping(keepingFlag);
}

void MockRobotMediaSource::SetMediaChannelInfo(const TsMediaChannelInfo& channelInfo)
{
    if (channelInfo.nCameraNum > MAX_IPC_NUM)
        return ;

    InitMediaStatus(channelInfo.sRobotID, channelInfo.nCameraNum);
    for (int i = 0; i < channelInfo.nCameraNum; ++i)
        m_arrSource[i].SetIPCameraInfo(channelInfo.arrIPCameraInfo[i]);
}

void MockRobotMediaSource::StopMedia()
{
    for (int i = 0; i < m_MediaStatus.nCameraNum; ++i)
        m_arrSource[i].Stop();
    ResetMediaStatus();
}

PIMediaSource MockRobotMediaSource::GetMediaSource(ushort channelID)
{
    if (channelID > MAX_IPC_NUM)
        return NULL;

    return &m_arrSource[channelID - 1];
}