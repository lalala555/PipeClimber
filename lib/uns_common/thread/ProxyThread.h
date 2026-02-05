#ifndef _PROXY_THREAD_H_
#define _PROXY_THREAD_H_

#include "TcUnsThread.h"
#include "TcUnsMutex.h"
#include "UsrCommonConst.h"


typedef int (*ThreadFunc)(ulong dwUser);

class ProxyThread : public TcUnsThread
{
public:
    ProxyThread(ThreadFunc runFunc, ulong dwUser, const char* threadName = NULL);
    ~ProxyThread();

private:
    virtual int Thread();

    ThreadFunc				m_Func;
    ulong                   m_dwUser;
};

typedef ProxyThread*    PProxyThread;

#endif //_PROXY_THREAD_H_
