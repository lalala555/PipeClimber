#ifndef _REMOTE_CONSUMER_MGR_H_
#define _REMOTE_CONSUMER_MGR_H_

#include "TcUnsThread.h"
#include "TcUnsMutex.h"
#include "RemoteConsumer.h"
#include <vector>
#include "IMediaSourceMgrV2.h"

typedef std::vector<PRemoteConsumer> PRemoteConsumerVec;

/************************************************************************************************************
*	远程消费者管理类，用于管理需要使用网络Socket的消费者
************************************************************************************************************/
class RemoteConsumerMgr : public TcUnsThread
{
public:
    RemoteConsumerMgr();
    virtual ~RemoteConsumerMgr(void);

    void SetMediaSourceMgr(PIMediaSourceMgrV2 pMediaSourceMgr);

    /************************************************************************
    * 方法概述：
    *		视频请求
    * 输出参数：
    *		p_nConsumerID	:	消费者ID
    ************************************************************************/
    int handleVideoRequest(const TsMediaSourceID& mediaSourceID, const TcUnsSocket& dataChannelSocket, unsigned short& consumerID);

    /************************************************************************
    * 方法概述：
    *		视频停止
    * 输入参数：
    *		p_nConsumerID	:	消费者ID
    ************************************************************************/
    int handleVideoClose(const int p_nConsumerID);

    int StartTalkback(int consumerID);
    int StopTalkback(int consumerID);


    /************************************************************************
    * 方法概述：
    *		开启音频
    * 输入参数：
    *		p_nConsumerID	:	消费者ID
    ************************************************************************/
    int handleStartAudio(const int p_nConsumerID);

    /************************************************************************
    * 方法概述：
    *		关闭音频
    * 输入参数：
    *		p_nConsumerID	:	消费者ID
    ************************************************************************/
    int handleStopAudio(const int p_nConsumerID);

protected:
    virtual bool BeforeThreadStart();
    virtual bool AfterThreadStop();
    virtual int Thread();

    void RecoveryConsumer(IMediaConsumer* mediaConsumer);

    virtual PRemoteConsumer GetUsableConsumer() = 0;
    virtual const char* GetUnusableRobot();

protected:
    TcUnsMutex				m_mutex;
    PRemoteConsumerVec		m_arrWorkingConsumer;			//所有的实时视频消费者
    PIMediaSourceMgrV2		m_pMediaSourceMgr;

    int						m_nCheckCount;
};

typedef RemoteConsumerMgr* PRemoteConsumerMgr;

#endif // _REMOTE_CONSUMER_MGR_H_
