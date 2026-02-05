#include "StorageRetrievalTimer.h"
#if (!defined(WIN32) &&  !defined(_WIN32_WCE))
    #include "sys/time.h"
#else
    #include "TcUnsTime.h"
#endif

StorageRetrievalTimer::StorageRetrievalTimer()
    : m_bInit(false)
{
#if (!defined(WIN32) &&  !defined(_WIN32_WCE))
#else
    QueryPerformanceFrequency(&m_Performancefrequency);
#endif
}

StorageRetrievalTimer::~StorageRetrievalTimer()
{
}

void StorageRetrievalTimer::init()
{
    if (m_bInit)
        return ;

#if (!defined(WIN32) &&  !defined(_WIN32_WCE))
    gettimeofday(&m_tvStartTime, NULL);
#else
    LARGE_INTEGER performancecount;
    QueryPerformanceCounter(&performancecount);
    m_startTime = calculateMicrosecond(performancecount.QuadPart, m_Performancefrequency.QuadPart);
#endif
    m_bInit = true;
}

void StorageRetrievalTimer::reset()
{
    m_bInit = false;
}

INT64 StorageRetrievalTimer::record()
{
#if (!defined(WIN32) &&  !defined(_WIN32_WCE))
    timeval m_tvEndTime;
    gettimeofday(&m_tvEndTime, NULL);

    long nWasteTime = (m_tvEndTime.tv_sec - m_tvStartTime.tv_sec) * 1000000 + (m_tvEndTime.tv_usec - m_tvStartTime.tv_usec);

    m_tvStartTime.tv_sec = m_tvEndTime.tv_sec;
    m_tvStartTime.tv_usec = m_tvEndTime.tv_usec;

    return nWasteTime / 1000;
#else
    LARGE_INTEGER performancecount;
    QueryPerformanceCounter(&performancecount);
    unsigned __int64 m_endTime = calculateMicrosecond(performancecount.QuadPart, m_Performancefrequency.QuadPart);

    INT64 nWasteTime = m_endTime - m_startTime;

    m_startTime = m_endTime;
    return nWasteTime / 1000;
#endif
}

#if (defined(WIN32) || defined(_WIN32_WCE))
unsigned __int64 StorageRetrievalTimer::calculateMicrosecond(unsigned __int64 performancecount, unsigned __int64 performancefrequency)
{
    unsigned __int64 f = performancefrequency;
    unsigned __int64 a = performancecount;
    unsigned __int64 b = a / f;
    unsigned __int64 c = a % f; // a = b*f+c => (a*1000000)/f = b*1000000+(c*1000000)/f

    return b * 1000000ui64 + (c * 1000000ui64) / f;
}
#endif
