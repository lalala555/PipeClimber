#ifndef _BASE_LOGGER_H_
#define _BASE_LOGGER_H_

#include <log4cplus/logger.h>

#define DEFAULT_LOG_BUFF_SIZE		1024
#define DEFAULT_LOG_NAME_SIZE		128
#define DEFAULT_LOG_FILE_SIZE		1048576	//(1 * 1024 * 1024)
#define DEFAULT_BACKUP_INDEX		5


class BaseLogger
{
public:
    static char SetLogPath(const char* logPath = "./log/");
    static char SetEnableConsole(bool enableConsole = false);
    static log4cplus::Logger GetLogger(const char* logFile, int fileSize = DEFAULT_LOG_FILE_SIZE, int backIndex = DEFAULT_BACKUP_INDEX, bool isImmediateFlush = true);

    static void Log(const char* logFile, log4cplus::LogLevel level,
                    const char* file, int line,
                    const char* function, const char* format, ...);

private:
    static bool	EnableConsole;
    static char LogPath[64];

private:
    BaseLogger();

    static log4cplus::Logger Init(const char* logFile, int fileSize, int backIndex, bool isImmediateFlush);
    static void GetSzFile(const char* file, char* szFile);
};

#define  ROADTBASE_PATH  "roadbase.log"

/**
* 记录调试信息
* @param format 与 printf 函数的用法类似
*/

#define LogFileDebug(logFile, format, ...)    \
    BaseLogger::Log(logFile, log4cplus::DEBUG_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

#define LogFileInfo(logFile, format, ...)       \
    BaseLogger::Log(logFile, log4cplus::INFO_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

#define LogFileWarn(logFile, format, ...)       \
    BaseLogger::Log(logFile, log4cplus::WARN_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

#define LogFileErr(logFile, format, ...)        \
    BaseLogger::Log(logFile, log4cplus::ERROR_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

#define LogFileFatal(logFile, format, ...)      \
    BaseLogger::Log(logFile, log4cplus::FATAL_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

/*****************************************************************************************************************************/
#define SYSTEM_LOG_PATH             "system.log"
#define LogDebug(format, ...)     \
    BaseLogger::Log(SYSTEM_LOG_PATH, log4cplus::DEBUG_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

#define LogInfo(format, ...)       \
    BaseLogger::Log(SYSTEM_LOG_PATH, log4cplus::INFO_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

#define LogWarn(format, ...)       \
    BaseLogger::Log(SYSTEM_LOG_PATH, log4cplus::WARN_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

#define LogErr(format, ...)        \
    BaseLogger::Log(SYSTEM_LOG_PATH, log4cplus::ERROR_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

#define LogFatal(format, ...)      \
    BaseLogger::Log(SYSTEM_LOG_PATH, log4cplus::FATAL_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

/*****************************************************************************************************************************/
#define MEDIA_LOG_PATH             "media.log"

#define MediaDebug(format, ...)               \
    BaseLogger::Log(MEDIA_LOG_PATH, log4cplus::DEBUG_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

#define MediaInfo(format, ...)                \
    BaseLogger::Log(MEDIA_LOG_PATH, log4cplus::INFO_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

#define MediaWarn(format, ...)                \
    BaseLogger::Log(MEDIA_LOG_PATH, log4cplus::WARN_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

#define MediaErr(format, ...)                 \
    BaseLogger::Log(MEDIA_LOG_PATH, log4cplus::ERROR_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

#define MediaFatal(format, ...)               \
    BaseLogger::Log(MEDIA_LOG_PATH, log4cplus::FATAL_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

/*****************************************************************************************************************************/
#define uns_printf(format, ...)               \
    BaseLogger::Log(NULL, log4cplus::DEBUG_LOG_LEVEL, __FILE__, __LINE__, __FUNCTION__, format, ##__VA_ARGS__)

#endif
