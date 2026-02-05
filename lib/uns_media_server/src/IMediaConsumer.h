#ifndef _I_MEDIA_CONSUMER_H_
#define _I_MEDIA_CONSUMER_H_

#include "CommandConst.h"
#include "UsrDomain.h"
#include "IMediaBase.h"

/*****************************************************************************************************************
*	流媒体服务器消费者父类，为统一管理消费者ID，构造时会由IMediaConsumerIDManager自动生成一个ConsumerID，
*	当消费者数达到最大值后，消费者ID为0，用该消费者请求流媒体时，将返回失败。
******************************************************************************************************************/

enum TeConsumerStatus
{
    ENM_CONSUMER_IDLE   =   0,
    ENM_CONSUMER_READY	=	1,
    ENM_CONSUMER_END	=	2,
    ENM_CONSUMER_ERROR	=	-1
};

class IMediaConsumer
{
public:
    IMediaConsumer();
    virtual ~IMediaConsumer(void);

    IMediaConsumer(const IMediaConsumer& p_objIMediaConsumer);
    IMediaConsumer& operator=(const IMediaConsumer& p_objIMediaConsumer);

public:
    void SetMediaSourceID(const TsMediaSourceID& mediaSourceID);
    const TsMediaSourceID& GetMediaSourceID()const;

    void SetConsumerID(int consumerID);
    int GetConsumerID()const;

    TeConsumerStatus GetStatus()const;

    //设置消费音频标志，默认是false
    void SetConsumeAudioFlag(const bool consumeAudioFlag);

    //设置媒体源，实现反向通道
    void SetMediaSource(PIMediaSource mediaSource);

    virtual void Consume(const TsMediaFrame* pmediaFrame) = 0;
    virtual void StopConsume() {}
    void ReConsume();

    virtual void ConsumeCmd(const uint cmdID, char* cmd, uint cmdLen);

    void Ready();
    virtual void Reset();

protected:
    int					nConsumerID;	//消费者ID
    TeConsumerStatus	teState;		//消费者状态

    TsMediaSourceID		tsMediaSourceID;
    bool				bConsumeAudioFlag;	//消费音频流标志，默认false
    bool				bFirstFlag;

    PIMediaSource       m_pMediaSource;
};

#endif // _I_MEDIA_CONSUMER_H_

