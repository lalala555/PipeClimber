#include "ProxyRobotSnapshotConsumerMgr.h"
#include "USRError.h"

ProxyRobotSnapshotConsumerMgr* ProxyRobotSnapshotConsumerMgr::GetInstance()
{
    static ProxyRobotSnapshotConsumerMgr mgr;
    return &mgr;
}

ProxyRobotSnapshotConsumerMgr::ProxyRobotSnapshotConsumerMgr(void)
    : m_mediaSourceMgr(NULL)
{
}

ProxyRobotSnapshotConsumerMgr::~ProxyRobotSnapshotConsumerMgr(void)
{
    PProxyRobotSnapshotConsumerVec::iterator iter = m_proxyRobotConsumerVec.begin();
    while (iter != m_proxyRobotConsumerVec.end())
    {
        PProxyRobotSnapshotConsumer pConsumer = *iter;
        m_proxyRobotConsumerVec.erase(iter++);

        delete pConsumer;
    }

    iter = m_idleProxyRobotConsumerVec.begin();
    while (iter != m_idleProxyRobotConsumerVec.end())
    {
        PProxyRobotSnapshotConsumer pConsumer = *iter;
        m_idleProxyRobotConsumerVec.erase(iter++);

        delete pConsumer;
    }
}

void ProxyRobotSnapshotConsumerMgr::SetMediaSourceMgr(PIMediaSourceMgrV2 mediaSourceMgr)
{
    if (NULL != m_mediaSourceMgr)
        return ;

    m_mediaSourceMgr = mediaSourceMgr;
}

int ProxyRobotSnapshotConsumerMgr::StartRobotSnapshot(const char* robotID, ushort channelNum)
{
    LOCK_UNSMUTEX(m_mutex);
    PProxyRobotSnapshotConsumer pConsumer = NULL;
    PProxyRobotSnapshotConsumerVec::iterator iter = m_idleProxyRobotConsumerVec.begin();
    if (iter != m_idleProxyRobotConsumerVec.end())
    {
        pConsumer = *iter;
        m_idleProxyRobotConsumerVec.erase(iter);
    }
    else
    {
        pConsumer = new ProxyRobotSnapshotConsumer();
        pConsumer->SetMediaSourceMgr(m_mediaSourceMgr);
    }

    pConsumer->SetRobotID(robotID, channelNum);
    pConsumer->StartSnapshotConsume();

    m_proxyRobotConsumerVec.push_back(pConsumer);
    return USR_SUCCESS;
}

int ProxyRobotSnapshotConsumerMgr::StopRobotSnapshot(const char* robotID)
{
    LOCK_UNSMUTEX(m_mutex);
    PProxyRobotSnapshotConsumer pConsumer = NULL;
    PProxyRobotSnapshotConsumerVec::iterator iter = m_proxyRobotConsumerVec.begin();
    for ( ; iter != m_proxyRobotConsumerVec.end(); ++iter )
    {
        pConsumer = *iter;
        if (0 != strcmp(robotID, pConsumer->GetRobotID()))
            continue;

        pConsumer->StopSnapshotConsume();
        pConsumer->Reset();

        m_proxyRobotConsumerVec.erase(iter);
        m_idleProxyRobotConsumerVec.push_back(pConsumer);
        break;
    }

    return USR_SUCCESS;
}

int ProxyRobotSnapshotConsumerMgr::Snapshot(const TsMediaSourceID& mediaSourceID, TsMediaFrame& mediaFrame)
{
    LOCK_UNSMUTEX(m_mutex);
    PProxyRobotSnapshotConsumer pConsumer = NULL;
    PProxyRobotSnapshotConsumerVec::iterator iter = m_proxyRobotConsumerVec.begin();
    for ( ; iter != m_proxyRobotConsumerVec.end(); ++iter )
    {
        if (0 != strcmp(mediaSourceID.sRobotID, (*iter)->GetRobotID()))
            continue;

        pConsumer = *iter;
        break;
    }

    if (NULL == pConsumer)
        return USR_ERR_DVS_NOT_READY;

    return pConsumer->Snapshot(mediaSourceID.nChannelID, mediaSourceID.nStreamID, mediaFrame);
}

int ProxyRobotSnapshotConsumerMgr::ReleaseSnapshot(const TsMediaSourceID& mediaSourceID)
{
    LOCK_UNSMUTEX(m_mutex);
    PProxyRobotSnapshotConsumer pConsumer = NULL;
    PProxyRobotSnapshotConsumerVec::iterator iter = m_proxyRobotConsumerVec.begin();
    for ( ; iter != m_proxyRobotConsumerVec.end(); ++iter )
    {
        if (0 != strcmp(mediaSourceID.sRobotID, (*iter)->GetRobotID()))
            continue;

        pConsumer = *iter;
        break;
    }

    if (NULL == pConsumer)
        return USR_ERR_DVS_NOT_READY;

    return pConsumer->ReleaseSnapshot(mediaSourceID.nChannelID, mediaSourceID.nStreamID);
}