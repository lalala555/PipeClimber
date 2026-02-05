#include "UnsOutputDebug.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include "TcUnsTime.h"
#if defined(__WIN32__) || defined(_WIN32)
#include <windows.h>
#endif

#define  PRINTF_MAX_SIZE 1024

UnsOutputDebug::UnsOutputDebug(int timePrecision)
    : m_nTimePrecision(timePrecision)
{
}

UnsOutputDebug::~UnsOutputDebug(void)
{
}

void UnsOutputDebug::operator()(const char* format, ...)
{
    if (format == NULL)
    {
        //直接中断，va_start方法如果遇到空指针会中断的。
        return ;
    }

    char szInfo[PRINTF_MAX_SIZE] = {0};

    char szTime[32] = {0};
    int nLen = 0;
    if (0 == m_nTimePrecision)
        nLen = sprintf(szInfo, "%s ", TcUnsTime::GetCurrentDataTime(szInfo));
    else if (1 == m_nTimePrecision)
        nLen = sprintf(szInfo, "%lld ", TcUnsTime::GetMilliseconds());

    int nSize = PRINTF_MAX_SIZE - nLen;

    va_list ap;
    va_start( ap, format );
    int c = vsnprintf( szInfo + nLen, nSize, format, ap);
    va_end( ap );

#if defined(__WIN32__) || defined(_WIN32)
    /************************************************************************
    如果格式化后的字符串（源串）长度小于或者等于count，则拷贝源串到buffer，并返回源串长度。
    如果格式化后的字符串（源串）长度大于count，则拷贝源串的前count个字符到buffer，并返回一个负数。
    ************************************************************************/
    if (c <= 0)
        szInfo[PRINTF_MAX_SIZE - 1] = '\0';
    OutputDebugString(szInfo);
#else
    if (c >= nSize)
        szInfo[PRINTF_MAX_SIZE - 1] = '\0';
    printf("%s", szInfo);
#endif
}

void UnsHexPrintf(const char* str)
{
    int nLen = strlen(str);
    if (0 >= nLen)
        return;

    char szBuff[1024] = {0};
    int nPos = 0;
    nPos += sprintf(szBuff + nPos, "strLen:%d\n", nLen);
    for (int i = 0; i < nLen; ++i)
    {
        if (nPos > 1020)
            break;

        unsigned char ch = str[i];
        nPos += sprintf(szBuff + nPos, "%02x ", ch);
    }
    szBuff[nPos] = '\n';

    unsOutputDebugNTime("%s", szBuff);
}


