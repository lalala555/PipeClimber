#include "SrodRtspClient.h"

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

SrodRtspClient* SrodRtspClient::createNew(UsageEnvironment& env, char const* rtspURL,
        int verbosityLevel, char const* applicationName, portNumBits tunnelOverHTTPPortNum)
{
    return new SrodRtspClient(env, rtspURL, verbosityLevel, applicationName, tunnelOverHTTPPortNum);
}

SrodRtspClient::SrodRtspClient(UsageEnvironment& env, char const* rtspURL,
                               int verbosityLevel, char const* applicationName, portNumBits tunnelOverHTTPPortNum)
    : RTSPClient(env, rtspURL, verbosityLevel, applicationName, tunnelOverHTTPPortNum, -1)
    , m_cbConnected(NULL)
    , m_cbFrame(NULL)
    , m_cbAudioCapture(NULL)
    , m_rtspUser(0)
{
}

SrodRtspClient::~SrodRtspClient()
{
}

void SrodRtspClient::setFrameCallback(CallbackConnected p_cbConnected, CallbackFrame p_cbFrame, CallbackDataCapture p_cbAudioCapture, void* p_user)
{
    m_cbConnected = p_cbConnected;
    m_cbFrame = p_cbFrame;
    m_cbAudioCapture = p_cbAudioCapture;
    m_rtspUser = p_user;
}

void SrodRtspClient::setChannelID(int p_channelID)
{
    m_channelID = p_channelID;
}
