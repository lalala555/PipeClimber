#ifndef _TC_UNS_THREAD_H_
#define _TC_UNS_THREAD_H_

#include "TcUnsMutex.h"

#define MAX_THREAD_NAME_LEN		32

class TcUnsThread
{
public:
    TcUnsThread(const char* p_szThreadName);
    virtual ~TcUnsThread();

    void SetThreadName(const char* p_szThreadName);
    const char* GetThreadName()const;

    unsigned int GetThreadID();

    /************************************************************************
    概    述：设置线程运行间隔
    输入参数：
    		p_nRunInterval,线程运行间隔，单位：毫秒
    ************************************************************************/
    void SetRunInterval(const unsigned int p_nRunInterval);

    bool Start();

    /************************************************************************
    概    述：停止线程
    输入参数：
    		p_nDelayTime,等待线程停止的最大时间，单位：毫秒
    		p_nCycleIndex,等待的次数
    说    明：
    		等待线程的停止时，包含一个循环检测过程；
    		等待粒度 = 等待时间 / 等待次数
    ************************************************************************/
    bool Stop(unsigned int p_nDelayTime = 500, unsigned int p_nCycleIndex = 10);


    int Kill();
    bool IsRunning();

    virtual bool BeforeThreadStart();
    virtual bool AfterThreadStop();
    virtual int Thread() = 0;

    int GetReturnValue();
    bool IsSameThread();

protected:
#if (defined WIN32 || defined _WIN32_WCE)
#ifdef _WIN32_WCE
    static DWORD WINAPI TheThread(void* param);
    DWORD			m_threadid;
#else
    static UINT __stdcall TheThread(void* param);
    UINT			m_threadid;
#endif // _WIN32_WCE

    HANDLE			m_threadhandle;
#else // pthread type threads
    static void* TheThread(void* param);
    pthread_t		m_threadid;
#endif // THREAD_CONFIG_WIN32THREADS

    int				m_retval;
    bool			m_bRunning;
    bool			m_bActive;
    unsigned int	m_nRunInterval;

    TcUnsMutex		m_runningmutex;
    TcUnsMutex		m_continuemutex, m_continuemutex2;
    bool			m_bMutexInit;
    char			m_szThreadName[MAX_THREAD_NAME_LEN];
};


#endif // _TC_UNS_THREAD_H_

