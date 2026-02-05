#include "TcUnsThread.h"
#include "USRError.h"
#include "TcUnsTime.h"
#include <stdio.h>

#if (defined WIN32 || defined _WIN32_WCE)
    #ifndef _WIN32_WCE
        #include <process.h>
    #endif // _WIN32_WCE
#else
    #include <sys/time.h>
    #include <time.h>
    #include <stdlib.h>
    #include <memory.h>
    #include <sys/prctl.h>
#endif

TcUnsThread::TcUnsThread(const char* p_szThreadName)
    : m_retval(0)
    , m_bMutexInit(false)
    , m_bRunning(false)
    , m_bActive(false)
    , m_threadid(0)
    , m_nRunInterval(0)
#if (defined WIN32 || defined _WIN32_WCE)
    , m_threadhandle(0)
#endif
{
    SetThreadName(p_szThreadName);
}

TcUnsThread::~TcUnsThread()
{
    Kill();
}

void TcUnsThread::SetThreadName(const char* p_szThreadName)
{
    if (NULL == p_szThreadName)
        return ;

    int nLen = strlen(p_szThreadName);
    if (nLen > MAX_THREAD_NAME_LEN - 1 )
        nLen = MAX_THREAD_NAME_LEN - 1;

    strncpy(m_szThreadName, p_szThreadName, nLen);
    m_szThreadName[nLen] = '\0';
}

const char* TcUnsThread::GetThreadName()const
{
    return m_szThreadName;
}

unsigned int TcUnsThread::GetThreadID()
{
    return (unsigned int)m_threadid;
}

void TcUnsThread::SetRunInterval(const uint p_nRunInterval)
{
    m_runningmutex.pri_Lock();
    m_nRunInterval = p_nRunInterval;
    m_runningmutex.pri_Unlock();
}

bool TcUnsThread::BeforeThreadStart()
{
    return true;
}

bool TcUnsThread::Start()
{
    if (!m_bMutexInit)
    {
        if (!m_runningmutex.IsInitialized())
        {
            if (m_runningmutex.Init() < 0)
                return false;
        }
        if (!m_continuemutex.IsInitialized())
        {
            if (m_continuemutex.Init() < 0)
                return false;
        }
        if (!m_continuemutex2.IsInitialized())
        {
            if (m_continuemutex2.Init() < 0)
                return false;
        }
        m_bMutexInit = true;
    }

    m_continuemutex.pri_Lock();
    m_runningmutex.pri_Lock();
    if (m_bRunning)
    {
        m_runningmutex.pri_Unlock();
        m_continuemutex.pri_Unlock();
        return true;
    }
    m_runningmutex.pri_Unlock();

    if (!BeforeThreadStart())
    {
        m_continuemutex.pri_Unlock();
        return false;
    }

    m_bActive = true;
#if (defined WIN32 || defined _WIN32_WCE)
#ifndef _WIN32_WCE
    m_threadhandle = (HANDLE)_beginthreadex(NULL, 0, TheThread, this, 0, &m_threadid);
#else
    m_threadhandle = CreateThread(NULL, 0, TheThread, this, 0, &m_threadid);
#endif // _WIN32_WCE
    if (m_threadhandle == NULL)
#else
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

    int status = pthread_create(&m_threadid, &attr, TheThread, this);
    pthread_attr_destroy(&attr);
    if (status != 0)
#endif

    {
        m_continuemutex.pri_Unlock();
        return false;
    }

    /* Wait until 'running' is set */

    m_runningmutex.pri_Lock();
    //printf("Thread: %s Start.\n", m_szThreadName);
    while (!m_bRunning)
    {
        m_runningmutex.pri_Unlock();

#if (defined WIN32 || defined _WIN32_WCE)
        Sleep(1);
#else
        struct timespec req, rem;

        req.tv_sec = 0;
        req.tv_nsec = 1000000;
        nanosleep(&req, &rem);
#endif

        m_runningmutex.pri_Lock();
    }
    m_runningmutex.pri_Unlock();

    m_continuemutex.pri_Unlock();

    m_continuemutex2.pri_Lock();
    m_continuemutex2.pri_Unlock();

    return true;
}

bool TcUnsThread::Stop(unsigned int p_nDelayTime, unsigned int p_nCycleIndex)
{
    m_bActive = false;
    unsigned int nWait = p_nDelayTime / p_nCycleIndex;
    int count = 0;
    while (IsRunning())
    {
        if (count >= p_nCycleIndex)
            break;

        TcUnsTime::Wait(nWait);
        count++;
    }
    if (!IsRunning())
        return true;

    Kill();
    m_runningmutex.pri_Lock();
    AfterThreadStop();
    m_runningmutex.pri_Unlock();
    return true;
}


bool TcUnsThread::AfterThreadStop()
{
    return true;
}

int TcUnsThread::Kill()
{
    //printf("%s line=%d\n", __FUNCTION__, __LINE__);
    m_continuemutex.pri_Lock();
    m_runningmutex.pri_Lock();
    if (!m_bRunning)
    {
        //printf("%s line=%d\n", __FUNCTION__, __LINE__);
        m_runningmutex.pri_Unlock();
        m_continuemutex.pri_Unlock();
        return USR_ERR_THREAD_NOT_RUNNING;
    }

#if (defined WIN32 || defined _WIN32_WCE)
    //printf("%s line=%d\n", __FUNCTION__, __LINE__);
    TerminateThread(m_threadhandle, 0);

    //printf("%s line=%d\n", __FUNCTION__, __LINE__);
    CloseHandle(m_threadhandle);

    //printf("%s line=%d\n", __FUNCTION__, __LINE__);
    m_threadhandle = 0;
#else
    pthread_cancel(m_threadid);
    m_threadid = 0;
#endif
    m_bRunning = false;
    m_runningmutex.pri_Unlock();
    m_continuemutex.pri_Unlock();
    //printf("%s line=%d\n", __FUNCTION__, __LINE__);
    return USR_SUCCESS;
}

bool TcUnsThread::IsRunning()
{
    bool r;

    m_runningmutex.pri_Lock();
    r = m_bRunning;
    m_runningmutex.pri_Unlock();
    return r;
}

int TcUnsThread::GetReturnValue()
{
    LOCK_UNSMUTEX(m_runningmutex);
    if (m_bRunning)
        return USR_SUCCESS;
    return m_retval;
}

bool TcUnsThread::IsSameThread()
{
    bool same = false;

    m_continuemutex.pri_Lock();
    m_runningmutex.pri_Lock();
    if (m_bRunning)
    {
#if (defined WIN32 || defined _WIN32_WCE)
        if (GetCurrentThreadId() == m_threadid)
#else
        if (pthread_equal(pthread_self(), m_threadid))
#endif
        {
            same = true;
        }
    }

    m_runningmutex.pri_Unlock();
    m_continuemutex.pri_Unlock();

    return same;
}

#if (defined WIN32 || defined _WIN32_WCE)
    #ifndef _WIN32_WCE
        UINT __stdcall TcUnsThread::TheThread(void* param)
    #else
        DWORD WINAPI TcUnsThread::TheThread(void* param)
    #endif // _WIN32_WCE
#else
    void* TcUnsThread::TheThread(void* param)
#endif
{
    TcUnsThread* thread;
    int nRet = -1;

    thread = (TcUnsThread*)param;

    thread->m_continuemutex2.pri_Lock();
    thread->m_runningmutex.pri_Lock();
    thread->m_bRunning = true;
    thread->m_runningmutex.pri_Unlock();

    thread->m_continuemutex.pri_Lock();
    thread->m_continuemutex.pri_Unlock();

#if (!defined WIN32 && !defined _WIN32_WCE)
    //设置线程名称
    prctl(PR_SET_NAME, thread->m_szThreadName);
#endif

    thread->m_continuemutex2.pri_Unlock();

    while (thread->m_bActive)
    {
        nRet = thread->Thread();
        if (USR_SUCCESS != nRet)
            break;

        uint nRunInterval = thread->m_nRunInterval;
        while (nRunInterval > 0)
        {
            if (!thread->m_bActive)
                break;

            uint nWaitMsec = nRunInterval >= 200 ? 200 : nRunInterval;
            TcUnsTime::Wait(nWaitMsec);
            nRunInterval -= nWaitMsec;
        }
    }

    thread->m_runningmutex.pri_Lock();
    thread->AfterThreadStop();

    thread->m_bRunning = false;
    thread->m_retval = nRet;
#if (defined WIN32 || defined _WIN32_WCE)
    CloseHandle(thread->m_threadhandle);
    thread->m_threadhandle = 0;
#else
    thread->m_threadid = 0;
#endif
    //printf("Thread: %s break. nRet=%d\n", thread->m_szThreadName, nRet);
    thread->m_runningmutex.pri_Unlock();

    return NULL;
}



