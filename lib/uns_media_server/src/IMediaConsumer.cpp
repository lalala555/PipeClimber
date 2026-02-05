#include "IMediaConsumer.h"
#include <memory.h>
#include "MediaConsumerIDMgr.h"

IMediaConsumer::IMediaConsumer()
    : nConsumerID(0)
    , teState(ENM_CONSUMER_IDLE)
    , bConsumeAudioFlag(false)
    , bFirstFlag(true)
    , m_pMediaSource(NULL)
{
    memset(&tsMediaSourceID, 0, sizeof(TsMediaSourceID));

    MediaConsumerIDMgr* pIDMgr = MediaConsumerIDMgr::GetInstance();
    nConsumerID = pIDMgr->ApplyConsumerID();
}

IMediaConsumer::~IMediaConsumer(void)
{
    MediaConsumerIDMgr* pIDMgr = MediaConsumerIDMgr::GetInstance();
    pIDMgr->RecoverConsumerID(nConsumerID);
}


IMediaConsumer::IMediaConsumer(const IMediaConsumer& p_objTcMediaConsumer)
{
    nConsumerID = p_objTcMediaConsumer.nConsumerID;
    teState = p_objTcMediaConsumer.teState;
    tsMediaSourceID = p_objTcMediaConsumer.tsMediaSourceID;
    bConsumeAudioFlag = p_objTcMediaConsumer.bConsumeAudioFlag;
    bFirstFlag = p_objTcMediaConsumer.bFirstFlag;
}

IMediaConsumer& IMediaConsumer::operator =(const IMediaConsumer& p_objTcMediaConsumer)
{
    if (this == &p_objTcMediaConsumer)
        return *this;

    nConsumerID = p_objTcMediaConsumer.nConsumerID;
    teState = p_objTcMediaConsumer.teState;
    tsMediaSourceID = p_objTcMediaConsumer.tsMediaSourceID;
    bConsumeAudioFlag = p_objTcMediaConsumer.bConsumeAudioFlag;
    bFirstFlag = p_objTcMediaConsumer.bFirstFlag;

    return *this;
}

void IMediaConsumer::SetMediaSourceID(const TsMediaSourceID& mediaSourceID)
{
    memcpy(&tsMediaSourceID, &mediaSourceID, sizeof(TsMediaSourceID));
}
const TsMediaSourceID& IMediaConsumer::GetMediaSourceID()const
{
    return tsMediaSourceID;
}

void IMediaConsumer::SetConsumerID(int consumerID)
{
    nConsumerID = consumerID;
}
int IMediaConsumer::GetConsumerID()const
{
    return nConsumerID;
}

TeConsumerStatus IMediaConsumer::GetStatus()const
{
    return teState;
}

void IMediaConsumer::SetConsumeAudioFlag(const bool consumeAudioFlag)
{
    bConsumeAudioFlag = consumeAudioFlag;
}

void IMediaConsumer::SetMediaSource(PIMediaSource mediaSource)
{
    m_pMediaSource = mediaSource;
}

void IMediaConsumer::ReConsume()
{
    bFirstFlag = true;
}

void IMediaConsumer::ConsumeCmd(const uint cmdID, char* cmd, uint cmdLen)
{
}

void IMediaConsumer::Ready()
{
    teState = ENM_CONSUMER_READY;
}

void IMediaConsumer::Reset()
{
    if (teState != ENM_CONSUMER_IDLE)
    {
        teState = ENM_CONSUMER_IDLE;
        memset(&tsMediaSourceID, 0, sizeof(TsMediaSourceID));
        bConsumeAudioFlag = false;
        bFirstFlag = true;
        m_pMediaSource = NULL;
    }
}

