#ifndef _TC_UNS_RTSP_SINK_H_
#define _TC_UNS_RTSP_SINK_H_

#include "liveMedia.hh"
#include "BasicUsageEnvironment.hh"
#include "UsrDomain.h"
#include "RTSPClientCommon.h"
#include <stdio.h>

// Define a data sink (a subclass of "MediaSink") to receive the data for each subsession (i.e., each audio or video 'substream').
// In practice, this might be a class (or a chain of classes) that decodes and then renders the incoming audio or video.
// Or it might be a "FileSink", for outputting the received data into a file (as is done by the "openRTSP" application).
// In this example code, however, we define a simple 'dummy' sink that receives incoming data, but does nothing with it.

#define TEST_TcUnsRTSPSink 0

#if TEST_TcUnsRTSPSink
class TestTime
{
public:
    TestTime() : _tF(0), _tS(0)
    {
        memset(_buff, 0, 64);
    }
    char* operator-(TestTime& t)
    {
        sprintf(t._buff, "%7lld %7lld", _tF - t._tF, _tS - t._tS);
        return t._buff;
    }
    TestTime& operator=(const TestTime& t)
    {
        if (this == &t)
            return *this;

        _tF = t._tF;
        _tS = t._tS;
        return *this;
    }

    INT64   _tF;
    INT64   _tS;

    char   _buff[64];
};
#endif

class TcUnsRTSPSink: public MediaSink
{
public:
    static TcUnsRTSPSink* createNew(UsageEnvironment& env,
                                    MediaSubsession& subsession, // identifies the kind of data that's being received
                                    char const* streamId = NULL); // identifies the stream itself (optional)

    void SetFrameCallback(funRtspFrameCallback cb, long user);
    void SetUnsChannelID(int channelID);
private:
    TcUnsRTSPSink(UsageEnvironment& env, MediaSubsession& subsession, char const* streamId);
    // called only by "createNew()"
    virtual ~TcUnsRTSPSink();

    void initFrameHead();

    static void afterGettingFrame(void* clientData, unsigned frameSize,
                                  unsigned numTruncatedBytes,
                                  struct timeval presentationTime,
                                  unsigned durationInMicroseconds);
    void afterGettingFrame(unsigned frameSize, unsigned numTruncatedBytes,
                           struct timeval presentationTime, unsigned durationInMicroseconds);

private:
    bool checkH264Frame(unsigned frameSize, bool mark);
    bool checkH265Frame(unsigned frameSize);

    void consumeFrame(unsigned frameSize);
    void consumeAudioFrame(unsigned frameSize);
    void fillHeader();
    // redefined virtual functions:
    virtual Boolean continuePlaying();

    int CurrentFramerate(INT64 last, INT64 curr, unsigned short framerate);
    int FindFramerate(int diff);

private:
    u_int8_t*			m_szReceiveBuffer;
    unsigned int		m_nFrameLen;
    bool				m_bFirst;
    MediaSubsession&	m_subsession;
    char*				m_szStreamId;

    funRtspFrameCallback	funCb;
    long					m_rtspUser;
    TsMediaFrame			m_mediaFrame;

#if TEST_TcUnsRTSPSink
    TestTime                m_tFrist;
    TestTime                m_tLast30IFrame;
    TestTime                m_tLastIFrame;
    TestTime                m_tLast;
#endif
    short                   m_nTcount;
};

#endif //_TC_UNS_RTSP_SINK_H_