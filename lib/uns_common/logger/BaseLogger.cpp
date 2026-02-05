#include "BaseLogger.h"

#include <log4cplus/helpers/loglog.h>
#include <log4cplus/consoleappender.h>
#include <log4cplus/fileappender.h>
#include <log4cplus/win32consoleappender.h>
#include <log4cplus/win32debugappender.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "UsrCommonConst.h"
#include "USRError.h"
#ifdef WIN32
    #define FILE_PATH_SPLIT     '\\'
#else
    #define FILE_PATH_SPLIT     '/'
#endif

bool BaseLogger::EnableConsole = false;
char BaseLogger::LogPath[64] = "./log/";

char BaseLogger::SetLogPath(const char* logPath)
{
    strcpy(LogPath, logPath);
    return 0;
}
char BaseLogger::SetEnableConsole(bool enableConsole)
{
    EnableConsole = enableConsole;
    return 0;
}

log4cplus::Logger BaseLogger::GetLogger(const char* logFile, int fileSize, int backIndex, bool isImmediateFlush)
{
    char szLogFile[128] = {0};
    if (NULL == logFile)
        strcpy(szLogFile, "Console");
    else
        sprintf(szLogFile, "%s%s", LogPath, logFile);

    bool bExist = log4cplus::Logger::exists(LOG4CPLUS_TEXT(szLogFile));
    if (!bExist)
        return Init(logFile, fileSize, backIndex, isImmediateFlush);

    return log4cplus::Logger::getInstance(LOG4CPLUS_TEXT(szLogFile));
}

void BaseLogger::Log(const char* logFile, log4cplus::LogLevel level,
                     const char* file, int line,
                     const char* function, const char* format, ...)
{
    log4cplus::tchar szLogBuff[DEFAULT_LOG_BUFF_SIZE];
    va_list arg;

    va_start(arg, format);
    vsprintf(szLogBuff, format, arg);
    va_end(arg);

    char szFile[64] = {0};
    GetSzFile(file, szFile);
    log4cplus::Logger tmpLogger = GetLogger(logFile);
    tmpLogger.log(level, szLogBuff, szFile, line, function);      //记录日志
}

void BaseLogger::GetSzFile(const char* file, char* szFile)
{
    if (NULL != file)
    {
        char* pfHead = strrchr((char*)file, FILE_PATH_SPLIT);
        pfHead += 1;

        char* pfTail = strrchr(pfHead, '.');
        int nLen = pfTail - pfHead + 1;
        if (nLen > 64)
            nLen = 64;

        snprintf(szFile, nLen, "%s", pfHead);
        //szFile[nLen -1] = '\0';
    }
}


/************************************************************************
https://www.cnblogs.com/keepsimple/archive/2013/05/10/3071309.html 节选
5.2.1 转换标识符
　　　PatterLayout支持的转换标识符主要包括：
   （1）"%%"，转义为%, 即，std::string pattern = "%%" 时输出"%"。
   （2）"%c"，输出logger名称，比如std::string pattern ="%c" 时输出: "test_logger.subtest"，     也可以控制logger名称的显示层次，比如"%c{1}"时输出"test_logger"，其中数字表示层次。
   （3）"%D"，显示本地时间，当std::string pattern ="%D" 时输出:"2004-10-16 18:55:45"，%d显示标准时间，所以当std::string pattern ="%d" 时输出 "2004-10-16 10:55:45" （因为北京时间位于东8区，差8个小时）。
   可以通过%d{...}定义更详细的显示格式，比如%d{%H:%M:%s}表示要显示小时:分钟：秒。大括号中可显示的预定义标识符如下：
   %a -- 表示礼拜几，英文缩写形式，比如"Fri"
   %A -- 表示礼拜几，比如"Friday"
   %b -- 表示几月份，英文缩写形式，比如"Oct"
   %B -- 表示几月份，"October"
   %c -- 标准的日期＋时间格式，如 "Sat Oct 16 18:56:19 2004"
   %d -- 表示今天是这个月的几号(1-31)"16"
   %H -- 表示当前时刻是几时(0-23)，如 "18"
   %I -- 表示当前时刻是几时(1-12)，如 "6"
   %j -- 表示今天是哪一天(1-366)，如 "290"
   %m -- 表示本月是哪一月(1-12)，如 "10"
   %M -- 表示当前时刻是哪一分钟(0-59)，如 "59"
   %p -- 表示现在是上午还是下午， AM or PM
   %q -- 表示当前时刻中毫秒部分(0-999)，如 "237"
   %Q -- 表示当前时刻中带小数的毫秒部分(0-999.999)，如 "430.732"
   %S -- 表示当前时刻的多少秒(0-59)，如 "32"
   %U -- 表示本周是今年的第几个礼拜，以周日为第一天开始计算(0-53)，如 "41"
   %w -- 表示礼拜几，(0-6, 礼拜天为0)，如 "6"
   %W -- 表示本周是今年的第几个礼拜，以周一为第一天开始计算(0-53)，如 "41"
   %x -- 标准的日期格式，如 "10/16/04"
   %X -- 标准的时间格式，如 "19:02:34"
   %y -- 两位数的年份(0-99)，如 "04"
   %Y -- 四位数的年份，如 "2004"
   %Z -- 时区名，比如 "GMT"
   （4）"%F"，输出当前记录器所在的文件名称，比如std::string pattern ="%F" 时输出: "main.cpp"。
   （5）"%L"，输出当前记录器所在的文件行号，比如std::string pattern ="%L" 时输出: "51"
   （6）"%l"，输出当前记录器所在的文件名称和行号，比如std::string pattern ="%L" 时输出"main.cpp:51"。
   （7）"%m"，输出原始信息，比如std::string pattern ="%m" 时输出: "teststr"，即上述代码中LOG4CPLUS_DEBUG的第二个参数，这种实现机制可以确保原始信息被嵌入到带格式的信息中。
   （8）"%n"，换行符，没什么好解释的。
   （9）"%p"，输出LogLevel，比如std::string pattern ="%p" 时输出: "DEBUG"。
   （10）"%t"，输出记录器所在的线程ID，比如std::string pattern ="%t" 时输出: "1075298944"。
   （11）"%x"，嵌套诊断上下文NDC (nested diagnostic context) 输出，从堆栈中弹出上下文信息，NDC可以用对不同源的log信息（同时地）交叉输出进行区分，关于NDC方面的详细介绍会在下文中提到。
   （12）格式对齐，比如std::string pattern ="%-10m"时表示左对齐，宽度是10，此时会输出"teststr   "，当然其它的控制字符也可以相同的方式来使用，比如"%-12d"，"%-5p"等等。
************************************************************************/
log4cplus::Logger BaseLogger::Init(const char* logFile, int fileSize, int backIndex, bool isImmediateFlush)
{
    log4cplus::initialize();
    log4cplus::helpers::LogLog::getLogLog()->setInternalDebugging(true);

    log4cplus::Logger tmpLogger;
    char szLogFile[128] = {0};
    if (NULL != logFile)
    {
        sprintf(szLogFile, "%s%s", LogPath, logFile);
        tmpLogger = log4cplus::Logger::getInstance(LOG4CPLUS_TEXT(szLogFile));
    }
    else
        tmpLogger = log4cplus::Logger::getInstance(LOG4CPLUS_TEXT("Console"));
    tmpLogger.setLogLevel(log4cplus::ALL_LOG_LEVEL);

    log4cplus::tstring pattern = LOG4CPLUS_TEXT("%D{%Y-%m-%d %H:%M:%S}  [%20.20l] %m");
    if (EnableConsole)
    {
#if defined(_WIN32)
        log4cplus::Win32DebugAppender* m_pConsoleAppender = new log4cplus::Win32DebugAppender();

#else
        log4cplus::ConsoleAppender* m_pConsoleAppender = new log4cplus::ConsoleAppender(true);  //linux 控制台
#endif

        m_pConsoleAppender->setName("ConsolAppender");
        // setLayout 使用的是智能指针，使用后会自动释放内存，因此不能指向同一个区域
        m_pConsoleAppender->setLayout(std::auto_ptr<log4cplus::Layout>(new log4cplus::PatternLayout(pattern)));
        tmpLogger.addAppender(log4cplus::SharedAppenderPtr(m_pConsoleAppender));
    }

    if (NULL != logFile)
    {
        log4cplus::RollingFileAppender* m_pRollFileAppender = new log4cplus::RollingFileAppender(szLogFile, fileSize, backIndex, isImmediateFlush, true);
        m_pRollFileAppender->setName("RollFileAppender");
        // setLayout 使用的是智能指针，使用后会自动释放内存，因此不能指向同一个区域
        m_pRollFileAppender->setLayout(std::auto_ptr<log4cplus::Layout>(new log4cplus::PatternLayout(pattern)));
        tmpLogger.addAppender(log4cplus::SharedAppenderPtr(m_pRollFileAppender));
    }

    return tmpLogger;
}

