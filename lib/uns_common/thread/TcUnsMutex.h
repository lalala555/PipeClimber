#ifndef _TC_UNS_MUTEX_H_
#define _TC_UNS_MUTEX_H_

#if (defined WIN32 || defined _WIN32_WCE)
    #ifndef _WIN32_WCE
        #include <process.h>
    #endif // _WIN32_WCE

    #include <winsock2.h>
    #include <windows.h>
#else // using pthread
    #include <pthread.h>
#endif

class UnsMutexChecker;
class TcUnsThread;

class TcUnsMutex
{
    /*
    * 注意：TcUnsMutex不可以 通过传值的方式拷贝 或 用传值的方式返回
    */
public:
    friend class UnsMutexChecker;
    friend class TcUnsThread;
public:
    TcUnsMutex();
    ~TcUnsMutex();
    int Init();
    void Uninit();
    int Lock(const char* file, int line);
    int Unlock();
    bool IsInitialized()
    {
        return m_bInitialized;
    }

private:
    int pri_Lock();
    int pri_Unlock();

private:

#if (defined WIN32 || defined _WIN32_WCE)
#ifdef USR_MUTEX_CRITICALSECTION
    CRITICAL_SECTION	mutex;
#else // Use standard mutex
    HANDLE				mutex;
#endif // USR_MUTEX_CRITICALSECTION
#else // pthread mutex
    pthread_mutex_t			mutex;
#endif
    bool					m_bInitialized;
};

class TcUnsMutexAutoLock
{
public:
    TcUnsMutexAutoLock(TcUnsMutex* p_pobjTcUnsMutex, const char* file, int line)
        : m_pobjTcUnsMutex(p_pobjTcUnsMutex)
    {
        if (NULL == m_pobjTcUnsMutex)
            return ;

        m_pobjTcUnsMutex->Lock(file, line);
    }

    virtual ~TcUnsMutexAutoLock()
    {
        if (NULL == m_pobjTcUnsMutex)
            return ;

        m_pobjTcUnsMutex->Unlock();
    }
private:
    TcUnsMutex* m_pobjTcUnsMutex;
};

#define  LOCK_UNSMUTEX(mutex)	TcUnsMutexAutoLock obj_##mutex(&mutex, __FILE__, __LINE__)
#define  LOCK_PUNSMUTEX(mutex)	TcUnsMutexAutoLock obj_##mutex(mutex, __FILE__, __LINE__)

#endif // _TC_UNS_MUTEX_H_

