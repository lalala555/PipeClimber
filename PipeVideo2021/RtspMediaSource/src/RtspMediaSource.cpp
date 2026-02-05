#include "RtspMediaSource.h"
#include <string.h>
#include "OnvifSdk.h"
#include "RtspSession.h"
#include "SrodError.pb.h"
#include "MediaFactory.h"
#include <string>
#include "logger.h"
#include "UnsRtmpSender.h"

IMediaSource* MediaFactory::createRtspSource()
{
    return new RtspMediaSource();
}

RtspMediaSource::RtspMediaSource(void)
    : m_rtspSession(nullptr)
    , m_rtmpSender(nullptr)
    , m_rtmpCnt(0)
    , m_hwDecoder(nullptr)
{
}

RtspMediaSource::~RtspMediaSource(void)
{
    closeStream(nullptr);
}

int RtspMediaSource::init(const char* p_url, const char* p_user, const char* p_pwd, int p_streamID)
{
    //软件解码
    if (nullptr == strstr(p_url, "rtsp"))
    {
        char szStreamUri[128] = { 0 };
        int nRet = GetStreamUri(p_url, p_user, p_pwd, p_streamID, szStreamUri);
        if (Srod::Error::SROD_ERR_SUCCESS != nRet)
            return nRet;
        m_strUri = std::string(szStreamUri);
    }
    else
        m_strUri = std::string(p_url);
    m_user = std::string(p_user);
    m_pwd = std::string(p_pwd);

    m_bFirst = true;
    m_rtspSession = std::make_shared<RtspSession>();
    m_rtspSession->setURL(m_strUri.c_str(), p_user, p_pwd);
    m_rtspSession->setFrameCallback(RtspMediaSource::callbackConnected, RtspMediaSource::callbackFrame, nullptr, this);
    m_rtspSession->setChannelID(1);

    //硬件解码，延迟400ms，暂不采用
    /* m_bFirst = true;
     m_hwDecoder = std::make_shared<SrodHwDecoder>();
     m_hwDecoder->setFrameCallback(RtspMediaSource::callbackConnected, RtspMediaSource::callbackFrame, this);*/


#ifdef ENABLE_RTMP
    //UnsRtmpSender::initRtmpParam("192.168.16.105", 1935, "live");
    UnsRtmpSender::initRtmpParam("150.138.181.93", 1935, "live");
#endif
    return Srod::Error::SROD_ERR_SUCCESS;
}

void RtspMediaSource::uninit()
{
    // m_rtspSession->stop();
}

int RtspMediaSource::openStream(CallbackFrame p_cbFrame, CallbackRemovesignal p_cbRemoveSignal, void* p_dwUser)
{
    m_cbFrame = p_cbFrame;
    m_dwUser = p_dwUser;

    if (nullptr == m_rtspSession)
        return Srod::Error::SROD_ERR_NOT_READY;
    m_rtspSession->start();
    //硬件解码，暂时屏蔽
    /*if (nullptr == m_hwDecoder)
    	return Srod::Error::SROD_ERR_NOT_READY;
    m_hwDecoder->run();*/
    return Srod::Error::SROD_ERR_SUCCESS;
}

int RtspMediaSource::closeStream(void* p_playHandle)
{
    m_cbFrame = nullptr;
    m_dwUser = 0;
    if (nullptr == m_rtspSession)
        return Srod::Error::SROD_ERR_SUCCESS;
    m_rtspSession->stop();
    m_rtspSession = nullptr;
    return Srod::Error::SROD_ERR_SUCCESS;
}

bool RtspMediaSource::SetVideoMirrorSource(const int type)
{
    return true;
}

void __stdcall RtspMediaSource::callbackConnected(int errCode, void* dwUser)
{
    if (nullptr == dwUser)
        return;
    RtspMediaSource* obj = (RtspMediaSource*)dwUser;
    obj->callbackConnected(errCode);
}

void RtspMediaSource::callbackConnected(int errCode)
{

}

void __stdcall RtspMediaSource::callbackFrame(void* frame, void* dwUser)
{
    if (nullptr == dwUser)
        return;
    RtspMediaSource* obj = (RtspMediaSource*)dwUser;
    obj->callbackFrame(frame);
}

void RtspMediaSource::callbackFrame(void* frame)
{
    if (nullptr == m_cbFrame)
        return;

    if (m_bFirst)
    {
        SrodFrame* srodFrame = (SrodFrame*)frame;
        if (FRAME_I != srodFrame->_head._frameType)
            return;
        m_bFirst = false;
    }
    //硬件解码，暂时屏蔽
    /* AVFrame* srodFrame;
     if (m_bFirst)
     {
    	 srodFrame = (AVFrame*)frame;
     }*/
    m_cbFrame(frame, m_dwUser);
#ifdef ENABLE_RTMP
    if (nullptr == m_rtmpSender || UnsRtmpSender::RTMP_DISCONNECT == m_rtmpSender->isConnected())
    {
        m_rtmpSender = std::make_shared<UnsRtmpSender>();
        std::string index = "test_" + std::to_string((long)this);
        m_rtmpSender->RTMP264_Connect(index, true);
        //m_rtmpSender->RTMP264_Connect(index);
    }

    if (m_rtmpSender && UnsRtmpSender::RTMP_CONNECTED == m_rtmpSender->isConnected())
    {
        m_rtmpCnt++;
        int nRet = m_rtmpSender->RTMP264_Send((SrodFrame*)frame);
        if (Srod::Error::SROD_ERR_SUCCESS != nRet)
        {
            if (Srod::Error::SROD_ERR_NOT_READY != nRet)
                m_rtmpSender->RTMP264_Close(__FILE__, __LINE__);
        }
    }
#endif
}