#include "ProxyThread.h"
#include "USRError.h"

ProxyThread::ProxyThread(ThreadFunc runFunc, ulong dwUser, const char* threadName)
    : TcUnsThread(threadName)
    , m_Func(runFunc)
    , m_dwUser(dwUser)
{
}

ProxyThread::~ProxyThread(void)
{
}

int ProxyThread::Thread()
{
    if (NULL == m_Func)
        return USR_ERR_SYS_NULL_POINTER;

    return m_Func(m_dwUser);
}