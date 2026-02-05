#include "RtspRobotMediaSource.h"
#include "USRError.h"

RtspRobotMediaSource::RtspRobotMediaSource(void)
{
	for (int i = 0; i < MAX_IPC_NUM; ++i)
		m_arrSource[i].SetRobotMediaSource(this);
}

RtspRobotMediaSource::~RtspRobotMediaSource(void)
{
}

void RtspRobotMediaSource::SetMediaSensitivity(ushort sencond)
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrSource[i].SetMediaSensitivity(sencond);
}
void RtspRobotMediaSource::SetStreamKeeping(bool keepingFlag)
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrSource[i].SetStreamKeeping(keepingFlag);
}

void RtspRobotMediaSource::SetMediaChannelInfo(const TsMediaChannelInfo& channelInfo)
{
    if (channelInfo.nCameraNum > MAX_IPC_NUM)
        return ;

    InitMediaStatus(channelInfo.sRobotID, channelInfo.nCameraNum);
    for (int i = 0; i < channelInfo.nCameraNum; ++i)
        m_arrSource[i].SetIPCameraInfo(channelInfo.arrIPCameraInfo[i]);
}

void RtspRobotMediaSource::StopMedia()
{
    for (int i = 0; i < m_MediaStatus.nCameraNum; ++i)
        m_arrSource[i].Stop();
    ResetMediaStatus();
}

int RtspRobotMediaSource::Snapshot(ushort channelID, const char* file)
{
    if (channelID == 0 || channelID > MAX_IPC_NUM)
        return USR_ERR_SYS_BAD_PARAM;

    return m_arrSource[channelID - 1].Snapshot(file);
}

PIMediaSource RtspRobotMediaSource::GetMediaSource(ushort channelID)
{
    if (channelID > MAX_IPC_NUM)
        return NULL;

    return &m_arrSource[channelID - 1];
}
