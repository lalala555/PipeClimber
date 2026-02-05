#include "UnsMemoryTool.h"
#include <stdio.h>
#include "UnsOutputDebug.h"

void PrintMemory(const unsigned char* src, unsigned int len)
{
	char szInfo[1024] = { 0 };
	int nPos = 0;
	for (int i = 0; i < len; ++i)
	{
		unsigned char ch = (unsigned char)src[i];
		nPos += sprintf(szInfo + nPos, "%02x ", ch);
	}
	unsOutputDebug("%s\n", szInfo);
}
