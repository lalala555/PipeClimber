// IpcTestDll.cpp : 定义 DLL 的导出函数。
//

#include "pch.h"
#include "framework.h"
#include "IpcTestDll.h"


// 这是导出变量的一个示例
IPCTESTDLL_API int nIpcTestDll=0;

// 这是导出函数的一个示例。
IPCTESTDLL_API int fnIpcTestDll(void)
{
    return 0;
}

// 这是已导出类的构造函数。
CIpcTestDll::CIpcTestDll()
{
    return;
}
