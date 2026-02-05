#ifndef _UNS_OUTPUT_DEBUG_H_
#define _UNS_OUTPUT_DEBUG_H_

class UnsOutputDebug
{
public:
    UnsOutputDebug(int timePrecision = 0);
    ~UnsOutputDebug(void);

public:
    void operator ()(const char* format, ... );

private:
    int     m_nTimePrecision;   //时间精度，0 秒， 1 毫秒，2 无时间

};

void UnsHexPrintf(const char* str);

#define UnsOutputDebugObject		UnsOutputDebug(0)
#define UnsOutputDebugObjectMsec	UnsOutputDebug(1)
#define UnsOutputDebugObjectNTime   UnsOutputDebug(2)

/************************************************************************
**概述：
*		格式化字符串宏
**输入参数：
*		format：以\0结尾的字符串，支持%d%s等表达式
*		... ：可变参数，参数类型和个数必须与format中的格式一致，不然可能会导致崩溃
**输出参数：
*		无
**返回值：
*		string，格式化后的字符串
**功能：
*	记录日志宏，使用方式如：
*	比如，uns_output_debug("Testprintf_%d_%s_%d\n", 1, "test", 2);返回的字符串为 ：　Testprintf_1_test_2
*	输出字符串的最大长度是2048个字符，超出的部分将被丢弃。
************************************************************************/
#define unsOutputDebug(format, ...)		UnsOutputDebugObject(format, ##__VA_ARGS__)

#define unsOutputDebugMsec(format, ...)		UnsOutputDebugObjectMsec(format, ##__VA_ARGS__)

#define unsOutputDebugNTime(format, ...)		UnsOutputDebugObjectNTime(format, ##__VA_ARGS__)

#endif//_UNS_OUTPUT_DEBUG_H_
