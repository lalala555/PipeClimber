#ifndef _TC_UNS_TIME_H_
#define _TC_UNS_TIME_H_

#include "UsrCommonConst.h"
#include <string>

typedef struct TsDateTime
{
    unsigned short Year;			//年
    unsigned short Month;			//月
    unsigned short DayOfWeek;		//星期几
    unsigned short Day;				//日
    unsigned short Hour;			//时
    unsigned short Minute;			//分
    unsigned short Second;			//秒
    unsigned short Milliseconds;	//微妙
} TsDateTime;

class TcUnsTime
{
public:
    TcUnsTime(void);
    virtual ~TcUnsTime(void);

    static void Wait(unsigned int p_nMillisecond);//毫秒

    /**********************************************************************
    *	概述：获得系统启动到当前时间的毫秒数
    *	返回值：
    *		CPU运行时间
    *       精度测试：win32精确到1毫秒，linux精确到10毫秒
    **********************************************************************/
    static INT64 GetUpTimeMesc();

    /**********************************************************************
    *	概述：获得从1970年1月1日0点0分0秒到当前时间的秒数
    *	返回值：
    *		秒数
    **********************************************************************/
    static INT64 GetSeconds();

    /**********************************************************************
    *	概述：获得从1970年1月1日0点0分0秒到当前时间的毫秒数
    *	返回值：
    *		毫秒数
    **********************************************************************/
    static INT64 GetMilliseconds();

    /**********************************************************************
    *	概述：获得从1970年1月1日0点0分0秒到当前时间的微秒数
    *	返回值：
    *		微秒数
    **********************************************************************/
    static INT64 GetMicroseconds();

    static double GetTimeZone();

    /**********************************************************************
    *	概述：获得字符串形式的当前时间
    *	说明：format 支持格式
    *         YYYY-MM-DD hh:mm:ss
    *         YYYYMMDD_hhmmss
    *		  YYYY/MM/DD hh:mm:ss
    **********************************************************************/
    static const char* GetCurrentDataTime(char* dateTime, const char* format = "YYYY-MM-DD hh:mm:ss", bool utc = false);

    static void GetCurrentDataTime(TsDateTime& currDataTime, bool utc = false);

    /**********************************************************************
    *	概述：获得字符串形式的时间
    *	说明：format 支持格式
    *         YYYY-MM-DD hh:mm:ss
    *         YYYYMMDD_hhmmss
    *		  YYYY/MM/DD hh:mm:ss
    *         YYYYMMDD
    *         YYYY/MM/DD
    *         YYYY-MM-DD
    **********************************************************************/
    static const char* longTime2String(char* szDateTime, unsigned int seconds, const char* format = "YYYY-MM-DD hh:mm:ss");

    /**********************************************************************
    *	概述：获得字符串形式的时间
    *	说明：format 支持格式
    *         YYYY-MM-DD hh:mm:ss[ ms]
    *         YYYYMMDD_hhmmss[_ms]
    *		  YYYY/MM/DD hh:mm:ss[ ms]
    *         YYYYMMDD
    *         YYYY/MM/DD
    *         YYYY-MM-DD
    **********************************************************************/
    static const char* longTime2String(INT64 secOrMsec, char* szDateTime, const char* format = "YYYY-MM-DD hh:mm:ss");

    static void longTime2DataTime(unsigned int seconds, TsDateTime& dataTime);

    /**********************************************************************
    *	概述：字符串与整数时间转换
    *	参数：p_format 支持格式仿 strftime 函数
    *	说明：strftime 不支持毫秒，因此 usr 中做简单的重写
    *         %Y  包含世纪的年，四位数表示，比如1991
    *         %m  月的表示方式 (01–12)
    *         %d  一个月的第几天(01-31)
    *         %H  24小时制的小时表示(00–23).
    *         %M  分钟 (00–59)
    *         %S  表示秒(00–59)
    *         %s  扩展，毫秒
    *         中间可以是任意字符
    **********************************************************************/
    static std::string longTime2String(INT64 p_secOrMsec, const char* p_format = "%Y-%m-%d %H:%M:%S");
    static INT64 stringTime2Long(std::string p_strTime, const char* p_format = "%Y-%m-%d %H:%M:%S");

private:
    static void GetStructDataTime(INT64 p_secOrMsec, TsDateTime& currDataTime, bool utc = false);

    TcUnsTime(const TcUnsTime& p_objTcUnsTime);
    TcUnsTime& operator=(const TcUnsTime& p_objTcUnsTime);
};

#endif //_TC_UNS_TIME_H_