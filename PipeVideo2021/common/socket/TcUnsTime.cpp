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
    else if (0 == strcmp("YYYYMMDD", format))
        sprintf(szDateTime, "%04d%02d%02d", dateTime.Year, dateTime.Month, dateTime.Day);
    else if (0 == strcmp("YYYY/MM/DD", format))
        sprintf(szDateTime, "%04d/%02d/%02d", dateTime.Year, dateTime.Month, dateTime.Day);
    else if (0 == strcmp("YYYY-MM-DD", format))
        sprintf(szDateTime, "%04d-%02d-%02d", dateTime.Year, dateTime.Month, dateTime.Day);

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
    else if (0 == strcmp("YYYYMMDD", format))
        sprintf(szDateTime, "%04d%02d%02d", dateTime.Year, dateTime.Month, dateTime.Day);
    else if (0 == strcmp("YYYY/MM/DD", format))
        sprintf(szDateTime, "%04d/%02d/%02d", dateTime.Year, dateTime.Month, dateTime.Day);
    else if (0 == strcmp("YYYY-MM-DD", format))
        sprintf(szDateTime, "%04d-%02d-%02d", dateTime.Year, dateTime.Month, dateTime.Day);

    return szDateTime;
}

std::string TcUnsTime::longTime2String(INT64 p_secOrMsec, const char* p_format /*= "%Y-%m-%d %H:%M:%S"*/)
{
    TsDateTime dateTime;
    GetStructDataTime(p_secOrMsec, dateTime, true);
    char c;
    char strTime[64] = { 0 };
    int nPos = 0;
    while ('\0' != (c = *p_format))
    {
        if ('%' == c)
        {
            p_format++;
            if ('Y' == *p_format)
                nPos += sprintf(strTime + nPos, "%04d", dateTime.Year);
            else if ('m' == *p_format)
                nPos += sprintf(strTime + nPos, "%02d", dateTime.Month);
            else if ('d' == *p_format)
                nPos += sprintf(strTime + nPos, "%02d", dateTime.Day);
            else if ('H' == *p_format)
                nPos += sprintf(strTime + nPos, "%02d", dateTime.Hour);
            else if ('M' == *p_format)
                nPos += sprintf(strTime + nPos, "%02d", dateTime.Minute);
            else if ('S' == *p_format)
                nPos += sprintf(strTime + nPos, "%02d", dateTime.Second);
            else if ('s' == *p_format)
                nPos += sprintf(strTime + nPos, "%03d", dateTime.Milliseconds);
            else
                return "";
            p_format++;
        }
        else
        {
            strTime[nPos++] = c;
            p_format++;
        }
    }
    return strTime;
}

int copyNum(const char* p_strTime, char* p_tmpNum, int& p_num)
{
    int pos = 2;
    memcpy(p_tmpNum, p_strTime, 2);
    if (p_tmpNum[1] >= '0' && p_tmpNum[1] <= '9')
    {
        p_tmpNum[2] = '\0';
        pos = 2;
    }
    else
    {
        p_tmpNum[1] = '\0';
        pos = 1;
    }

    p_num = atoi(p_tmpNum);
    return pos;
}

INT64 TcUnsTime::stringTime2Long(std::string p_strTime, const char* p_format /*= "%Y-%m-%d %H:%M:%S"*/)
{
    struct tm tmTime = {0};
    int msec = 0;
    char c;
    const char* pt = p_strTime.c_str();
    char num[10] = { 0 };
    bool hasMsec = false;
    while ('\0' != (c = *p_format))
    {
        if ('%' == c)
        {
            p_format++;
            if ('Y' == *p_format)
            {
                memcpy(num, pt, 4);
                num[4] = '\0';
                tmTime.tm_year = atoi(num) - 1900;
                pt += 4;
            }
            else if ('m' == *p_format)
            {
                pt += copyNum(pt, num, tmTime.tm_mon);
                tmTime.tm_mon -= 1;
            }
            else if ('d' == *p_format)
                pt += copyNum(pt, num, tmTime.tm_mday);
            else if ('H' == *p_format)
                pt += copyNum(pt, num, tmTime.tm_hour);
            else if ('M' == *p_format)
                pt += copyNum(pt, num, tmTime.tm_min);
            else if ('S' == *p_format)
                pt += copyNum(pt, num, tmTime.tm_sec);
            else if ('s' == *p_format)
            {
                const char* ms = pt;
                while (*ms >= '0' && *ms <= '9')
                {
                    if (3 <= ms - pt)
                        break;
                    ms++;
                }
                if (0 >= ms - pt)
                    break;

                hasMsec = true;
                memcpy(num, pt, ms - pt);
                num[ms - pt] = '\0';
                msec = atoi(num);
                pt = ms;
            }
            else
                return -1;
            p_format++;
        }
        else
        {
            if (c != *pt)
                return -2;
            pt++;
            p_format++;
        }
    }
    INT64 longTime = mktime(&tmTime);
    double nTimeZone = GetTimeZone();
    longTime += nTimeZone * 3600; //加上与UTC时间相差的分钟数
    if (hasMsec)
        longTime = longTime * 1000 + msec;
    return longTime;
}

void TcUnsTime::longTime2DataTime(unsigned int seconds, TsDateTime& dataTime)
{
    GetStructDataTime(seconds, dataTime, true);
}

void TcUnsTime::GetStructDataTime(INT64 p_secOrMsec, TsDateTime& currDateTime, bool utc)
{
    uint sec = (uint)p_secOrMsec;
    if (p_secOrMsec > 2147483648)
    {
        sec = (uint)(p_secOrMsec / 1000);
        currDateTime.Milliseconds = (uint)(p_secOrMsec % 1000);
    }

    time_t timep = (time_t)sec;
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
