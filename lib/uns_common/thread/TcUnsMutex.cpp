#include "TcUnsMutex.h"
#include "USRError.h"
#include "UnsMutexChecker.h"

TcUnsMutex::TcUnsMutex()
    : m_bInitialized(false)
{
    Init();
}

TcUnsMutex::~TcUnsMutex()
{
    Uninit();
}

int TcUnsMutex::Init()
{
    if (m_bInitialized)
        return USR_SUCCESS;
#if (defined WIN32 || defined _WIN32_WCE)
#ifdef USR_MUTEX_CRITICALSECTION
    InitializeCriticalSection(&mutex);
#else
    mutex = CreateMutex(NULL, FALSE, NULL);
    if (mutex == NULL)
        return USR_ERR_MUTEX_CANTCREATEMUTEX;
#endif // USR_MUTEX_CRITICALSECTION
#else
    pthread_mutex_init(&mutex, NULL);
#endif
    m_bInitialized = true;
    return USR_SUCCESS;
}

void TcUnsMutex::Uninit()
{
    if (!m_bInitialized)
        return ;

#if (defined WIN32 || defined _WIN32_WCE)
#ifdef USR_MUTEX_CRITICALSECTION
    DeleteCriticalSection(&mutex);
#else
    CloseHandle(mutex);
#endif // USR_MUTEX_CRITICALSECTION
#else
    pthread_mutex_destroy(&mutex);
#endif
    m_bInitialized = false;
}

int TcUnsMutex::Lock(const char* file, int line)
{
    int nRet = pri_Lock();
    if (USR_SUCCESS != nRet)
        return nRet;

    UnsMutexChecker::GetInstance()->AddMutex(this, file, line);
    return USR_SUCCESS;
}
int TcUnsMutex::Unlock()
{
    int nRet = pri_Unlock();
    if (USR_SUCCESS != nRet)
        return nRet;

    UnsMutexChecker::GetInstance()->DeleteMutex(this);
    return USR_SUCCESS;
}

int TcUnsMutex::pri_Lock()
{
    if (!m_bInitialized)
        return USR_ERR_MUTEX_NOTINIT;
#if (defined WIN32 || defined _WIN32_WCE)
#ifdef USR_MUTEX_CRITICALSECTION
    EnterCriticalSection(&mutex);
#else
    WaitForSingleObject(mutex, INFINITE);
#endif // USR_MUTEX_CRITICALSECTION
#else
    pthread_mutex_lock(&mutex);
#endif
    return USR_SUCCESS;
}

int TcUnsMutex::pri_Unlock()
{
    if (!m_bInitialized)
        return USR_ERR_MUTEX_NOTINIT;
#if (defined WIN32 || defined _WIN32_WCE)
#ifdef USR_MUTEX_CRITICALSECTION
    LeaveCriticalSection(&mutex);
#else
    ReleaseMutex(mutex);
#endif // USR_MUTEX_CRITICALSECTION
#else
    pthread_mutex_unlock(&mutex);
#endif
    return USR_SUCCESS;
}
