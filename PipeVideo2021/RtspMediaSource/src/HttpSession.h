#ifndef _HttpSession_H_
#define _HttpSession_H_

#include <thread>
#include <atomic>
#include <mutex>
#include <vector>
#include "mediacommon.h"
static CallbackFrame		        m_cbFrame;
static std::vector<void*>		    m_dwUserVec;
static std::mutex				    m_Mutex;

using Thread_Ptr = std::shared_ptr<std::thread>;
class HttpSession
{
public:
    HttpSession();
    virtual ~HttpSession();

    void setURL(const char* p_rtspURL, const char* name, const char* pwd);
    void setRequireBackChannel(bool requireBackChannel);    //语音对讲接口
    void setFrameCallback(CallbackConnected cbConnected, CallbackFrame cbFrame, CallbackDataCapture cbAudioCapture, void* user);
    void setChannelID(int channelID);
    bool start(CallbackFrame p_cbFrame, void* m_dwUser);
    bool stop();
    int GetConnect();

private:
    virtual int doThread();
private:
    Thread_Ptr					m_thread;
    std::atomic<bool>			m_running;
    std::string                 m_rtspUrl;
    bool                        m_bRequireBackChannel;
    CallbackConnected           m_funRtspConnected;
    CallbackFrame	            m_funCbFrame;
    CallbackDataCapture         m_funCbAudioCapture;
    void*					    m_rtspUser;
    int                         m_channelID;
    char                        m_eventLoopWatchVariable;
    //std::Mutex m_mutex;
public:
    bool IsConnect;
};

#endif //_HttpSession_H_