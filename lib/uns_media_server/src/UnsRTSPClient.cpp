#include "UnsRTSPClient.h"

// Implementation of "StreamClientState":

StreamClientState::StreamClientState()
    : iter(NULL), session(NULL), subsession(NULL), streamTimerTask(NULL), duration(0.0)
{
}

StreamClientState::~StreamClientState()
{
    delete iter;
    if (session != NULL)
    {
        // We also need to delete "session", and unschedule "streamTimerTask" (if set)
        UsageEnvironment& env = session->envir(); // alias

        env.taskScheduler().unscheduleDelayedTask(streamTimerTask);
        Medium::close(session);
    }
}



// Implementation of "ourRTSPClient":

UnsRTSPClient* UnsRTSPClient::createNew(UsageEnvironment& env, char const* rtspURL,
                                        int verbosityLevel, char const* applicationName, portNumBits tunnelOverHTTPPortNum)
{
    return new UnsRTSPClient(env, rtspURL, verbosityLevel, applicationName, tunnelOverHTTPPortNum);
}

UnsRTSPClient::UnsRTSPClient(UsageEnvironment& env, char const* rtspURL,
                             int verbosityLevel, char const* applicationName, portNumBits tunnelOverHTTPPortNum)
    : RTSPClient(env, rtspURL, verbosityLevel, applicationName, tunnelOverHTTPPortNum, -1)
    , m_funRtspConnected(NULL)
    , funCb(NULL)
    , m_funcAudioCapture(NULL)
    , rtspUser(0)
{
}

UnsRTSPClient::~UnsRTSPClient()
{
}

void UnsRTSPClient::SetFrameCallback(funRtspConnectedCallback cbConnected, funRtspFrameCallback cb, funAudioCaptureCallback cbAudioCapture, long user)
{
    m_funRtspConnected = cbConnected;
    funCb = cb;
    m_funcAudioCapture = cbAudioCapture;
    rtspUser = user;
}

void UnsRTSPClient::SetUnsChannelID(int channelID)
{
    m_unsChannelID = channelID;
}
