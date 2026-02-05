#ifndef _UNS_ROADBASE_S2E_MGR_H_
#define _UNS_ROADBASE_S2E_MGR_H_

#include "TcUnsThread.h"
#include "UnsRoadbaseS2ESession.h"
#include "UnsSocketReadSelect.h"

class UnsRoadbaseS2EMgr : public TcUnsThread
{
public:
    friend class UnsRoadbaseS2ESession;

    UnsRoadbaseS2EMgr(void);
    virtual ~UnsRoadbaseS2EMgr(void);

    int Init(const TcInetAddr& unsAddr);
    void Uninit();

    int AddRoadbaseS2E(const TsRoadbaseS2E& roadbaseS2E);
    int SetRoadbaseS2E(const TsRoadbaseS2E& roadbaseS2E);
    int DelRoadbaseS2E(ushort s2eID);
    
private:
    virtual bool AfterThreadStop();
    virtual int Thread();

    int CheckS2ESession(const INT64& currMsec);
private:
    //以下三个接口统一在 UnsRoadbaseS2ESession.cpp 的逻辑中调用
    TcInetAddr& GetUnsAddr();
    int AddToSelectWrite(SOCKETHANDLE socket, PUnsRoadbaseS2ESession s2e);
    int ModifyToSelectRead(SOCKETHANDLE socket, PUnsRoadbaseS2ESession s2e);
    int RmSelect(SOCKETHANDLE socket);

    UnsRoadbaseS2EMgr(const UnsRoadbaseS2EMgr& p_objUnsRoadbaseS2EMgr);
    UnsRoadbaseS2EMgr& operator=(const UnsRoadbaseS2EMgr& p_objUnsRoadbaseS2EMgr);

private:
    TcUnsMutex                      m_mutex;                //SessionMap的资源锁
    TcInetAddr                      m_unsAddr;              //服务器地址
    PUnsRoadbaseS2ESessionMap       m_s2eSessionMap;        //路基转换器
    UnsSocketReadSelect             m_socketSelect;         //网络事件监听
    SocketS2ESessionV2Map           m_socketS2ESessionMap;  //socket <-> 路基转换器
};

#endif //_UNS_ROADBASE_S2E_MGR_H_