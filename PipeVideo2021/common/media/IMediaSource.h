#ifndef _IMEDIASOURCE_H_
#define _IMEDIASOURCE_H_

#include "mediacommon.h"

class IMediaSource
{
public:
    IMediaSource(void) {};
    virtual ~IMediaSource(void) {};

    virtual int init(const char* p_url, const char* p_user, const char* p_pwd, int p_streamID) = 0;
    virtual void uninit() = 0;
    virtual int openStream(CallbackFrame p_cbFrame, CallbackRemovesignal p_cbRemoveSignal, void* p_dwUser) = 0;
    virtual int closeStream(void* p_dwUser) = 0;
    virtual bool SetVideoMirrorSource(const int type) = 0;

private:
    IMediaSource(const IMediaSource& p_objIMediaSource) = delete;
    IMediaSource& operator=(const IMediaSource& p_objIMediaSource) = delete;

public:
    static int  m_sensitivitySec;
    static int  m_timeoutSec;
    static bool m_autoReconnect;
    static int  m_intervalSec;
};


#endif //_IMEDIASOURCE_H_