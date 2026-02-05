#include "RemoteConsumerMgr.h"
#include "USRError.h"
#include "TcUnsTime.h"
#include <string.h>
#include "BaseLogger.h"

RemoteConsumerMgr::RemoteConsumerMgr()
    : TcUnsThread("RemoteConsumerMgr")
    , m_pMediaSourceMgr(NULL)
    , m_nCheckCount(0)
{
    m_arrWorkingConsumer.clear();
}

RemoteConsumerMgr::~RemoteConsumerMgr(void)
{
}

void RemoteConsumerMgr::SetMediaSourceMgr(PIMediaSourceMgrV2 pMediaSourceMgr)
{
    LOCK_UNSMUTEX(m_mutex);
    m_pMediaSourceMgr = pMediaSourceMgr;
}

int RemoteConsumerMgr::handleVideoRequest(const TsMediaSourceID& mediaSourceID, const TcUnsSocket& dataChannelSocket, unsigned short& consumerID)
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pMediaSourceMgr)
        return USR_ERR_SYS_NULL_POINTER;

    RemoteConsumer* pConsumer = GetUsableConsumer();
    if (NULL == pConsumer)
        return USR_ERR_SYS_MAX_CONNECTION_NUM;

    pConsumer->SetSocket(dataChannelSocket);
    pConsumer->SetMediaSourceID(mediaSourceID);

    int nRet = m_pMediaSourceMgr->InitMedia(mediaSourceID, pConsumer);
    if (USR_SUCCESS != nRet)
    {
        pConsumer->Reset();
        return nRet;
    }
    consumerID = pConsumer->GetConsumerID();
    m_arrWorkingConsumer.push_back(pConsumer);
    uns_printf("handleVideoRequest %s/%d/%d Consumer:%d %p\n", mediaSourceID.sRobotID, mediaSourceID.nChannelID, mediaSourceID.nStreamID, pConsumer->GetConsumerID(), pConsumer);

    TcUnsThread::Start();

    return USR_SUCCESS;
}

int RemoteConsumerMgr::handleVideoClose(const int p_nConsumerID)
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pMediaSourceMgr)
        return USR_ERR_SYS_NULL_POINTER;

    PRemoteConsumerVec::iterator iter = m_arrWorkingConsumer.begin();
    while ( iter != m_arrWorkingConsumer.end() )
    {
        if ( (*iter)->GetConsumerID() != p_nConsumerID )
        {
            ++iter;
            continue;
        }

        m_pMediaSourceMgr->UninitMedia((*iter)->GetMediaSourceID(), p_nConsumerID);
        const TsMediaSourceID mediaSourceID = (*iter)->GetMediaSourceID();
        uns_printf("handleVideoClose %s/%d/%d Consumer:%d %p\n", mediaSourceID.sRobotID, mediaSourceID.nChannelID, mediaSourceID.nStreamID, (*iter)->GetConsumerID(), *iter);
        (*iter)->Reset();
        m_arrWorkingConsumer.erase(iter);
        break;
    }

    return USR_SUCCESS;
}

int RemoteConsumerMgr::StartTalkback(int consumerID)
{
    LOCK_UNSMUTEX(m_mutex);
    PRemoteConsumerVec::iterator iter = m_arrWorkingConsumer.begin();
    for (; iter != m_arrWorkingConsumer.end(); ++iter)
    {
        if ((*iter)->GetConsumerID() != consumerID)
            continue;
        break;
    }
    if (iter == m_arrWorkingConsumer.end())
        return USR_ERR_SYS_NOT_FOUND;

    return (*iter)->StartTalkback();
}
int RemoteConsumerMgr::StopTalkback(int consumerID)
{
    LOCK_UNSMUTEX(m_mutex);
    PRemoteConsumerVec::iterator iter = m_arrWorkingConsumer.begin();
    for (; iter != m_arrWorkingConsumer.end(); ++iter)
    {
        if ((*iter)->GetConsumerID() != consumerID)
            continue;
        break;
    }
    if (iter == m_arrWorkingConsumer.end())
        return USR_ERR_SYS_NOT_FOUND;

    return (*iter)->StopTalkback();
}

int RemoteConsumerMgr::handleStartAudio(const int p_nConsumerID)
{
    return USR_SUCCESS;
}

int RemoteConsumerMgr::handleStopAudio(const int p_nConsumerID)
{
    return USR_SUCCESS;
}


bool RemoteConsumerMgr::BeforeThreadStart()
{
    return true;
}

bool RemoteConsumerMgr::AfterThreadStop()
{
    LOCK_UNSMUTEX(m_mutex);
    PRemoteConsumerVec::iterator iter = m_arrWorkingConsumer.begin();
    while (iter != m_arrWorkingConsumer.end())
    {
        RecoveryConsumer(*iter);
        iter = m_arrWorkingConsumer.erase(iter);
    }
    return true;
}

int RemoteConsumerMgr::Thread()
{
    const char* robotID = GetUnusableRobot();
    if (NULL == robotID)
    {
        //约3秒检查一次
        if (m_nCheckCount <= 150)	//20 ms * 150 = 3 s
        {
            m_nCheckCount++;
            TcUnsTime::Wait(20);
            return USR_SUCCESS;
        }
    }

    m_nCheckCount = 0;

    LOCK_UNSMUTEX(m_mutex);
    PRemoteConsumerVec::iterator iter = m_arrWorkingConsumer.begin();
    while (iter != m_arrWorkingConsumer.end())
    {
        if (NULL != robotID)
        {
            if (0 == strcmp((*iter)->GetMediaSourceID().sRobotID, robotID) )
            {
                RecoveryConsumer(*iter);
                iter = m_arrWorkingConsumer.erase(iter);
                continue;
            }
        }

        if (ENM_CONSUMER_ERROR != (*iter)->GetStatus())
        {
            ++iter;
            continue;
        }

        RecoveryConsumer(*iter);
        iter = m_arrWorkingConsumer.erase(iter);
    }

    return USR_SUCCESS;
}

void RemoteConsumerMgr::RecoveryConsumer(IMediaConsumer* mediaConsumer)
{
    if (NULL == mediaConsumer)
        return ;

    const TsMediaSourceID mediaSourceID = mediaConsumer->GetMediaSourceID();
    uns_printf("RecoveryConsumer %s/%d/%d Consumer:%d %p\n", mediaSourceID.sRobotID, mediaSourceID.nChannelID, mediaSourceID.nStreamID, mediaConsumer->GetConsumerID(), mediaConsumer);
    m_pMediaSourceMgr->UninitMedia(mediaConsumer->GetMediaSourceID(), mediaConsumer->GetConsumerID());
    mediaConsumer->Reset();
}

const char* RemoteConsumerMgr::GetUnusableRobot()
{
    return NULL;
}