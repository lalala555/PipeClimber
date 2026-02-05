#include "RTSPSession.h"
#include "USRError.h"
#include <memory.h>
#include <string.h>
#include "BasicUsageEnvironment.hh"
#include "UnsRTSPClient.h"
#include "UnsRTSPSink.h"
#include "TcUnsTime.h"
#include <Base64.hh>
#include "H264Helper.h"
#include "UnsOutputDebug.h"
#include "UnsPCMAudioSource.h"


RTSPSession::RTSPSession()
    : TcUnsThread("CRTSPSession")
    , m_scheduler(NULL)
    , m_env(NULL)
    , m_rtspClient(NULL)
    , m_funRtspConnected(NULL)
    , m_funCbFrame(NULL)
    , m_funCbAudioCapture(NULL)
    , m_rtspUser(0)
    , m_eventLoopWatchVariable(0)
    , m_bRequireBackChannel(false)
{
    memset(m_rtspUrl, 0, 128);
    strcpy(m_progName, "uns");
}
RTSPSession::~RTSPSession()
{
}

void RTSPSession::SetAuthenticator(const char* name, const char* pwd)
{
    m_Authenticator.setUsernameAndPassword(name, pwd);
}

void RTSPSession::SetURL(const char* p_rtspURL)
{
    strcpy(m_rtspUrl, p_rtspURL);
    TcUnsThread::SetThreadName(p_rtspURL);
}

void RTSPSession::SetRequireBackChannel(bool requireBackChannel)
{
    m_bRequireBackChannel = requireBackChannel;
}

void RTSPSession::SetFrameCallback(funRtspConnectedCallback cbConnected, funRtspFrameCallback cbFrame, funAudioCaptureCallback cbAudioCapture, long user)
{
    m_funRtspConnected  = cbConnected;
    m_funCbFrame        = cbFrame;
    m_funCbAudioCapture = cbAudioCapture;
    m_rtspUser          = user;
}

void RTSPSession::SetUnsChannelID(int channelID)
{
    m_unsChannelID = channelID;
}

bool RTSPSession::BeforeThreadStart()
{
    m_eventLoopWatchVariable = 0;
    m_scheduler = BasicTaskScheduler::createNew();
    m_env = BasicUsageEnvironment::createNew(*m_scheduler);
    if (USR_SUCCESS != openURL(*m_env, m_progName, m_rtspUrl, 0))
        return false;

    return true;
}
bool RTSPSession::AfterThreadStop()
{
    if (m_rtspClient)
        shutdownStream(m_rtspClient, 0);
    m_rtspClient = NULL;

    m_env->reclaim();
    m_env = NULL;
    delete m_scheduler;
    m_scheduler = NULL;
    return true;
}

int RTSPSession::Thread()
{
    m_env->taskScheduler().doEventLoop(&m_eventLoopWatchVariable);
    //printf("%s line %d, %p **** nCount = %d *****\n", __FUNCTION__, __LINE__, this, nCount++);
    /************************************************************************
    实测发现，这里等待10毫秒，该线程的cpu占用并未明显减少，但是导致
    ************************************************************************/
    //TcUnsTime::Wait(10);
    return USR_SUCCESS;
}

int RTSPSession::openURL(UsageEnvironment& env, char const* progName, char const* rtspURL, int debugLevel)
{
    UnsRTSPClient* unsRtspClient = UnsRTSPClient::createNew(env, rtspURL, debugLevel, progName);
    if (unsRtspClient == NULL)
    {
        env << "Failed to create a RTSP client for URL \"" << rtspURL << "\": " << env.getResultMsg() << "\n";
        return -1;
    }
    unsRtspClient->setRequireBackChannel(m_bRequireBackChannel);
    unsRtspClient->SetFrameCallback(m_funRtspConnected, m_funCbFrame, m_funCbAudioCapture, m_rtspUser);
    unsRtspClient->SetUnsChannelID(m_unsChannelID);
    m_rtspClient = unsRtspClient;

    //++rtspClientCount;
    //Options请求会导致一些IPC断流
    //m_rtspClient->sendOptionsCommand(continueAfterOptions, &m_Authenticator);
    m_rtspClient->sendDescribeCommand(continueAfterDESCRIBE, &m_Authenticator);
    return USR_SUCCESS;
}

void RTSPSession::continueAfterOptions(RTSPClient* rtspClient, int resultCode, char* resultString)
{
    UsageEnvironment& env = rtspClient->envir(); // alias
    StreamClientState& scs = ((UnsRTSPClient*)rtspClient)->scs; // alias
    rtspClient->sendDescribeCommand(continueAfterDESCRIBE);
}

void RTSPSession::continueAfterDESCRIBE(RTSPClient* rtspClient, int resultCode, char* resultString)
{
    do
    {
        UsageEnvironment& env = rtspClient->envir(); // alias
        StreamClientState& scs = ((UnsRTSPClient*)rtspClient)->scs; // alias

        if (resultCode != 0)
        {
            unsOutputDebug("[URL:\"%s\"] Failed to get a SDP description: %s\n", rtspClient->url(), resultString);
            delete[] resultString;
            break;
        }

        char* const sdpDescription = resultString;
        //printf("[URL:\"%s\"] Got a SDP description:\n %s\n", rtspClient->url(), sdpDescription);

        // Create a media session object from this SDP description:
        scs.session = MediaSession::createNew(env, sdpDescription);
        delete[] sdpDescription; // because we don't need it anymore
        if (scs.session == NULL)
        {
            unsOutputDebug("[URL:\"%s\"] Failed to create a MediaSession object from the SDP description: %s\n", rtspClient->url(), env.getResultMsg());
            break;
        }
        else if (!scs.session->hasSubsessions())
        {
            unsOutputDebug("[URL:\"%s\"] This session has no media subsessions (i.e., no \"m=\" lines)\n", rtspClient->url());
            break;
        }

        // Then, create and set up our data source objects for the session.  We do this by iterating over the session's 'subsessions',
        // calling "MediaSubsession::initiate()", and then sending a RTSP "SETUP" command, on each one.
        // (Each 'subsession' will have its own data source.)
        scs.iter = new MediaSubsessionIterator(*scs.session);
        setupNextSubsession(rtspClient);
        return;
    }
    while (0);

    // An unrecoverable error occurred with this stream.
    shutdownStream(rtspClient);
}



// By default, we request that the server stream its data using RTP/UDP.
// If, instead, you want to request that the server stream via RTP-over-TCP, change the following to True:
#define REQUEST_STREAMING_OVER_TCP True

void RTSPSession::setupNextSubsession(RTSPClient* rtspClient)
{
    UsageEnvironment& env = rtspClient->envir(); // alias
    StreamClientState& scs = ((UnsRTSPClient*)rtspClient)->scs; // alias

    scs.subsession = scs.iter->next();
    if (scs.subsession != NULL)
    {
        if ( 0 == strcmp("video", scs.subsession->mediumName()) )
        {
            if (0 == scs.subsession->videoWidth() || 0 == scs.subsession->videoHeight() || 0 == scs.subsession->videoFPS())
            {
                char szSpsBase64[256] = {0};
                const char* sps = NULL;
                do
                {
                    sps = scs.subsession->fmtp_spropsps();
                    if (NULL == sps || 0 == strlen(sps))
                    {
                        sps = scs.subsession->fmtp_spropparametersets();
                        if (NULL == sps || 0 == strlen(sps))
                            break;

                        const char* pos = strchr(sps, ',');
                        if (NULL == pos)
                            break;

                        sps = strncpy(szSpsBase64, sps, pos - sps);
                    }
                }
                while (0);

                if (NULL != sps && 0 < strlen(sps))
                {
                    uint outLen = 0;
                    uchar* spsData = base64Decode(sps, outLen);

                    uint width = 0, height = 0, fps = 0;
                    bool bRet = h264_decode_sps(spsData, outLen, width, height, fps);

                    delete[] spsData;

                    if (0 == scs.subsession->videoWidth() && 0 == scs.subsession->videoHeight())
                    {
                        if (0 == width || 0 == height)
                        {
                            width = 1920;
                            height = 1080;
                        }
                        scs.subsession->setVideoWidth(width);
                        scs.subsession->setVideoHeight(height);
                    }
                    if (0 == scs.subsession->videoFPS())
                    {
                        if (0 == fps)
                            fps = 25;
                        scs.subsession->setVideoFPS(fps);
                    }
                }
            }
        }

        if (!scs.subsession->initiate())
        {
            unsOutputDebug("[URL:\"%s\"] Failed to initiate the \"%s\" subsession: %s\n", rtspClient->url(), scs.subsession->mediumName(), env.getResultMsg());
            setupNextSubsession(rtspClient); // give up on this subsession; go to the next one
        }
        else
        {
            char szInfo[1024] = {0};
            sprintf(szInfo, "[URL:\"%s\"] Initiated the \"%s\" subsession (", rtspClient->url(), scs.subsession->mediumName());
            if (scs.subsession->rtcpIsMuxed())
                unsOutputDebug("%s client port %d)\n%s", szInfo, scs.subsession->clientPortNum(), scs.subsession->savedSDPLines());
            else
                unsOutputDebug("%s client ports %d-%d)\n%s", szInfo, scs.subsession->clientPortNum(), scs.subsession->clientPortNum() + 1, scs.subsession->savedSDPLines());

            // Continue setting up this subsession, by sending a RTSP "SETUP" command:
            rtspClient->sendSetupCommand(*scs.subsession, continueAfterSETUP, False, REQUEST_STREAMING_OVER_TCP);
        }
        return;
    }

    // We've finished setting up all of the subsessions.  Now, send a RTSP "PLAY" command to start the streaming:
    if (scs.session->absStartTime() != NULL)
    {
        // Special case: The stream is indexed by 'absolute' time, so send an appropriate "PLAY" command:
        rtspClient->sendPlayCommand(*scs.session, continueAfterPLAY, scs.session->absStartTime(), scs.session->absEndTime());
    }
    else
    {
        scs.duration = scs.session->playEndTime() - scs.session->playStartTime();
        rtspClient->sendPlayCommand(*scs.session, continueAfterPLAY);
    }
}

void RTSPSession::continueAfterSETUP(RTSPClient* rtspClient, int resultCode, char* resultString)
{
    do
    {
        UsageEnvironment& env = rtspClient->envir(); // alias
        StreamClientState& scs = ((UnsRTSPClient*)rtspClient)->scs; // alias

        if (resultCode != 0)
        {
            unsOutputDebug("[URL:\"%s\"] Failed to set up the \"%s\" subsession: %s\n", rtspClient->url(), scs.subsession->mediumName(), resultString);
            break;
        }

        char szInfo[1024] = {0};
        sprintf(szInfo, "[URL:\"%s\"] Set up the  \"%s\" subsession: (", rtspClient->url(), scs.subsession->mediumName());
        if (scs.subsession->rtcpIsMuxed())
            unsOutputDebug("%s client port %d)\n", szInfo, scs.subsession->clientPortNum());
        else
            unsOutputDebug("%s client ports %d-%d)\n", szInfo, scs.subsession->clientPortNum(), scs.subsession->clientPortNum() + 1);
        //{{ hl 2019/11/19
        if (!scs.subsession->isBackChannel())
        {
            // Having successfully setup the subsession, create a data sink for it, and call "startPlaying()" on it.
            // (This will prepare the data sink to receive data; the actual flow of data from the client won't start happening until later,
            // after we've sent a RTSP "PLAY" command.)
            TcUnsRTSPSink* unsRTSPSink = TcUnsRTSPSink::createNew(env, *scs.subsession, rtspClient->url());
            // perhaps use your own custom "MediaSink" subclass instead
            if (unsRTSPSink == NULL)
            {
                unsOutputDebug("[URL:\"%s\"] Failed to create a data sink for the \"%s\" subsession: %s\n", rtspClient->url(), scs.subsession->mediumName(), env.getResultMsg());
                break;
            }
            UnsRTSPClient* unsRTSPClient = (UnsRTSPClient*)rtspClient;
            unsRTSPSink->SetFrameCallback(unsRTSPClient->funCb, unsRTSPClient->rtspUser);
            unsRTSPSink->SetUnsChannelID(unsRTSPClient->m_unsChannelID);
            scs.subsession->sink = unsRTSPSink;

            unsOutputDebug("[URL:\"%s\"] Created a data sink for the \"%s\" subsession\n", rtspClient->url(), scs.subsession->mediumName());
            scs.subsession->miscPtr = rtspClient; // a hack to let subsession handler functions get the "RTSPClient" from the subsession
            scs.subsession->sink->startPlaying(*(scs.subsession->readSource()),
                                               subsessionAfterPlaying, scs.subsession);
        }
        else
        {
#if 0
            //char* pszAudioFile = "E:\\share\\tmp\\Debug\\cupture_Nov_20_2019_19_31_19.wav";
            char* pszAudioFile = "cupture_pcm.wav";
            //pszAudioFile = "E:\\share\\tmp\\Debug\\cupture_Nov_20_2019_19_31_19_g711a.wav";
            //pszAudioFile = "E:\\share\\tmp\\Debug\\cupture_Nov_20_2019_19_31_19_g711u.wav";

            WAVAudioFileSource* waveSource = WAVAudioFileSource::createNew(scs.subsession->parentSession().envir(), pszAudioFile);
            //waveSource->setScaleFactor(1);
            UnsRTSPClient* unsRTSPClient = (UnsRTSPClient*)rtspClient;
            //waveSource->SetAudioCapture(unsRTSPClient->m_funcAudioCapture, unsRTSPClient->rtspUser);
#else
            UnsRTSPClient* unsRTSPClient = (UnsRTSPClient*)rtspClient;
            UnsPCMAudioSource* waveSource = UnsPCMAudioSource::createNew(scs.subsession->parentSession().envir(), unsRTSPClient->m_funcAudioCapture, unsRTSPClient->rtspUser);
#endif
            FramedSource* readSource = uLawFromPCMAudioSource::createNew(scs.subsession->parentSession().envir(), waveSource, 1);
            if (!readSource)
            {
                unsOutputDebug("[URL:\"%s\"] Failed to create a data backChannel source for the \"%s\" subsession: %s\n", rtspClient->url(), scs.subsession->mediumName(), env.getResultMsg());
                break;
            }
            scs.subsession->setBackChannelFramedSource(readSource);

            //m_RTPSink = SimpleRTPSink::createNew(fParent.envir(), fRTPSocket, fRTPPayloadFormat, 8000, "audio", "PCMU", 1, false);
            //if (!m_RTPSink)
            //{
            //    fprintf(stderr, "MediaSubsession::createSinkObjects()  fRTPSink==NULL\n");
            //    break;
            //}

            //env << *rtspClient << "Created a data sink for the \"" << *scs.subsession << "\" subsession\n";
            scs.subsession->miscPtr = rtspClient; // a hack to let subsession handle functions get the "RTSPClient" from the subsession

            // This sink is created by function MediaSubsession::createSinkObjects
            scs.subsession->sink->startPlaying(*(scs.subsession->readSource()),
                                               subsessionAfterPlaying, scs.subsession);
        }
        //}} hl 2019/11/19

        // Also set a handler to be called if a RTCP "BYE" arrives for this subsession:
        if (scs.subsession->rtcpInstance() != NULL)
            scs.subsession->rtcpInstance()->setByeHandler(subsessionByeHandler, scs.subsession);
    }
    while (0);
    delete[] resultString;

    // Set up the next subsession, if any:
    setupNextSubsession(rtspClient);
}

void RTSPSession::continueAfterPLAY(RTSPClient* rtspClient, int resultCode, char* resultString)
{
    Boolean success = False;

    do
    {
        UsageEnvironment& env = rtspClient->envir(); // alias
        StreamClientState& scs = ((UnsRTSPClient*)rtspClient)->scs; // alias

        if (resultCode != 0)
        {
            unsOutputDebug("[URL:\"%s\"] Failed to start playing session: %s\n", rtspClient->url(), resultString);
            break;
        }

        // Set a timer to be handled at the end of the stream's expected duration (if the stream does not already signal its end
        // using a RTCP "BYE").  This is optional.  If, instead, you want to keep the stream active - e.g., so you can later
        // 'seek' back within it and do another RTSP "PLAY" - then you can omit this code.
        // (Alternatively, if you don't want to receive the entire stream, you could set this timer for some shorter value.)
        if (scs.duration > 0)
        {
            unsigned const delaySlop = 2; // number of seconds extra to delay, after the stream's expected duration.  (This is optional.)
            scs.duration += delaySlop;
            unsigned uSecsToDelay = (unsigned)(scs.duration * 1000000);
            scs.streamTimerTask = env.taskScheduler().scheduleDelayedTask(uSecsToDelay, (TaskFunc*)streamTimerHandler, rtspClient);
        }

        char szInfo[1024] = {0};
        int nPos = sprintf(szInfo, "[URL:\"%s\"] Started playing session", rtspClient->url());
        if (scs.duration > 0)
            nPos += sprintf(szInfo + nPos, " (for up to %f seconds)", scs.duration);
        unsOutputDebug("%s\n", szInfo);

        success = True;
        funRtspConnectedCallback cbRtspConnected = ((UnsRTSPClient*)rtspClient)->m_funRtspConnected;
        if (NULL != cbRtspConnected)
            cbRtspConnected(((UnsRTSPClient*)rtspClient)->rtspUser);
    }
    while (0);
    delete[] resultString;

    if (!success)
    {
        // An unrecoverable error occurred with this stream.
        shutdownStream(rtspClient);
    }
}


// Implementation of the other event handlers:

void RTSPSession::subsessionAfterPlaying(void* clientData)
{
    MediaSubsession* subsession = (MediaSubsession*)clientData;
    RTSPClient* rtspClient = (RTSPClient*)(subsession->miscPtr);

    // Begin by closing this subsession's stream:
    Medium::close(subsession->sink);
    subsession->sink = NULL;

    // Next, check whether *all* subsessions' streams have now been closed:
    MediaSession& session = subsession->parentSession();
    MediaSubsessionIterator iter(session);
    while ((subsession = iter.next()) != NULL)
    {
        if (subsession->sink != NULL)
        {
            return;    // this subsession is still active
        }
    }

    // All subsessions' streams have now been closed, so shutdown the client:
    shutdownStream(rtspClient);
}

void RTSPSession::subsessionByeHandler(void* clientData)
{
    MediaSubsession* subsession = (MediaSubsession*)clientData;
    RTSPClient* rtspClient = (RTSPClient*)subsession->miscPtr;
    UsageEnvironment& env = rtspClient->envir(); // alias

    unsOutputDebug("[URL:\"%s\"] Received RTCP \"BYE\" on \"%s\" subsession\n", rtspClient->url(), subsession->mediumName());

    // Now act as if the subsession had closed:
    subsessionAfterPlaying(subsession);
}

void RTSPSession::streamTimerHandler(void* clientData)
{
    UnsRTSPClient* rtspClient = (UnsRTSPClient*)clientData;
    StreamClientState& scs = rtspClient->scs; // alias

    scs.streamTimerTask = NULL;

    // Shut down the stream:
    shutdownStream(rtspClient);
}

void RTSPSession::shutdownStream(RTSPClient* rtspClient, int exitCode)
{
    UsageEnvironment& env = rtspClient->envir(); // alias
    StreamClientState& scs = ((UnsRTSPClient*)rtspClient)->scs; // alias

    // First, check whether any subsessions have still to be closed:
    if (scs.session != NULL)
    {
        Boolean someSubsessionsWereActive = False;
        MediaSubsessionIterator iter(*scs.session);
        MediaSubsession* subsession;

        while ((subsession = iter.next()) != NULL)
        {
            if (subsession->sink != NULL)
            {
                unsOutputDebug("%s %d %s\n", __FUNCTION__, __LINE__, subsession->mediumName());
                //if (subsession->isBackChannel())
                //{
                //    Medium::close(subsession->readSource());
                //}
                //else
                {
                    Medium::close(subsession->sink);
                    subsession->sink = NULL;
                }
                unsOutputDebug("%s %d %s\n", __FUNCTION__, __LINE__, subsession->mediumName());

                if (subsession->rtcpInstance() != NULL)
                {
                    subsession->rtcpInstance()->setByeHandler(NULL, NULL); // in case the server sends a RTCP "BYE" while handling "TEARDOWN"
                }

                someSubsessionsWereActive = True;
            }
        }

        if (someSubsessionsWereActive)
        {
            // Send a RTSP "TEARDOWN" command, to tell the server to shutdown the stream.
            // Don't bother handling the response to the "TEARDOWN".
            rtspClient->sendTeardownCommand(*scs.session, NULL);
        }
    }

    unsOutputDebug("[URL:\"%s\"] Closing the stream.\n", rtspClient->url());
    Medium::close(rtspClient);
    //unsOutputDebug("[URL:\"%s\"] Closing the stream. end\n", rtspClient->url());
    // Note that this will also cause this stream's "StreamClientState" structure to get reclaimed.

    // if (--rtspClientCount == 0)
    // {
    // The final stream has ended, so exit the application now.
    // (Of course, if you're embedding this code into your own application, you might want to comment this out,
    // and replace it with "eventLoopWatchVariable = 1;", so that we leave the LIVE555 event loop, and continue running "main()".)
    //exit(exitCode);
    //}
}
