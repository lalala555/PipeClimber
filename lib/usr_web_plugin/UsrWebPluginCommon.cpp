#include "UsrWebPluginCommon.h"
#include <windows.h>
#include <atlconv.h>
#include <stdio.h>

//windows下获取当前dll的句柄
HMODULE GetSelfModuleHandle()
{
    MEMORY_BASIC_INFORMATION mbi;
    return ((::VirtualQuery(GetSelfModuleHandle, &mbi, sizeof(mbi)) != 0) ? (HMODULE)mbi.AllocationBase : NULL);
}

char* GetSelfModuleHandlePath()
{
    static char szPath[MAX_PATH] = {0};

    if (0 == strlen(szPath))
    {
        GetModuleFileNameA(GetSelfModuleHandle(), szPath, MAX_PATH);
        char* pszPos = strrchr(szPath, '\\');
        szPath[pszPos - szPath] = '\0';
    }

    return szPath;
}

#define  PRINTF_MAX_SIZE 1024
void PluginOutputDebug(const char * format, ...)
{
	if (format == NULL)
	{
		//直接中断，va_start方法如果遇到空指针会中断的。
		return ;
	}

    char szInfo[PRINTF_MAX_SIZE] = {0};

    //char szTime[32] = {0};
    //int nLen = sprintf(szInfo, "%s ", TcUnsTime::GetCurrentDataTime(szInfo));

    int nSize = PRINTF_MAX_SIZE/* - nLen*/;

	va_list ap;
	va_start( ap, format );
	int c = vsnprintf( szInfo /*+ nLen*/, nSize, format, ap);
    va_end( ap );

    /************************************************************************
    如果格式化后的字符串（源串）长度小于或者等于count，则拷贝源串到buffer，并返回源串长度。
    如果格式化后的字符串（源串）长度大于count，则拷贝源串的前count个字符到buffer，并返回一个负数。
    ************************************************************************/
	if (c <= 0)
	{
        szInfo[PRINTF_MAX_SIZE -1] = '\0';
    }
    USES_CONVERSION; 
    OutputDebugString(A2CW(szInfo));
}
