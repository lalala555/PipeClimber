#ifndef _RTSPSESSION_H_
#define _RTSPSESSION_H_

#include <thread>
#include <atomic>
#include "UsageEnvironment.hh"
#include "RTSPClient.hh"
#include "mediacommon.h"

using Thread_Ptr = std::shared_ptr<std::thread>;
class RtspSession
{
public:
    RtspSession();
    virtual ~RtspSession();

    void setURL(const char* p_rtspURL, const char* name, const char* pwd);
    void setRequireBackChannel(bool requireBackChannel);    //”Ô“Ù∂‘Ω≤Ω”ø⁄
    void setFrameCallback(CallbackConnected cbConnected, CallbackFrame cbFrame, CallbackDataCapture cbAudioCapture, void* user);
    void setChannelID(int channelID);
    bool start();
    bool stop();

private:
    virtual int doThread();
    int openURL(UsageEnvironment& env, char const* progName, char const* rtspURL, int debugLevel);

private:
    // RTSP 'response handlers':
    static void continueAfterOptions(RTSPClient* rtspClient, int resultCode, char* resultString);
    static void continueAfterDESCRIBE(RTSPClient* rtspClient, int resultCode, char* resultString);
    static void continueAfterSETUP(RTSPClient* rtspClient, int resultCode, char* resultString);
    static void continueAfterPLAY(RTSPClient* rtspClient, int resultCode, char* resultString);

    // Other event handler functions:
    static void subsessionAfterPlaying(void* clientData); // called when a stream's subsession (e.g., audio or video substream) ends
    static void subsessionByeHandler(void* clientData); // called when a RTCP "BYE" is received for a subsession
    static void streamTimerHandler(void* clientData);
    // called at the end of a stream's expected duration (if the stream has not already signaled its end using a RTCP "BYE")

    // Used to iterate through each stream's 'subsessions', setting up each one:
    static void setupNextSubsession(RTSPClient* rtspClient);

    // Used to shut down and close a stream (including its "RTSPClient" object):
    static void shutdownStream(RTSPClient* rtspClient, int exitCode = 1);

private:
    TaskScheduler*              m_scheduler;
    UsageEnvironment*           m_env;
    RTSPClient*                 m_rtspClient;
    Thread_Ptr					m_thread;
    std::atomic<bool>			m_running;

    std::string                 m_rtspUrl;
    Authenticator               m_Authenticator;
    bool                        m_bRequireBackChannel;
    CallbackConnected           m_funRtspConnected;
    CallbackFrame	            m_funCbFrame;
    CallbackDataCapture         m_funCbAudioCapture;
    void*					    m_rtspUser;
    int                         m_channelID;

    char                        m_eventLoopWatchVariable;
};

#endif //_RTSPSESSION_H_