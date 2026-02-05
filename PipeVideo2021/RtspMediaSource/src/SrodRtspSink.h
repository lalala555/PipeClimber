#ifndef _RTSPSINK_H_
#define _RTSPSINK_H_

#include "liveMedia.hh"
#include "BasicUsageEnvironment.hh"
#include <stdio.h>
#include "mediacommon.h"

// Define a data sink (a subclass of "MediaSink") to receive the data for each subsession (i.e., each audio or video 'substream').
// In practice, this might be a class (or a chain of classes) that decodes and then renders the incoming audio or video.
// Or it might be a "FileSink", for outputting the received data into a file (as is done by the "openRTSP" application).
// In this example code, however, we define a simple 'dummy' sink that receives incoming data, but does nothing with it.

class SrodRtspSink: public MediaSink
{
public:
    static SrodRtspSink* createNew(UsageEnvironment& env,
                                   MediaSubsession& subsession, // identifies the kind of data that's being received
                                   char const* streamId = NULL); // identifies the stream itself (optional)

    void setFrameCallback(CallbackFrame p_cbFrame, void* p_user);
    void setChannelID(int p_channelID);
private:
    SrodRtspSink(UsageEnvironment& env, MediaSubsession& subsession, char const* streamId);
    // called only by "createNew()"
    virtual ~SrodRtspSink();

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

    CallbackFrame		m_cbFrame;
    void*			    m_rtspUser;
    SrodFrame			m_mediaFrame;
};

#endif //_RTSPSINK_H_