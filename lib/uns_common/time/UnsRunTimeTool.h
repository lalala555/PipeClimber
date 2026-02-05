#ifndef _UNS_RUN_TIME_TOOL_H_
#define _UNS_RUN_TIME_TOOL_H_

#include <string>
#include <vector>
#include "UsrCommonConst.h"

class UnsRunTimeTool
{
public:
    UnsRunTimeTool(bool output);
    UnsRunTimeTool(const char* function, int line, bool output);
    virtual ~UnsRunTimeTool(void);

    void operator ()(const char* format, ... );

    void Reset();
    void Record(const char* function, int line);

//    void Output();
    INT64 End(const char* function, int line, bool output, INT64 limitMsec = 100);

private:
    UnsRunTimeTool(const UnsRunTimeTool& p_objUnsRunTimeTool);
    UnsRunTimeTool& operator=(const UnsRunTimeTool& p_objUnsRunTimeTool);

    INT64 Output(bool output, INT64 limitMsec);

private:
    struct UnsRunTime
    {
        std::string     _function;
        int             _line;
        INT64           _upMesc;

        UnsRunTime();
        UnsRunTime(const char* function, int line);
        UnsRunTime(const UnsRunTime& runTime);
    };
    typedef std::vector<UnsRunTime> UnsRunTimeVec;

#define DETAILS_SIZE        512

    UnsRunTimeVec       m_runTimeVec;
    char                m_strDetails[DETAILS_SIZE];
    bool                m_bOutput;
};
#define RUN_TIME_BEGIN                                 UnsRunTimeTool tool(__FUNCTION__, __LINE__, false)
#define RUN_TIME_BEGIN_DETAILS(format, ...)            UnsRunTimeTool tool(__FUNCTION__, __LINE__, false);tool(format, ##__VA_ARGS__)
#define RUN_TIME_BEGIN_OUTPUT                          UnsRunTimeTool tool(__FUNCTION__, __LINE__, true)
#define RUN_TIME_BEGIN_DETAILS_OUTPUT(format, ...)     UnsRunTimeTool tool(__FUNCTION__, __LINE__, true);tool(format, ##__VA_ARGS__)
#define RUN_TIME_RECORD                                tool.Record(__FUNCTION__, __LINE__)
#define RUN_TIME_END_X                                   tool.End(__FUNCTION__, __LINE__, false)
#define RUN_TIME_END_LIMIT_X(msec)                       tool.End(__FUNCTION__, __LINE__, false, msec)
#define RUN_TIME_END_OUTPUT                            tool.End(__FUNCTION__, __LINE__, true)
#define RUN_TIME_END_LIMIT_OUTPUT(msec)                tool.End(__FUNCTION__, __LINE__, true, msec)

#endif //_UNS_RUN_TIME_TOOL_H_