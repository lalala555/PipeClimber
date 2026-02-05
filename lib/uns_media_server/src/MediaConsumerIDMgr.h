#ifndef _MEDIA_CONSUMER_ID_MGR_H_
#define _MEDIA_CONSUMER_ID_MGR_H_

#include "TcUnsMutex.h"

#define INVALID_CONSUMER_ID		0	//无效的消费者ID
#define MAX_CONSUMER_ID			1024	//最大分发数

/************************************************************************
* 概    述：媒体消费者ID管理工具
* 说    明：
*			用与统一管理媒体消费者ID，包括生成和释放
************************************************************************/
class MediaConsumerIDMgr
{
public:
    static MediaConsumerIDMgr* GetInstance();
    virtual ~MediaConsumerIDMgr(void);

    /************************************************************************
    * 概    述：申请消费者ID
    * 返 回 值：
    *			0 表示消费者已满，> 0 表示有效的消费者ID
    ************************************************************************/
    int ApplyConsumerID();

    /************************************************************************
    * 概    述：回收消费者ID
    * 输    入：
    *			p_nConsumerID表示需要回收的消费者ID，以便后续使用
    ************************************************************************/
    void RecoverConsumerID(const int p_nConsumerID);

private:
    MediaConsumerIDMgr(void);

private:
    TcUnsMutex				mutex;
    char					sConsumerID[MAX_CONSUMER_ID];//标识消费者ID，0表示空闲，1表示已使用
};

typedef MediaConsumerIDMgr*	PPMediaConsumerIDMgr;

#endif // _MEDIA_CONSUMER_ID_MGR_H_
