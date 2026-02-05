#include "UnsRunTimeTool.h"
#include <stdio.h>
#include "TcUnsTime.h"
// #include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include "BaseLogger.h"
UnsRunTimeTool::UnsRunTime::UnsRunTime()
    : _function("")
    , _line(0)
    , _upMesc(0)
{
}
UnsRunTimeTool::UnsRunTime::UnsRunTime(const char* function, int line)
    : _function(function)
    , _line(line)
{
    _upMesc = TcUnsTime::GetUpTimeMesc();
}
UnsRunTimeTool::UnsRunTime::UnsRunTime(const UnsRunTime& runTime)
    : _function(runTime._function)
    , _line(runTime._line)
    , _upMesc(runTime._upMesc)
{
}



UnsRunTimeTool::UnsRunTimeTool(bool output)
{
    m_strDetails[0] = '\0';
    m_bOutput = output;
}
UnsRunTimeTool::UnsRunTimeTool(const char* function, int line, bool output)
{
    m_runTimeVec.push_back(UnsRunTime(function, line));
    m_strDetails[0] = '\0';
    m_bOutput = output;
}

UnsRunTimeTool::~UnsRunTimeTool(void)
{
    Output(m_bOutput, 100);
}

void UnsRunTimeTool::operator()(const char* format, ...)
{
    if (format == NULL)
    {
        //直接中断，va_start方法如果遇到空指针会中断的。
        return ;
    }

    va_list ap;
    va_start( ap, format );
    int c = vsnprintf(m_strDetails, DETAILS_SIZE, format, ap);
    va_end( ap );

#if defined(__WIN32__) || defined(_WIN32)
    /************************************************************************
    如果格式化后的字符串（源串）长度小于或者等于count，则拷贝源串到buffer，并返回源串长度。
    如果格式化后的字符串（源串）长度大于count，则拷贝源串的前count个字符到buffer，并返回一个负数。
    ************************************************************************/
    if (c <= 0)
        m_strDetails[DETAILS_SIZE - 1] = '\0';
#else
    if (c >= DETAILS_SIZE)
        m_strDetails[DETAILS_SIZE - 1] = '\0';
#endif
}

void UnsRunTimeTool::Reset()
{
    m_runTimeVec.clear();
}

void UnsRunTimeTool::Record(const char* function, int line)
{
    m_runTimeVec.push_back(UnsRunTime(function, line));
}

INT64 UnsRunTimeTool::End(const char* function, int line, bool output, INT64 limitMsec)
{
    m_runTimeVec.push_back(UnsRunTime(function, line));
    return Output(output, limitMsec);
}

INT64 UnsRunTimeTool::Output(bool output, INT64 limitMsec)
{
    INT64 nTotalWaste = 0;
    int nSize = m_runTimeVec.size();
    if (0 == nSize)
        return nTotalWaste;

    int nPos = 0;
    const int MSG_SIZE = 1000;
    char szMsg[MSG_SIZE] = {0};
    bool bOutput = false;
    do
    {
        if (1 == nSize)
        {
            UnsRunTime* pBegin = &m_runTimeVec.at(0);
            INT64 nCurrUpTime = TcUnsTime::GetUpTimeMesc();
            nTotalWaste = nCurrUpTime - pBegin->_upMesc;
            if (!output || nTotalWaste < limitMsec)
                break;
            bOutput = true;
            snprintf(szMsg, MSG_SIZE, "RunTime Begin at:{%s %d} wast:%lld\n", pBegin->_function.c_str(), pBegin->_line, nTotalWaste);
        }
        else
        {
            UnsRunTime* pBegin = &m_runTimeVec.at(0);
            UnsRunTime* pEnd = &m_runTimeVec.at(nSize - 1);
            nTotalWaste = pEnd->_upMesc - pBegin->_upMesc;
            if (!output || nTotalWaste <= limitMsec)
                break;

            nPos += snprintf(szMsg + nPos, MSG_SIZE - nPos, "RunTime Begin{%s %d}", pBegin->_function.c_str(), pBegin->_line);
            for (int i = 1; i < nSize; ++i)
            {
                UnsRunTime* pLast = &m_runTimeVec.at(i - 1);
                UnsRunTime* pCurr = &m_runTimeVec.at(i);
                nPos += snprintf(szMsg + nPos, MSG_SIZE - nPos, "-{%s %d:%lld}", pCurr->_function.c_str(), pCurr->_line, pCurr->_upMesc - pLast->_upMesc);
                if (i != nSize - 1)
                    continue;

                bOutput = true;
                nPos += snprintf(szMsg + nPos, MSG_SIZE - nPos, "total:%lld\n", nTotalWaste);
            }
        }
    }
    while (0);

    m_runTimeVec.clear();
    if (bOutput)
    {
        if ('\0' == m_strDetails[0])
            LogFileInfo("basedataRunTimeOut.log", "%s\n", szMsg);
        else
            LogFileInfo("basedataRunTimeOut.log", "%s\n%s\n", m_strDetails, szMsg);
    }
    return nTotalWaste;
}