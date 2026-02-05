#ifndef _HttpMediaSource_H_
#define _HttpMediaSource_H_

#include <string>
#include "mediacommon.h"
#include "IMediaSource.h"

class UnsRtmpSender;
using UnsRtmpSender_Ptr = std::shared_ptr<UnsRtmpSender>;

class HttpSession;
using HttpSession_Ptr = std::shared_ptr<HttpSession>;

class HttpMediaSource : public IMediaSource
{
public:
    HttpMediaSource(void);
    virtual ~HttpMediaSource(void);

    virtual int init(const char* p_url, const char* p_user, const char* p_pwd, int p_streamID);
    virtual void uninit();
    virtual int openStream(CallbackFrame p_cbFrame, CallbackRemovesignal p_cbRemoveSignal, void* p_dwUser);
    virtual int closeStream(void* p_dwUser);
    virtual bool SetVideoMirrorSource(const int type);

private:
    HttpMediaSource(const HttpMediaSource& ) = delete;
    HttpMediaSource& operator=(const HttpMediaSource& ) = delete;

    static void __stdcall callbackConnected(int errCode, void* dwUser);
    static void __stdcall callbackFrame(void* frame, void* dwUser);
    void callbackConnected(int errCode);
    //void callbackFrame(void* frame);

private:
    std::string		    m_strUri;
    std::string		    m_user;
    std::string		    m_pwd;
    HttpSession_Ptr		m_httpSession;
    bool				m_bFirst;

    /* CallbackFrame		m_cbFrame;
     void*			    m_dwUser;*/
    UnsRtmpSender_Ptr   m_rtmpSender;
    unsigned int        m_rtmpCnt;
};

#endif //_HttpMediaSource_H_