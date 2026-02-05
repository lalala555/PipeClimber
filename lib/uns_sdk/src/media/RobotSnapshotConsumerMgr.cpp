#include "RobotSnapshotConsumerMgr.h"
#include "RtspMediaSourceMgrV2.h"
#include "TcUnsTime.h"
#include "USRError.h"
#include "RobotMediaProxy.h"

RobotSnapshotConsumerMgr* RobotSnapshotConsumerMgr::GetInstance()
{
    static RobotSnapshotConsumerMgr mgr;
    return &mgr;
}

RobotSnapshotConsumerMgr::RobotSnapshotConsumerMgr(void)
    : m_pMediaSourceMgr(NULL)
    , m_nMediaMode(0)
{
}

RobotSnapshotConsumerMgr::~RobotSnapshotConsumerMgr(void)
{
}

int RobotSnapshotConsumerMgr::Init(const char* robotID, short mode)
{
    strcpy(m_robotID, robotID);
    m_nMediaMode = mode;
    if (2 != m_nMediaMode)
        m_pMediaSourceMgr = RtspMediaSourceMgrV2::GetInstance();

    return USR_SUCCESS;
}
void RobotSnapshotConsumerMgr::Uninit()
{
    for (int i = 0; i < MAX_IPC_NUM; ++i)
    {
        IMediaConsumer* pConsumer = &m_arrConsumer[i];
        if (ENM_CONSUMER_IDLE == pConsumer->GetStatus())
            continue;

        m_pMediaSourceMgr->UninitMedia(pConsumer->GetMediaSourceID(), pConsumer->GetConsumerID());
        pConsumer->Reset();
    }
}

void RobotSnapshotConsumerMgr::SetMediaSourceMgr(PIMediaSourceMgrV2 pMediaSourceMgr)
{
    m_pMediaSourceMgr = pMediaSourceMgr;
}

int RobotSnapshotConsumerMgr::Snapshot(unsigned short channelID, unsigned short streamID, TsMediaFrame& mediaFrame, unsigned short timeout)
{
    if (2 == m_nMediaMode)
        return RobotMediaProxy::GetInstance()->Snapshot(channelID, streamID, mediaFrame, timeout);

    TsMediaSourceID mediaSourceID;
    strcpy(mediaSourceID.sRobotID, m_robotID);
    mediaSourceID.nChannelID = channelID;
    mediaSourceID.nStreamID = streamID;

    RobotSnapshotConsumer* pConsumer = &m_arrConsumer[mediaSourceID.nChannelID - 1];
    if (ENM_CONSUMER_READY > pConsumer->GetStatus())
    {
        m_pMediaSourceMgr->UninitMedia(pConsumer->GetMediaSourceID(), pConsumer->GetConsumerID());
        pConsumer->Reset();
    }

    if (ENM_CONSUMER_IDLE == pConsumer->GetStatus())
    {
        pConsumer->SetMediaSourceID(mediaSourceID);
        pConsumer->Ready();
        int nRet = m_pMediaSourceMgr->InitMedia(mediaSourceID, pConsumer);
        if ( USR_SUCCESS != nRet)
            return nRet;
    }

    int nRet = pConsumer->Snapshot(mediaFrame, timeout);
    if ( USR_SUCCESS != nRet)
        return nRet;

    return USR_SUCCESS;
}
