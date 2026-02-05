#include "SrodRtspSink.h"

// Implementation of "DummySink":

// Even though we're not going to be doing anything with the incoming data, we still need to receive it.
// Define the size of the buffer that we'll use:
#define DUMMY_SINK_RECEIVE_BUFFER_SIZE 1000000
#define strcasecmp _stricmp

SrodRtspSink* SrodRtspSink::createNew(UsageEnvironment& env, MediaSubsession& subsession, char const* streamId)
{
    return new SrodRtspSink(env, subsession, streamId);
}

SrodRtspSink::SrodRtspSink(UsageEnvironment& env, MediaSubsession& subsession, char const* streamId)
    : MediaSink(env),
      m_subsession(subsession)
    , m_bFirst(true)
    , m_nFrameLen(0)
    , m_cbFrame(NULL)
    , m_rtspUser(0)
{
    m_szStreamId = strDup(streamId);
    m_szReceiveBuffer = new u_int8_t[DUMMY_SINK_RECEIVE_BUFFER_SIZE];
    initFrameHead();
}

SrodRtspSink::~SrodRtspSink()
{
    delete[] m_szReceiveBuffer;
    delete[] m_szStreamId;
}

void SrodRtspSink::initFrameHead()
{
    memset(&m_mediaFrame, 0, sizeof(m_mediaFrame));
    printf("%s %p %s\n", __FUNCTION__, this, m_subsession.mediumName());

    //以下三个字段在RTSPMediaSource中填充
    //m_mediaFrame._head.sDeviceID[ROBOT_ID_LEN];	//设备ID
    //m_mediaFrame._head.nChannelID;					//视频通道号
    //m_mediaFrame._head.nStreamID;					//流编号

    if (0 == strcasecmp(m_subsession.mediumName(), "audio"))
        m_mediaFrame._head._streamType = STREAM_AUDIO;
    else
    {
        fillHeader();
        m_mediaFrame._head._streamType = STREAM_VIDEO;
    }

    if (0 == strcasecmp(m_subsession.codecName(), "H265"))
        m_mediaFrame._head._encodingType = ENCODING_H265;
    else if (0 == strcasecmp(m_subsession.codecName(), "H264"))
        m_mediaFrame._head._encodingType = ENCODING_H264;
    else if (0 == strcasecmp(m_subsession.codecName(), "PCMA"))
        m_mediaFrame._head._encodingType = ENCODING_G711;				//编码格式,TeEncoderType

    //m_mediaFrame._head._sequenceId++;				//数据帧序号
    m_mediaFrame._head._frameType = FRAME_UNKNOWN;					//数据帧类型,TeFrameType
    m_mediaFrame._head._frameRate = m_subsession.videoFPS();					//帧率
    m_mediaFrame._head._imageWidth = m_subsession.videoWidth();				//视频宽度
    m_mediaFrame._head._imageHeight = m_subsession.videoHeight();				//视频高度
    //m_mediaFrame._head._timestamp = (INT64)rtpTimestamp * 1000 / rtpTimestampFrequency;					//数据采集时间戳，单位为毫秒
    //m_mediaFrame._head._frameLen = frameSize;				//数据有效长度
    //m_mediaFrame._frame = (char*)m_szReceiveBuffer;
}

void SrodRtspSink::setFrameCallback(CallbackFrame p_cbFrame, void* p_user)
{
    m_cbFrame = p_cbFrame;
    m_rtspUser = p_user;
}

void SrodRtspSink::setChannelID(int p_channelID)
{
    m_mediaFrame._head._channelID = p_channelID;
}

void SrodRtspSink::afterGettingFrame(void* clientData, unsigned frameSize, unsigned numTruncatedBytes,
                                     struct timeval presentationTime, unsigned durationInMicroseconds)
{
    SrodRtspSink* sink = (SrodRtspSink*)clientData;
    sink->afterGettingFrame(frameSize, numTruncatedBytes, presentationTime, durationInMicroseconds);
}

// If you don't want to see debugging output for each received frame, then comment out the following line:
//#define DEBUG_PRINT_EACH_RECEIVED_FRAME 1

void SrodRtspSink::afterGettingFrame(unsigned frameSize, unsigned numTruncatedBytes,
                                     struct timeval presentationTime, unsigned /*durationInMicroseconds*/)
{
    // We've just received a frame of data.  (Optionally) print out information about it:
    if (STREAM_AUDIO == m_mediaFrame._head._streamType)
    {
        //printfMsec("%s %s %u %s %u\n", __FUNCTION__, m_subsession.mediumName(), frameSize, m_subsession.codecName(), m_subsession.rtpTimestampFrequency());
        consumeAudioFrame(frameSize);
    }
    else
        consumeFrame(frameSize);

    // Then continue, to request the next frame of data:
    continuePlaying();
}

void SrodRtspSink::consumeFrame(unsigned frameSize)
{
    if (frameSize <= 0)
        return;

    /*if (!m_TrueFrame)
    {
        m_nLastTimestamp = m_nCurrTimestamp;
        m_nCurrTimestamp = m_subsession.rtpSource()->curPacketRTPTimestamp() / 90;
        if (m_nLastTimestamp > 0 && m_nCurrTimestamp > 0 && m_nLastTimestamp != m_nCurrTimestamp)
        {
            if (0 == CurrentFramerate(m_nLastTimestamp, m_nCurrTimestamp, m_mediaFrame._head._frameRate))
                return;
            m_TrueFrame = true;
        }
        else
            return;
    }*/

    bool bMark = m_subsession.rtpSource()->curPacketMarkerBit();
    bool bCompleteFrame = false;
    if (m_mediaFrame._head._encodingType == ENCODING_H264)
        bCompleteFrame = checkH264Frame(frameSize, bMark);
    else if (m_mediaFrame._head._encodingType == ENCODING_H265)
        bCompleteFrame = checkH265Frame(frameSize);

    if (!bCompleteFrame)
        return ;

    if (NULL != m_cbFrame)
    {
        u_int32_t rtpTimestamp = m_subsession.rtpSource()->curPacketRTPTimestamp();
        unsigned int rtpTimestampFrequency = m_subsession.rtpTimestampFrequency();
        if (0 == rtpTimestampFrequency)
            rtpTimestampFrequency = 90000;

        //         unsigned short nEncodeType = ENCODING_H265;
        //         if (0 == strcasecmp(m_subsession.codecName(), "H264"))
        //             nEncodeType = ENCODING_H264;

        //m_mediaFrame._head._streamType = STREAM_VIDEO;

        m_mediaFrame._head._timestamp = (INT64) rtpTimestamp * 1000 / rtpTimestampFrequency;
        /*if (m_mediaFrame._head.nChannelID == 1 && m_nLastTimestamp != 0)
        {
            m_nCurrTimestamp = m_mediaFrame._head._timestamp;
            int diff = m_nCurrTimestamp - m_nLastTimestamp;
            if (diff == 40 || diff == 83 || diff == 84)
                printf("abm ----------- 192.168.1.61 diff: %d \n", diff);
            else
                printf("abm -----------diffrent  192.168.1.61 diff: %d \n", diff);
            m_nLastTimestamp = m_nCurrTimestamp;
        }

        if (m_mediaFrame._head.nChannelID == 1 && m_nLastTimestamp == 0)
            m_nLastTimestamp = m_mediaFrame._head._timestamp;*/

        //m_mediaFrame._head._encodingType = nEncodeType;
        m_mediaFrame._head._sequenceId++;
        //m_mediaFrame._head.nBitRate = 0;
        //m_mediaFrame._head._imageWidth = m_subsession.videoWidth();
        //m_mediaFrame._head._imageHeight = m_subsession.videoHeight();
        //m_mediaFrame._head._frameRate = m_subsession.videoFPS();

        /*if (0 != m_nFrameRate)
            m_mediaFrame._head._frameRate = m_nFrameRate;*/

        m_mediaFrame._frame = (char*)m_szReceiveBuffer;
        m_mediaFrame._head._frameLen = m_nFrameLen;
        (*m_cbFrame)(&m_mediaFrame, m_rtspUser);

        //printf("**** consume rtp:%u double:%f  frame:%lld test:%lld end *****\n", rtpTimestamp, dTimestamp, mediaFrame._head._timestamp, nTimestamp);
    }

    m_nFrameLen = 4;
}

void SrodRtspSink::consumeAudioFrame(unsigned frameSize)
{
    if (frameSize <= 0)
        return;

    if (NULL == m_cbFrame)
        return;

    //以下三个字段在RTSPMediaSource中填充
    //m_mediaFrame._head.sDeviceID[ROBOT_ID_LEN];	//设备ID
    //m_mediaFrame._head.nChannelID;					//视频通道号
    //m_mediaFrame._head.nStreamID;					//流编号

    u_int32_t rtpTimestamp = m_subsession.rtpSource()->curPacketRTPTimestamp();
    unsigned int rtpTimestampFrequency = m_subsession.rtpTimestampFrequency();
    if (0 == rtpTimestampFrequency)
        rtpTimestampFrequency = 8000;

    //m_mediaFrame._head._streamType = STREAM_AUDIO;				//流类型，TeStreamType
    //if (0 == strcasecmp(m_subsession.codecName(), "PCMA"))
    //    m_mediaFrame._head._encodingType = ENCODING_G711;				//编码格式,TeEncoderType
    m_mediaFrame._head._sequenceId++;				//数据帧序号
    //m_mediaFrame._head._frameType = FRAME_UNKNOWN;					//数据帧类型,TeFrameType
    //m_mediaFrame._head._frameRate = m_subsession.videoFPS();					//帧率
    //m_mediaFrame._head.nBitRate = 0;					//当前码率　
    //m_mediaFrame._head._imageWidth = 0;				//视频宽度
    //m_mediaFrame._head._imageHeight = 0;				//视频高度
    //m_mediaFrame._head.nVideoFormat = 0;				//当前视频制式,TeVideoFormat
    m_mediaFrame._head._timestamp = (INT64)rtpTimestamp * 1000 / rtpTimestampFrequency;					//数据采集时间戳，单位为毫秒
    m_mediaFrame._head._frameLen = frameSize;				//数据有效长度
    m_mediaFrame._frame = (char*)m_szReceiveBuffer;

    (*m_cbFrame)(&m_mediaFrame, m_rtspUser);
}

void SrodRtspSink::fillHeader()
{
    char head[4] = {0x00, 0x00, 0x00, 0x01};
    memcpy(m_szReceiveBuffer + m_nFrameLen, head, 4);
    m_nFrameLen += 4;
}

bool SrodRtspSink::checkH264Frame(unsigned frameSize, bool mark)
{
    unsigned char nal_unit_type = m_szReceiveBuffer[m_nFrameLen] & 0x1F;
    if (9 == nal_unit_type)
        return false;

    if (m_bFirst && 7 != nal_unit_type)
        return false;

    if (7 == nal_unit_type || 8 == nal_unit_type || 6 == nal_unit_type || 5 == nal_unit_type)
    {
        m_nFrameLen += frameSize;
        m_bFirst = false;
        if (5 != nal_unit_type)
        {
            fillHeader();
            return false;
        }
        m_mediaFrame._head._frameType = FRAME_I;
    }
    else
    {
        m_nFrameLen += frameSize;
        m_mediaFrame._head._frameType = FRAME_P;
    }

    if (0 == mark)
    {
        fillHeader();
        return false;
    }

    return true;
}

bool SrodRtspSink::checkH265Frame(unsigned frameSize)
{
    char ch = m_szReceiveBuffer[m_nFrameLen];
    if (m_bFirst && 0x40 != ch)
        return false;

    if (0x40 == ch || 0x42 == ch || 0x44 == ch || 0x4e == ch || 0x26 == ch)
    {
        m_nFrameLen += frameSize;

        m_bFirst = false;
        if (0x26 != ch)
        {
            fillHeader();
            return false;
        }
        m_mediaFrame._head._frameType = FRAME_I;
    }
    else
    {
        m_nFrameLen += frameSize;
        m_mediaFrame._head._frameType = FRAME_P;
    }
    return true;
}

Boolean SrodRtspSink::continuePlaying()
{
    if (fSource == NULL)
    {
        return False;    // sanity check (should not happen)
    }

    // Request the next frame of data from our input source.  "afterGettingFrame()" will get called later, when it arrives:
    fSource->getNextFrame(m_szReceiveBuffer + m_nFrameLen, DUMMY_SINK_RECEIVE_BUFFER_SIZE - m_nFrameLen,
                          afterGettingFrame, this,
                          onSourceClosure, this);
    return True;
}

int SrodRtspSink::CurrentFramerate(INT64 last, INT64 curr, unsigned short framerate)
{
    //     int regualstamp = 1000 / framerate;
    //     int timediff = abs(curr - last);
    //     if (abs(timediff - regualstamp) > 2)
    //     {
    //         m_totaltimediff += timediff;
    //         m_nTcount++;
    //     }
    //     else
    //     {
    //         m_totaltimediff = 0;
    //         m_nTcount = 0;
    //         return 1;
    //     }
    //     if (m_nTcount >= 5)
    //     {
    //         int averagediff = m_totaltimediff / 5;
    //         FindFramerate(averagediff);
    //         m_nTcount = 0;
    //         return 1;
    //     }
    return 0;
}

int SrodRtspSink::FindFramerate(int diff)
{
    int DefFrameRate = 25;
    if (diff >= 98 && diff <= 102)
        DefFrameRate = 10;
    else if (diff >= 89 && diff <= 92)
        DefFrameRate = 11;
    else if (diff >= 82 && diff <= 84)
        DefFrameRate = 12;
    else if (diff >= 75 && diff <= 78)
        DefFrameRate = 13;
    else if (diff >= 70 && diff <= 72)
        DefFrameRate = 14;
    else if (diff >= 65 && diff <= 67)
        DefFrameRate = 15;
    else if (diff >= 61 && diff <= 64)
        DefFrameRate = 16;
    else if (diff >= 57 && diff <= 60)
        DefFrameRate = 17;
    else if (diff >= 54 && diff <= 56)
        DefFrameRate = 18;
    else if (diff >= 52 && diff <= 53)
        DefFrameRate = 19;
    else if (diff >= 49 && diff <= 51)
        DefFrameRate = 20;
    else if (diff >= 47 && diff <= 48)
        DefFrameRate = 21;
    else if (diff >= 45 && diff <= 46)
        DefFrameRate = 22;
    else if (diff >= 43 && diff <= 44)
        DefFrameRate = 23;
    else if (diff >= 41 && diff <= 42)
        DefFrameRate = 24;
    else if (diff >= 39 && diff <= 40)
        DefFrameRate = 25;
    else if (diff == 38)
        DefFrameRate = 26;
    else if (diff == 37)
        DefFrameRate = 27;
    else if (diff >= 35 && diff <= 36)
        DefFrameRate = 28;
    else if (diff == 34)
        DefFrameRate = 29;
    else if (diff >= 32 && diff <= 33)
        DefFrameRate = 30;

    //m_nFrameRate = DefFrameRate;
    printf("%s %d Adapt Frame Rate : %d\n", __FUNCTION__, __LINE__, DefFrameRate);
    return 0;
}

