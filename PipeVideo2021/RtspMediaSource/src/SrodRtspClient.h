#ifndef _SRODRTSPCLIENT_H_
#define _SRODRTSPCLIENT_H_

#include "liveMedia.hh"
#include "UsageEnvironment.hh"
#include "NetAddress.hh"
#include "mediacommon.h"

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

class SrodRtspClient: public RTSPClient
{
public:
    static SrodRtspClient* createNew(UsageEnvironment& env, char const* rtspURL,
                                     int verbosityLevel = 0,
                                     char const* applicationName = NULL,
                                     portNumBits tunnelOverHTTPPortNum = 0);

    void setFrameCallback(CallbackConnected p_cbConnected, CallbackFrame p_cbFrame, CallbackDataCapture p_cbAudioCapture, void* p_user);
    void setChannelID(int p_channelID);
protected:
    SrodRtspClient(UsageEnvironment& env, char const* rtspURL,
                   int verbosityLevel, char const* applicationName, portNumBits tunnelOverHTTPPortNum);
    // called only by createNew();
    virtual ~SrodRtspClient();

public:
    StreamClientState scs;

    CallbackConnected           m_cbConnected;
    CallbackFrame	            m_cbFrame;
    CallbackDataCapture         m_cbAudioCapture;
    void*					    m_rtspUser;
    int                         m_channelID;
};

#endif //_SRODRTSPCLIENT_H_