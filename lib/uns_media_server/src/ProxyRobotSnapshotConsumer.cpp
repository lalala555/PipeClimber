#include "ProxyRobotSnapshotConsumer.h"
#include "USRError.h"

ProxyRobotSnapshotConsumer::ProxyRobotSnapshotConsumer(void)
    : m_mediaSourceMgr(NULL)
{
    Reset();
}

ProxyRobotSnapshotConsumer::~ProxyRobotSnapshotConsumer(void)
{
}

void ProxyRobotSnapshotConsumer::SetMediaSourceMgr(PIMediaSourceMgrV2 mediaSourceMgr)
{
    m_mediaSourceMgr = mediaSourceMgr;
}

void ProxyRobotSnapshotConsumer::SetRobotID(const char* robotID, ushort channelNum)
{
    strcpy(m_szRobotID, robotID);
    m_nChannelNum = channelNum;
}
char* ProxyRobotSnapshotConsumer::GetRobotID()
{
    return m_szRobotID;
}
void ProxyRobotSnapshotConsumer::Reset()
{
    UNS_ZERO(m_szRobotID);
    m_nChannelNum = 0;
}

int ProxyRobotSnapshotConsumer::StartSnapshotConsume()
{
    if (NULL == m_mediaSourceMgr)
        return USR_ERR_SYS_NOT_READY;

    TsMediaSourceID mediaSourceID;
    UNS_ZERO(mediaSourceID);
    strcpy(mediaSourceID.sRobotID, m_szRobotID);
    for (int i = 0; i < m_nChannelNum; ++i)
    {
        mediaSourceID.nChannelID = i + 1;
        m_arrConsumer[i].SetMediaSourceID(mediaSourceID);
        m_arrConsumer[i].Ready();
        m_mediaSourceMgr->InitMedia(mediaSourceID, &m_arrConsumer[i]);
    }
    return USR_SUCCESS;
}
void ProxyRobotSnapshotConsumer::StopSnapshotConsume()
{
    if (NULL == m_mediaSourceMgr)
        return ;

    TsMediaSourceID mediaSourceID;
    UNS_ZERO(mediaSourceID);
    strcpy(mediaSourceID.sRobotID, m_szRobotID);
    for (int i = 0; i < m_nChannelNum; ++i)
    {
        mediaSourceID.nChannelID = i + 1;
        m_mediaSourceMgr->UninitMedia(mediaSourceID, m_arrConsumer[i].GetConsumerID());
        m_arrConsumer[i].Reset();
    }
}

int ProxyRobotSnapshotConsumer::Snapshot(ushort channelID, ushort streamID, TsMediaFrame& mediaFrame)
{
    if (0 == channelID || channelID > m_nChannelNum)
        return USR_ERR_SYS_BAD_PARAM;

    return m_arrConsumer[channelID - 1].Snapshot(mediaFrame, 3);
}

int ProxyRobotSnapshotConsumer::ReleaseSnapshot(ushort channelID, ushort streamID)
{
    if (0 == channelID || channelID > m_nChannelNum)
        return USR_ERR_SYS_BAD_PARAM;

    return m_arrConsumer[channelID - 1].ReleaseSnapshot();
}