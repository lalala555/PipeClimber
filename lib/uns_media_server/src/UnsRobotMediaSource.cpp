#include "UnsRobotMediaSource.h"
#include "USRError.h"

UnsRobotMediaSource::UnsRobotMediaSource(void)
{
	for (int i = 0; i < MAX_IPC_NUM; ++i)
		m_arrSource[i].SetRobotMediaSource(this);
}

UnsRobotMediaSource::~UnsRobotMediaSource(void)
{
}

void UnsRobotMediaSource::SetMediaSensitivity(ushort sencond)
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrSource[i].SetMediaSensitivity(sencond);
}
void UnsRobotMediaSource::SetStreamKeeping(bool keepingFlag)
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrSource[i].SetStreamKeeping(keepingFlag);
}

void UnsRobotMediaSource::EnableRtmp()
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrSource[i].EnableRtmp();
}

void UnsRobotMediaSource::RobotOnline(const TsRobotInfo& robotInfo)
{
    InitMediaStatus(robotInfo.sRobotID, robotInfo.nCameraNum);
    for (int i = 0; i < robotInfo.nCameraNum; ++i)
    {
        if (ENM_MEDIA_SOURCES_STATUS_IDLE != m_arrSource[i].GetStatus())
            m_arrSource[i].Stop();
    }
}

int UnsRobotMediaSource::StartMediaSource(const TsMediaSourceID& mediaSourceID, const TcUnsSocket& mediaSocket)
{
    if (mediaSourceID.nChannelID > MAX_IPC_NUM)
        return USR_ERR_SYS_BAD_PARAM;

    UnsMediaSource* pSource = &m_arrSource[mediaSourceID.nChannelID - 1];
    pSource->SetDataChannel(mediaSocket);
    pSource->SetMediaSourceID(mediaSourceID);

    //启动数据源连接
    pSource->Start();

    return USR_SUCCESS;
}
int UnsRobotMediaSource::StopMediaSource(const char* robotID)
{
    for (int i = 0; i < m_MediaStatus.nCameraNum; ++i)
        m_arrSource[i].Stop();
    ResetMediaStatus();
    return USR_SUCCESS;
}

void UnsRobotMediaSource::StopMedia()
{
    for (int i = 0; i < m_MediaStatus.nCameraNum; ++i)
        m_arrSource[i].Stop();
    ResetMediaStatus();
}


void UnsRobotMediaSource::StopMedia(ushort channelID)
{
    if (channelID > m_MediaStatus.nCameraNum)
        return;

    m_arrSource[channelID - 1].Stop();
}

PIMediaSource UnsRobotMediaSource::GetMediaSource(ushort channelID)
{
    if (channelID > MAX_IPC_NUM)
        return NULL;

    return &m_arrSource[channelID - 1];
}