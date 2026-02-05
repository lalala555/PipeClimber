#ifndef _TC_RTSP_SESSION_H_
#define _TC_RTSP_SESSION_H_

#include "TcUnsThread.h"
#include "UsageEnvironment.hh"
#include "RTSPClient.hh"
#include "RTSPClientCommon.h"

class RTSPSession : public TcUnsThread
{
public:
    RTSPSession();
    virtual ~RTSPSession();

    void SetAuthenticator(const char* name, const char* pwd);
    void SetURL(const char* p_rtspURL);
    void SetRequireBackChannel(bool requireBackChannel);    //”Ô“Ù∂‘Ω≤Ω”ø⁄
    void SetFrameCallback(funRtspConnectedCallback cbConnected, funRtspFrameCallback cbFrame, funAudioCaptureCallback cbAudioCapture, long user);
    void SetUnsChannelID(int channelID);
private:
    virtual bool BeforeThreadStart();
    virtual bool AfterThreadStop();
    virtual int Thread();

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

    // A function that outputs a string that identifies each stream (for debugging output).  Modify this if you wish:
    // 	static UsageEnvironment& operator<<(UsageEnvironment& env, const RTSPClient& rtspClient)
    // 	{
    // 	    return env << "[URL:\"" << rtspClient.url() << "\"]: ";
    // 	}

    // A function that outputs a string that identifies each subsession (for debugging output).  Modify this if you wish:
    // 	static UsageEnvironment& operator<<(UsageEnvironment& env, const MediaSubsession& subsession)
    // 	{
    // 	    return env << subsession.mediumName() << "/" << subsession.codecName();
    // 	}


private:
    TaskScheduler*              m_scheduler;
    UsageEnvironment*           m_env;
    RTSPClient*                 m_rtspClient;

    bool                        m_bRequireBackChannel;
    funRtspConnectedCallback    m_funRtspConnected;
    funRtspFrameCallback	    m_funCbFrame;
    funAudioCaptureCallback     m_funCbAudioCapture;
    long					    m_rtspUser;

    char                        m_eventLoopWatchVariable;

    Authenticator               m_Authenticator;

    char                        m_rtspUrl[128];

    char                        m_progName[64];

    int                         m_unsChannelID;
};

#endif //_TC_RTSP_SESSION_H_