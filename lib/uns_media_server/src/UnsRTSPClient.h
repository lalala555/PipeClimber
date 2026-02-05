#ifndef _TC_UNS_RTSP_CLIENT_H_
#define _TC_UNS_RTSP_CLIENT_H_


#include "liveMedia.hh"
#include "RTSPClientCommon.h"

// Define a class to hold per-stream state that we maintain throughout each stream's lifetime:

class StreamClientState
{
public:
    StreamClientState();
    virtual ~StreamClientState();

public:
    MediaSubsessionIterator* iter;
    MediaSession* session;
    MediaSubsession* subsession;
    TaskToken streamTimerTask;
    double duration;
};

// If you're streaming just a single stream (i.e., just from a single URL, once), then you can define and use just a single
// "StreamClientState" structure, as a global variable in your application.  However, because - in this demo application - we're
// showing how to play multiple streams, concurrently, we can't do that.  Instead, we have to have a separate "StreamClientState"
// structure for each "RTSPClient".  To do this, we subclass "RTSPClient", and add a "StreamClientState" field to the subclass:

class UnsRTSPClient: public RTSPClient
{
public:
    static UnsRTSPClient* createNew(UsageEnvironment& env, char const* rtspURL,
                                    int verbosityLevel = 0,
                                    char const* applicationName = NULL,
                                    portNumBits tunnelOverHTTPPortNum = 0);

    void SetFrameCallback(funRtspConnectedCallback cbConnected, funRtspFrameCallback cb, funAudioCaptureCallback cbAudioCapture, long user);
    void SetUnsChannelID(int channelID);
protected:
    UnsRTSPClient(UsageEnvironment& env, char const* rtspURL,
                  int verbosityLevel, char const* applicationName, portNumBits tunnelOverHTTPPortNum);
    // called only by createNew();
    virtual ~UnsRTSPClient();

public:
    StreamClientState scs;

    funRtspConnectedCallback    m_funRtspConnected;
    funRtspFrameCallback	    funCb;
    funAudioCaptureCallback     m_funcAudioCapture;
    long					    rtspUser;
    int                         m_unsChannelID;
};

#endif //_TC_UNS_RTSP_CLIENT_H_