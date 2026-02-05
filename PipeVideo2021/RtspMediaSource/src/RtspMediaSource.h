#ifndef _RTSPMEDIASOURCE_H_
#define _RTSPMEDIASOURCE_H_

#include <string>
#include "mediacommon.h"
#include "IMediaSource.h"
#include "SrodHwDecoder.h"

class UnsRtmpSender;
using UnsRtmpSender_Ptr = std::shared_ptr<UnsRtmpSender>;

class RtspSession;
using RtspSession_Ptr = std::shared_ptr<RtspSession>;

class SrodHwDecoder;
using SrodHwDecoder_Ptr = std::shared_ptr<SrodHwDecoder>;

class RtspMediaSource : public IMediaSource
{
public:
    RtspMediaSource(void);
    virtual ~RtspMediaSource(void);

    virtual int init(const char* p_url, const char* p_user, const char* p_pwd, int p_streamID);
    virtual void uninit();
    virtual int openStream(CallbackFrame p_cbFrame, CallbackRemovesignal p_cbRemoveSignal, void* p_dwUser);
    virtual int closeStream(void* p_dwUser);
    virtual bool SetVideoMirrorSource(const int type);

private:
    RtspMediaSource(const RtspMediaSource& ) = delete;
    RtspMediaSource& operator=(const RtspMediaSource& ) = delete;

    static void __stdcall callbackConnected(int errCode, void* dwUser);
    static void __stdcall callbackFrame(void* frame, void* dwUser);
    void callbackConnected(int errCode);
    void callbackFrame(void* frame);

private:
    std::string		    m_strUri;
    std::string		    m_user;
    std::string		    m_pwd;
    RtspSession_Ptr		m_rtspSession;
    SrodHwDecoder_Ptr   m_hwDecoder;
    bool				m_bFirst;

    CallbackFrame		m_cbFrame;
    void*			    m_dwUser;
    UnsRtmpSender_Ptr   m_rtmpSender;
    unsigned int        m_rtmpCnt;
};

#endif //_RTSPMEDIASOURCE_H_