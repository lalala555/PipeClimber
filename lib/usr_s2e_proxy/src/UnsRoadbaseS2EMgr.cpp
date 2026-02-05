#include "UnsRoadbaseS2EMgr.h"
#include "TcUnsTime.h"
#include "USRError.h"
#include "TcUnsMutex.h"
#include "UnsOutputDebug.h"
//#include "BaseLogger.h"

UnsRoadbaseS2EMgr::UnsRoadbaseS2EMgr(void)
    : TcUnsThread("UnsRoadbaseS2EMgr")
{
}

UnsRoadbaseS2EMgr::~UnsRoadbaseS2EMgr(void)
{
}

int UnsRoadbaseS2EMgr::Init(const TcInetAddr& unsAddr)
{
    m_unsAddr = unsAddr;
    TcUnsThread::SetRunInterval(10);
    return USR_SUCCESS;
}

void UnsRoadbaseS2EMgr::Uninit()
{
    LOCK_UNSMUTEX(m_mutex);
    PUnsRoadbaseS2ESessionMap::iterator iter = m_s2eSessionMap.begin();
    while ( iter != m_s2eSessionMap.end() )
    {
        PUnsRoadbaseS2ESession pS2E = iter->second;
        m_s2eSessionMap.erase(iter++);
        delete pS2E;
        pS2E = NULL;
    }
}

bool UnsRoadbaseS2EMgr::AfterThreadStop()
{
    LOCK_UNSMUTEX(m_mutex);
    PUnsRoadbaseS2ESessionMap::iterator iter = m_s2eSessionMap.begin();
    for ( ; iter != m_s2eSessionMap.end(); ++iter)
        iter->second->Disconnect();

    return TcUnsThread::AfterThreadStop();
}

int UnsRoadbaseS2EMgr::Thread()
{
    INT64 nCurrMesc = TcUnsTime::GetUpTimeMesc(); //< 统一获取时间，避免每个S2E都获取
    int nRet = CheckS2ESession(nCurrMesc);
    if ( USR_SUCCESS != nRet)
        return nRet; //仅在没有路基转换器时，返回 USR_ERR_THREAD_STOP

    TsSocketEventSet eventSet[256];
    int nTimeoutMsec = 10;
    int nCount = m_socketSelect.wait(eventSet, 256, nTimeoutMsec);
    for (int i = 0; i < nCount; ++i)
    {
        SocketS2ESessionV2Map::iterator iter = m_socketS2ESessionMap.find(eventSet[i].hSocket);
        if (m_socketS2ESessionMap.end() == iter)
            continue;

        LOCK_UNSMUTEX(m_mutex);
        iter->second->HandleEvent(eventSet[i], nCurrMesc);
    }
    return USR_SUCCESS;
}

int UnsRoadbaseS2EMgr::CheckS2ESession(const INT64& currMsec)
{
    LOCK_UNSMUTEX(m_mutex);
    if (m_s2eSessionMap.empty())
        return USR_ERR_THREAD_STOP;
    PUnsRoadbaseS2ESessionMap::iterator iter = m_s2eSessionMap.begin();
    while (iter != m_s2eSessionMap.end())
    {
        int nRet = iter->second->CheckSession(currMsec);
        if (UnsRoadbaseS2ESession::ENM_S2E_IDLE == iter->second->GetS2EStatus())
        {
            PUnsRoadbaseS2ESession pS2E = iter->second;
            m_s2eSessionMap.erase(iter++);
            delete pS2E;
            pS2E = NULL;
            continue;
        }
        ++iter;
    }
    return USR_SUCCESS;
}

TcInetAddr& UnsRoadbaseS2EMgr::GetUnsAddr()
{
    return m_unsAddr;
}

int UnsRoadbaseS2EMgr::AddToSelectWrite(SOCKETHANDLE socket, PUnsRoadbaseS2ESession s2e)
{
    m_socketSelect.addToWrite(socket, EPOLLET);
    m_socketS2ESessionMap.insert(std::make_pair(socket, s2e));
    //unsOutputDebug("%d %s socket:%d\n", __LINE__, __FUNCTION__, socket);
    return USR_SUCCESS;
}

int UnsRoadbaseS2EMgr::ModifyToSelectRead(SOCKETHANDLE socket, PUnsRoadbaseS2ESession s2e)
{
    m_socketSelect.addToRead(socket, EPOLLET, true);
    //unsOutputDebug("%d %s socket:%d\n", __LINE__, __FUNCTION__, socket);
    return USR_SUCCESS;
}

int UnsRoadbaseS2EMgr::RmSelect(SOCKETHANDLE socket)
{
    m_socketSelect.remove(socket);
    m_socketS2ESessionMap.find(socket);
    m_socketS2ESessionMap.erase(socket);
    //unsOutputDebug("%d %s socket:%d\n", __LINE__, __FUNCTION__, socket);
    return USR_SUCCESS;
}

int UnsRoadbaseS2EMgr::AddRoadbaseS2E(const TsRoadbaseS2E& roadbaseS2E)
{
    LOCK_UNSMUTEX(m_mutex);
    PUnsRoadbaseS2ESessionMap::iterator iter = m_s2eSessionMap.find(roadbaseS2E.nS2EID);
    if (m_s2eSessionMap.end() == iter)
    {
        UnsRoadbaseS2ESession* pS2eSession = new UnsRoadbaseS2ESession();
        pS2eSession->Init(this, roadbaseS2E);
        m_s2eSessionMap.insert(std::make_pair(roadbaseS2E.nS2EID, pS2eSession));
        unsOutputDebug("%d %s \n", __LINE__, __FUNCTION__);
    }
    else
    {
        if (!roadbaseS2E.nProxyEnable)  //失能代理
        {
            DelRoadbaseS2E(roadbaseS2E.nS2EID);
            return USR_SUCCESS;
        }
        unsOutputDebug("%d %s ", __LINE__, __FUNCTION__);
        iter->second->SetS2E(roadbaseS2E);
    }
    
    TcUnsThread::Start();
    return USR_SUCCESS;
}

int UnsRoadbaseS2EMgr::SetRoadbaseS2E(const TsRoadbaseS2E& roadbaseS2E)
{
    return AddRoadbaseS2E(roadbaseS2E);
}

int UnsRoadbaseS2EMgr::DelRoadbaseS2E(ushort s2eID)
{
    LOCK_UNSMUTEX(m_mutex);
    PUnsRoadbaseS2ESessionMap::iterator iter = m_s2eSessionMap.find(s2eID);
    if (iter == m_s2eSessionMap.end())
        return USR_SUCCESS;
    
    return iter->second->DelS2E();
}

