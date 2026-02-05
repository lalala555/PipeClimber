#include "TcUnsTime.h"

#ifdef WIN32
    #include <Windows.h>
#else
    #include <sys/times.h>
    #include <sys/time.h>
    #include <unistd.h>
#endif
#include <time.h>
#include <stdio.h>

TcUnsTime::TcUnsTime(void)
{
}

TcUnsTime::~TcUnsTime(void)
{
}

void TcUnsTime::Wait(unsigned int p_nMillisecond)
{
    if (0 == p_nMillisecond)
        return ;
#ifdef WIN32
    Sleep(p_nMillisecond);
#else
    if (0 == (p_nMillisecond % 1000))//千毫秒的整数倍
    {
        unsigned int nSeconds = p_nMillisecond / 1000;
        unsigned int nLeftSeconds = sleep(nSeconds);//毫秒转秒
        if (nLeftSeconds > 0)
            printf("%s line %d, nSeconds=%u, left=%u\n", __FUNCTION__, __LINE__, nSeconds, nLeftSeconds);
    }
    else
    {
        unsigned int nMicroseconds = p_nMillisecond * 1000;
        unsigned int nLeftMicroeconds = usleep(p_nMillisecond * 1000);//毫秒转微秒
        if (nLeftMicroeconds > 0)
            printf("%s line %d, nMicroseconds=%u, left=%u\n", __FUNCTION__, __LINE__, nMicroseconds, nLeftMicroeconds);
    }
#endif
}

#ifndef WIN32
long UnsGetClkTck()
{
    static long clktck = 0;  //时钟，每秒钟跳几次
    if (clktck == 0)
    {
        if ((clktck = sysconf(_SC_CLK_TCK)) < 0)
        {
            //printf("time error\n");/**//* error hanlder */
            return -1;
        }
    }
    return clktck;
}
#endif

INT64 TcUnsTime::GetUpTimeMesc()
{
#ifdef WIN32
    INT64 nUpTime = (INT64)GetTickCount();
    return nUpTime;
#else
    long clktck = UnsGetClkTck();

//linux下用一下方式可以获取系统启动时间，精确到秒
//     struct sysinfo info;
//     sysinfo(&info);

    //tms tCurrentTime;
    clock_t fCurrentTime = times(NULL/*&tCurrentTime*/); //开始时间
    INT64 nUpTime = 1000 / clktck * fCurrentTime; ///< 优化计算顺序，(fCurrentTime/clktck = 秒) * 1000 = 毫秒
    return nUpTime;
#endif
}

INT64 TcUnsTime::GetSeconds()
{
    return GetMicroseconds() / 1000000;
}

INT64 TcUnsTime::GetMilliseconds()
{
    return GetMicroseconds() / 1000;
}

INT64 TcUnsTime::GetMicroseconds()
{
#ifdef WIN32

    SYSTEMTIME localtimes;
    GetLocalTime(&localtimes);
    FILETIME filetime; //FILETIME是以100纳秒(ns)为单位
    SystemTimeToFileTime(&localtimes, &filetime);

    unsigned __int64 nMicrosecond = ( ((unsigned __int64)(filetime.dwHighDateTime) << 32) + (unsigned __int64)(filetime.dwLowDateTime) ) / 10ui64;
    nMicrosecond -= 11644473600000000ui64; // Epoch（1970年1月1日00:00:00 UTC）
    return nMicrosecond;

    //原逻辑
    //SYSTEMTIME systemtime;
    //GetSystemTime(&systemtime);//获取UTC时间
    //FILETIME filetime; //FILETIME是以100纳秒(ns)为单位
    //SystemTimeToFileTime(&systemtime, &filetime);

    //unsigned __int64 nMicrosecond = ( ((unsigned __int64)(filetime.dwHighDateTime) << 32) + (unsigned __int64)(filetime.dwLowDateTime) ) / 10ui64;
    //nMicrosecond -= 11644473600000000ui64; // Epoch（1970年1月1日00:00:00 UTC）
//   return nMicrosecond;

//	//处理时区
//	double nTimeZone = GetTimeZone();
//	nMicrosecond += (unsigned __int64)(nTimeZone * 3600 * 1000000ui64);
//
//	//处理夏令时
//	time_t timep = time(NULL);
//	struct tm* systemtime1 = localtime(&timep);
//	if(1 == systemtime1->tm_isdst)
//	{
//		nMicrosecond += (unsigned __int64)(3600 * 1000000ui64);
//	}

    //return  nMicrosecond;
#else
    struct timeval tv;
    gettimeofday(&tv, 0);//gettimeofday获取到的是utc时间
    long long nMicrosecond = tv.tv_sec * 1000000ll + tv.tv_usec;

    double nTimeZone = GetTimeZone();

    time_t nTime = time(NULL);   //读取系统时间
    tm* tmTime = localtime(&nTime);
    int nIsDst = (tmTime->tm_isdst > 0) ? 1 : 0;

    nMicrosecond += nTimeZone * 3600 * 1000000ll; //加上与UTC时间相差的分钟数
    nMicrosecond += nIsDst * 3600 * 1000000ll;	//加上与夏令时相差的分钟数

    return nMicrosecond;
#endif
}

double TcUnsTime::GetTimeZone()
{
#ifdef WIN32
    TIME_ZONE_INFORMATION stTimeZoneInformation;
    GetTimeZoneInformation (&stTimeZoneInformation);
    double nTimeZone = ((double)stTimeZoneInformation.Bias) / 60;
    return nTimeZone;
#else
    tzset();
    double tmpTimeZone = timezone;
    double nTimeZone = ((double)(-timezone)) / 3600; //linux的时区差刚好跟windows相反，用‘-’
    return nTimeZone;
#endif
}

const char* TcUnsTime::GetCurrentDataTime(char* dateTime, const char* format, bool utc)
{
    if (NULL == dateTime)
        return NULL;

    TsDateTime curr;
    GetCurrentDataTime(curr, utc);

    if (0 == strcmp("YYYY-MM-DD hh:mm:ss", format))
        sprintf(dateTime, "%04d-%02d-%02d %02d:%02d:%02d", curr.Year, curr.Month, curr.Day, curr.Hour, curr.Minute, curr.Second);
    else if (0 == strcmp("YYYYMMDD_hhmmss", format))
        sprintf(dateTime, "%04d%02d%02d_%02d%02d%02d", curr.Year, curr.Month, curr.Day, curr.Hour, curr.Minute, curr.Second);
    else if (0 == strcmp("YYYY/MM/DD hh:mm:ss", format))
        sprintf(dateTime, "%04d/%02d/%02d %02d:%02d:%02d", curr.Year, curr.Month, curr.Day, curr.Hour, curr.Minute, curr.Second);

    return dateTime;
}

void TcUnsTime::GetCurrentDataTime(TsDateTime& currDateTime, bool utc)
{
    time_t timep;
    time(&timep);

    GetStructDataTime(timep, currDateTime, utc);
}

const char* TcUnsTime::longTime2String(char* szDateTime, unsigned int seconds, const char* format)
{
    TsDateTime dateTime;
    GetStructDataTime(seconds, dateTime, true);

    if (0 == strcmp("YYYY-MM-DD hh:mm:ss", format))
        sprintf(szDateTime, "%04d-%02d-%02d %02d:%02d:%02d", dateTime.Year, dateTime.Month, dateTime.Day, dateTime.Hour, dateTime.Minute, dateTime.Second);
    else if (0 == strcmp("YYYYMMDD_hhmmss", format))
        sprintf(szDateTime, "%04d%02d%02d_%02d%02d%02d", dateTime.Year, dateTime.Month, dateTime.Day, dateTime.Hour, dateTime.Minute, dateTime.Second);
    else if (0 == strcmp("YYYY/MM/DD hh:mm:ss", format))
        sprintf(szDateTime, "%04d/%02d/%02d %02d:%02d:%02d", dateTime.Year, dateTime.Month, dateTime.Day, dateTime.Hour, dateTime.Minute, dateTime.Second);

    return szDateTime;
}

const char* TcUnsTime::longTime2String(INT64 secOrMsec, char* szDateTime, const char* format/* = "YYYY-MM-DD hh:mm:ss"*/)
{
    uint sec = (uint)secOrMsec;
    if (secOrMsec < 2147483648)
        return longTime2String(szDateTime, sec, format);

    sec = (uint)(secOrMsec / 1000);
    uint msec = (uint)(secOrMsec % 1000);

    TsDateTime dateTime;
    GetStructDataTime(sec, dateTime, true);

    if (0 == strcmp("YYYY-MM-DD hh:mm:ss", format))
        sprintf(szDateTime, "%04d-%02d-%02d %02d:%02d:%02d %d", dateTime.Year, dateTime.Month, dateTime.Day, dateTime.Hour, dateTime.Minute, dateTime.Second, msec);
    else if (0 == strcmp("YYYYMMDD_hhmmss", format))
        sprintf(szDateTime, "%04d%02d%02d_%02d%02d%02d_%d", dateTime.Year, dateTime.Month, dateTime.Day, dateTime.Hour, dateTime.Minute, dateTime.Second, msec);
    else if (0 == strcmp("YYYY/MM/DD hh:mm:ss", format))
        sprintf(szDateTime, "%04d/%02d/%02d %02d:%02d:%02d %d", dateTime.Year, dateTime.Month, dateTime.Day, dateTime.Hour, dateTime.Minute, dateTime.Second, msec);

    return szDateTime;
}

void TcUnsTime::longTime2DataTime(unsigned int seconds, TsDateTime& dataTime)
{
    GetStructDataTime(seconds, dataTime, true);
}

void TcUnsTime::GetStructDataTime(unsigned int seconds, TsDateTime& currDateTime, bool utc)
{
    time_t timep = (time_t)seconds;
    struct tm* systemtime;
    if (utc)
        systemtime = gmtime(&timep);
    else
        systemtime = localtime(&timep);

    currDateTime.Year		= systemtime->tm_year + 1900;
    currDateTime.Month		= systemtime->tm_mon + 1;
    currDateTime.Day		= systemtime->tm_mday;
    currDateTime.Hour		= systemtime->tm_hour;
    currDateTime.Minute		= systemtime->tm_min;
    currDateTime.Second		= systemtime->tm_sec;
    currDateTime.DayOfWeek	= systemtime->tm_wday;
}
