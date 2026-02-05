#include "HttpMediaSource.h"
#include <string.h>
//#include "OnvifSdk.h"
#include "HttpSession.h"
#include "SrodError.pb.h"
#include "MediaFactory.h"
#include <string>
//#include "logger.h"
//#include "UnsRtmpSender.h"

//int IMediaSource::m_sensitivitySec = 10;
//int IMediaSource::m_timeoutSec = 5;
//bool IMediaSource::m_autoReconnect = true;
//int IMediaSource::m_intervalSec = 5;
IMediaSource* MediaFactory::createSource()
{
    return new HttpMediaSource();
}

HttpMediaSource::HttpMediaSource(void)
    : m_httpSession(nullptr)
    , m_rtmpSender(nullptr)
    , m_rtmpCnt(0)
{
}

HttpMediaSource::~HttpMediaSource(void)
{
    closeStream(nullptr);
}

int HttpMediaSource::init(const char* p_url, const char* p_user, const char* p_pwd, int p_streamID)
{
    m_strUri = std::string("http://192.168.16.251:8080/");
    // m_user = std::string(p_user);
    // m_pwd = std::string(p_pwd);

    m_bFirst = true;
    m_httpSession = std::make_shared<HttpSession>();
    m_httpSession->setURL(m_strUri.c_str(), p_user, p_pwd);
    // m_httpSession->setFrameCallback(HttpMediaSource::callbackConnected, HttpMediaSource::callbackFrame, nullptr, this);
    m_httpSession->setChannelID(1);
#ifdef ENABLE_RTMP
    //UnsRtmpSender::initRtmpParam("192.168.16.105", 1935, "live");
    UnsRtmpSender::initRtmpParam("150.138.181.93", 1935, "live");
#endif
    return Srod::Error::SROD_ERR_SUCCESS;
}

void HttpMediaSource::uninit()
{
    m_httpSession->stop();
}

int HttpMediaSource::openStream(CallbackFrame p_cbFrame, CallbackRemovesignal p_cbRemoveSignal, void* p_dwUser)
{
    // m_cbFrame = p_cbFrame;
    // m_dwUser = p_dwUser;
    if (nullptr == m_httpSession)
        return Srod::Error::SROD_ERR_NOT_READY;
    m_httpSession->start(p_cbFrame, p_dwUser);
    return Srod::Error::SROD_ERR_SUCCESS;
}

int HttpMediaSource::closeStream(void* p_playHandle)
{
    // m_cbFrame = nullptr;
    // m_dwUser = 0;
    if (nullptr == m_httpSession)
        return Srod::Error::SROD_ERR_SUCCESS;
    m_httpSession->stop();
    m_httpSession = nullptr;
    return Srod::Error::SROD_ERR_SUCCESS;
}

bool HttpMediaSource::SetVideoMirrorSource(const int type)
{
    return true;
}
void __stdcall HttpMediaSource::callbackConnected(int errCode, void* dwUser)
{
    if (nullptr == dwUser)
        return;
    HttpMediaSource* obj = (HttpMediaSource*)dwUser;
    obj->callbackConnected(errCode);
}

void HttpMediaSource::callbackConnected(int errCode)
{

}