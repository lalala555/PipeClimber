#include "ClientRobotMediaSource.h"

ClientRobotMediaSource::ClientRobotMediaSource(void)
{
}

ClientRobotMediaSource::~ClientRobotMediaSource(void)
{
}

void ClientRobotMediaSource::SetMediaSensitivity(ushort sencond)
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrSource[i].SetMediaSensitivity(sencond);
}
void ClientRobotMediaSource::SetStreamKeeping(bool keepingFlag)
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrSource[i].SetStreamKeeping(keepingFlag);
}

void ClientRobotMediaSource::SetRobotInfo(const char* robotID, int cameraNum)
{
    InitMediaStatus(robotID, cameraNum);
}

void ClientRobotMediaSource::SetConnectInterval(ushort connectIntervalMsec)
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrSource[i].SetConnectInterval(connectIntervalMsec);
}

void ClientRobotMediaSource::SetCBConnect(funcCBConnectIPC cbConnect, funcCBDisconnectIPC cbDisConnect, ulong dwUser)
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
        m_arrSource[i].SetCBConnect(cbConnect, cbDisConnect, dwUser);
}

ushort ClientRobotMediaSource::GetConsumerID(ushort channelID)
{
    if (channelID > MAX_IPC_NUM)
        return NULL;

    return m_arrSource[channelID - 1].GetConsumerID();
}

void ClientRobotMediaSource::StopMedia()
{
    for (int i = 0; i < m_MediaStatus.nCameraNum; ++i)
        m_arrSource[i].Stop();
    ResetMediaStatus();
}

PIMediaSource ClientRobotMediaSource::GetMediaSource(ushort channelID)
{
    if (channelID > MAX_IPC_NUM)
        return NULL;

    return &m_arrSource[channelID - 1];
}