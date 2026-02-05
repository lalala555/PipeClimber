#ifndef _STORAGE_RETRIEVAL_TIMER_H_
#define _STORAGE_RETRIEVAL_TIMER_H_
#if (!defined(WIN32) &&!defined(_WIN32_WCE))
    #include <string.h>
    #include <stdio.h>

    #include <linux/stat.h>
    #include <unistd.h>
    #include <sys/types.h>

    #include <fcntl.h>
    #include <time.h>
    #include <sys/times.h>
#else
    #ifdef  _WIN32_WCE
    #else
        #include <sys/Timeb.h>
    #endif

    #include <winsock2.h>
    #include <time.h>
#endif //(!defined(WIN32) &&  !defined(_WIN32_WCE))

#if defined( WIN32 )
    typedef __int64				INT64;
#else
    typedef long long			INT64;
#endif

class StorageRetrievalTimer
{
public:
    StorageRetrievalTimer();
    ~StorageRetrievalTimer();

public:
    void init();

    void reset();

    INT64 record();

private:
#if (defined(WIN32) || defined(_WIN32_WCE))
    unsigned __int64 calculateMicrosecond(unsigned __int64 performancecount, unsigned __int64 performancefrequency);
#endif
private:
    bool			m_bInit;

#if (!defined(WIN32) &&  !defined(_WIN32_WCE))
    timeval 		m_tvStartTime;			//开始时间
#else
    LARGE_INTEGER		m_Performancefrequency;
    unsigned __int64	m_startTime;
#endif //(!defined(WIN32) &&  !defined(_WIN32_WCE))

};
#endif //_STORAGE_RETRIEVAL_TIMER_H_
