#include "ClientConsumerMgr.h"
#include "USRError.h"

ClientConsumerMgr* ClientConsumerMgr::GetInstance()
{
    static ClientConsumerMgr obj;
    return &obj;
}
ClientConsumerMgr::ClientConsumerMgr(void)
{
}

ClientConsumerMgr::~ClientConsumerMgr(void)
{
}

int ClientConsumerMgr::InitPlayer(ulong playWnd)
{
    LOCK_UNSMUTEX(m_mutex);
    PClientConsumer pConsumer = NULL;
    for (int i = 0; i < MAX_CLIENT_CONSUMER; ++i)
    {
        pConsumer = &m_arrConsumer[i];
        if (ENM_CONSUMER_ERROR == pConsumer->GetStatus())
            pConsumer->Reset();

        if (ENM_CONSUMER_IDLE != pConsumer->GetStatus())
            continue;

        pConsumer->OpenPlayer(playWnd);
        m_ConsumerMap.insert(std::make_pair(pConsumer->GetConsumerID(), pConsumer));
        return pConsumer->GetConsumerID();
    }
    return USR_ERR_DVS_USED;
}

void ClientConsumerMgr::UninitPlayer(int playID)
{
    LOCK_UNSMUTEX(m_mutex);
    PClientConsumerMap::iterator iter = m_ConsumerMap.find(playID);
    if (m_ConsumerMap.end() == iter)
        return ;

    iter->second->Reset();
    m_ConsumerMap.erase(iter);
}

PClientConsumer ClientConsumerMgr::GetMediaConsumer(int playID)
{
    LOCK_UNSMUTEX(m_mutex);
    PClientConsumerMap::iterator iter = m_ConsumerMap.find(playID);
    if (m_ConsumerMap.end() == iter)
        return NULL;

    return iter->second;
}

PClientConsumer ClientConsumerMgr::GetBackupConsumer(ushort channelID)
{
    if (channelID <= 0 || channelID > MAX_IPC_NUM)
        return NULL;

    return &m_arrBackupCunsumer[channelID - 1];
}
