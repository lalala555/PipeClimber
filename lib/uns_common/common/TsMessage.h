#ifndef _TS_MESSAGE_H_
#define _TS_MESSAGE_H_

#include "TcDataQueue.h"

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

#define UNS_MSG_LEN		260

//消息体
typedef struct TsMessage
{
    //HANDLE			hFrom;					//消息来源
    //HANDLE			hTo;					//消息去向

    unsigned int	nCommandID;				//命令ID
    unsigned short	nMsgLen;
    char			szBuff[UNS_MSG_LEN];	//命令buffer
} _PACKED_1_ TsMessage;

/**********************************************************************/
//恢复默认对齐状态
#ifdef WIN32
    #pragma pack(pop)
#endif
/**********************************************************************/

typedef TsMessage* PTsMessage;

typedef TcDataQueue<TsMessage>	TcMsgQueue;
typedef TcMsgQueue*				PTcMsgQueue;

#endif //_TS_MESSAGE_H_
