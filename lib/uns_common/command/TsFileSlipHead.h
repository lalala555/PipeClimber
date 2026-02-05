#ifndef _TS_FILE_SLIP_HEAD_H_
#define _TS_FILE_SLIP_HEAD_H_

/**********************************************************************/
//此处用于控制文件编译字节对齐，拷贝时两行注释间内容需一起拷贝，
//结束处的“恢复默认对齐状态”部分也要一起拷贝，否则win32下pragma pack入栈出栈不匹配
#ifdef WIN32
    #pragma pack(push, 1)
#endif

#ifndef WIN32
    #ifndef _PACKED_1_
        #define _PACKED_1_ __attribute__((packed, aligned(1)))	// for gcc
    #endif
#else
    #ifndef _PACKED_1_
        #define _PACKED_1_
    #endif
#endif
/**********************************************************************/

typedef struct TsFileSlipHead
{
    unsigned int	nSize;	//文件总大小
    unsigned int	nPos;	//当前数据开始位置
    unsigned int	nLen;	//到前数据长度
} _PACKED_1_ TsFileSlipHead;

const int CST_FILE_SLIP_HEAD_LEN = sizeof(TsFileSlipHead);

/**********************************************************************/
//恢复默认对齐状态
#ifdef WIN32
    #pragma pack(pop)
#endif
/**********************************************************************/

#endif //_TS_FILE_SLIP_HEAD_H_