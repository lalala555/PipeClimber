#include "UnsRTSPSink.h"
#include "UnsOutputDebug.h"
#include "USRError.h"
#include "TcUnsTime.h"

// Implementation of "DummySink":

// Even though we're not going to be doing anything with the incoming data, we still need to receive it.
// Define the size of the buffer that we'll use:
#define DUMMY_SINK_RECEIVE_BUFFER_SIZE 1000000

TcUnsRTSPSink* TcUnsRTSPSink::createNew(UsageEnvironment& env, MediaSubsession& subsession, char const* streamId)
{
    return new TcUnsRTSPSink(env, subsession, streamId);
}

TcUnsRTSPSink::TcUnsRTSPSink(UsageEnvironment& env, MediaSubsession& subsession, char const* streamId)
    : MediaSink(env),
      m_subsession(subsession)
    , m_bFirst(true)
    , m_nFrameLen(0)
    , funCb(NULL)
    , m_rtspUser(0)
{
    m_szStreamId = strDup(streamId);
    m_szReceiveBuffer = new u_int8_t[DUMMY_SINK_RECEIVE_BUFFER_SIZE];
    initFrameHead();
}

TcUnsRTSPSink::~TcUnsRTSPSink()
{
    delete[] m_szReceiveBuffer;
    delete[] m_szStreamId;
}

void TcUnsRTSPSink::initFrameHead()
{
    UNS_ZERO(m_mediaFrame);
    m_nTcount = 0;
    unsOutputDebug("%s %p %s\n", __FUNCTION__, this, m_subsession.mediumName());

    //以下三个字段在RTSPMediaSource中填充
    //m_mediaFrame.tsMediaFrameHead.sDeviceID[ROBOT_ID_LEN];	//设备ID
    //m_mediaFrame.tsMediaFrameHead.nChannelID;					//视频通道号
    //m_mediaFrame.tsMediaFrameHead.nStreamID;					//流编号

    if (0 == strcasecmp(m_subsession.mediumName(), "audio"))
        m_mediaFrame.tsMediaFrameHead.nStreamType = ENM_STREAM_TYPE_AUDIO;
    else
    {
        fillHeader();
        m_mediaFrame.tsMediaFrameHead.nStreamType = ENM_STREAM_TYPE_VIDEO;
    }

    if (0 == strcasecmp(m_subsession.codecName(), "H265"))
        m_mediaFrame.tsMediaFrameHead.nEncoderType = ENM_ENCODER_TYPE_H265;
    else if (0 == strcasecmp(m_subsession.codecName(), "H264"))
        m_mediaFrame.tsMediaFrameHead.nEncoderType = ENM_ENCODER_TYPE_H264;
    else if (0 == strcasecmp(m_subsession.codecName(), "PCMA"))
        m_mediaFrame.tsMediaFrameHead.nEncoderType = ENM_ENCODER_TYPE_G711;				//编码格式,TeEncoderType

    //m_mediaFrame.tsMediaFrameHead.nSequenceId++;				//数据帧序号
    m_mediaFrame.tsMediaFrameHead.nFrameType = ENM_FRAME_TYPE_UNKNOWN;					//数据帧类型,TeFrameType
    m_mediaFrame.tsMediaFrameHead.nFrameRate = m_subsession.videoFPS();					//帧率
    m_mediaFrame.tsMediaFrameHead.nBitRate = 0;					//当前码率　
    m_mediaFrame.tsMediaFrameHead.nImageWidth = m_subsession.videoWidth();				//视频宽度
    m_mediaFrame.tsMediaFrameHead.nImageHeight = m_subsession.videoHeight();				//视频高度
    m_mediaFrame.tsMediaFrameHead.nVideoFormat = 0;				//当前视频制式,TeVideoFormat
    //m_mediaFrame.tsMediaFrameHead.nTimestamp = (INT64)rtpTimestamp * 1000 / rtpTimestampFrequency;					//数据采集时间戳，单位为毫秒
    //m_mediaFrame.tsMediaFrameHead.nDataLength = frameSize;				//数据有效长度
    //m_mediaFrame.pszData = (char*)m_szReceiveBuffer;
}

void TcUnsRTSPSink::SetFrameCallback(funRtspFrameCallback cb, long user)
{
    funCb = cb;
    m_rtspUser = user;
}


void TcUnsRTSPSink::SetUnsChannelID(int channelID)
{
    m_mediaFrame.tsMediaFrameHead.nChannelID = channelID;
}

void TcUnsRTSPSink::afterGettingFrame(void* clientData, unsigned frameSize, unsigned numTruncatedBytes,
                                      struct timeval presentationTime, unsigned durationInMicroseconds)
{
    TcUnsRTSPSink* sink = (TcUnsRTSPSink*)clientData;
    sink->afterGettingFrame(frameSize, numTruncatedBytes, presentationTime, durationInMicroseconds);
}

// If you don't want to see debugging output for each received frame, then comment out the following line:
//#define DEBUG_PRINT_EACH_RECEIVED_FRAME 1

void TcUnsRTSPSink::afterGettingFrame(unsigned frameSize, unsigned numTruncatedBytes,
                                      struct timeval presentationTime, unsigned /*durationInMicroseconds*/)
{
    // We've just received a frame of data.  (Optionally) print out information about it:
    if (ENM_STREAM_TYPE_AUDIO == m_mediaFrame.tsMediaFrameHead.nStreamType)
    {
        //unsOutputDebugMsec("%s %s %u %s %u\n", __FUNCTION__, m_subsession.mediumName(), frameSize, m_subsession.codecName(), m_subsession.rtpTimestampFrequency());
        consumeAudioFrame(frameSize);
    }
    else
        consumeFrame(frameSize);

    // Then continue, to request the next frame of data:
    continuePlaying();
}

void TcUnsRTSPSink::consumeFrame(unsigned frameSize)
{
    if (frameSize <= 0)
        return;

    /*if (!m_TrueFrame)
    {
        m_nLastTimestamp = m_nCurrTimestamp;
        m_nCurrTimestamp = m_subsession.rtpSource()->curPacketRTPTimestamp() / 90;
        if (m_nLastTimestamp > 0 && m_nCurrTimestamp > 0 && m_nLastTimestamp != m_nCurrTimestamp)
        {
            if (0 == CurrentFramerate(m_nLastTimestamp, m_nCurrTimestamp, m_mediaFrame.tsMediaFrameHead.nFrameRate))
                return;
            m_TrueFrame = true;
        }
        else
            return;
    }*/

    bool bMark = m_subsession.rtpSource()->curPacketMarkerBit();
    bool bCompleteFrame = false;
    if (m_mediaFrame.tsMediaFrameHead.nEncoderType == ENM_ENCODER_TYPE_H264)
        bCompleteFrame = checkH264Frame(frameSize, bMark);
    else if (m_mediaFrame.tsMediaFrameHead.nEncoderType == ENM_ENCODER_TYPE_H265)
        bCompleteFrame = checkH265Frame(frameSize);

    if (!bCompleteFrame)
        return ;

    if (NULL != funCb)
    {
        u_int32_t rtpTimestamp = m_subsession.rtpSource()->curPacketRTPTimestamp();
        unsigned int rtpTimestampFrequency = m_subsession.rtpTimestampFrequency();
        if (0 == rtpTimestampFrequency)
            rtpTimestampFrequency = 90000;

        //         unsigned short nEncodeType = ENM_ENCODER_TYPE_H265;
        //         if (0 == strcasecmp(m_subsession.codecName(), "H264"))
        //             nEncodeType = ENM_ENCODER_TYPE_H264;

        //m_mediaFrame.tsMediaFrameHead.nStreamType = ENM_STREAM_TYPE_VIDEO;

        m_mediaFrame.tsMediaFrameHead.nTimestamp = (INT64) rtpTimestamp * 1000 / rtpTimestampFrequency;
#if TEST_TcUnsRTSPSink
        if (m_mediaFrame.tsMediaFrameHead.nChannelID == 1)
        {
            if (m_tFrist._tF == 0)
            {
                m_tFrist._tF = m_mediaFrame.tsMediaFrameHead.nTimestamp;
                m_tFrist._tS = TcUnsTime::GetMilliseconds();

                m_tLast30IFrame = m_tFrist;
                m_tLastIFrame = m_tFrist;
                m_tLast = m_tFrist;
            }
            //累计   30个I帧   I帧间隔   两帧间隔
            if (m_mediaFrame.tsMediaFrameHead.nFrameType == ENM_FRAME_TYPE_I)
                m_nTcount++;

            TestTime tCurr;
            tCurr._tF = m_mediaFrame.tsMediaFrameHead.nTimestamp;
            tCurr._tS = TcUnsTime::GetMilliseconds();
            if (m_nTcount > 10)
            {
                unsOutputDebug("%s %d channel:%d total:{%s} 30diff:{%s} IFrame:{%s} frame:{%s}\n",
                               __FUNCTION__, __LINE__, m_mediaFrame.tsMediaFrameHead.nChannelID,
                               tCurr - m_tFrist, tCurr - m_tLast30IFrame, tCurr - m_tLastIFrame, tCurr - m_tLast);

                m_tLast30IFrame = tCurr;
                m_tLastIFrame = tCurr;
                m_tLast = tCurr;
                m_nTcount = 0;
            }
            else
            {
                m_tLast = tCurr;
                if (m_mediaFrame.tsMediaFrameHead.nFrameType == ENM_FRAME_TYPE_I)
                    m_tLastIFrame = tCurr;
            }
        }
#endif
        /*if (m_mediaFrame.tsMediaFrameHead.nChannelID == 1 && m_nLastTimestamp != 0)
        {
            m_nCurrTimestamp = m_mediaFrame.tsMediaFrameHead.nTimestamp;
            int diff = m_nCurrTimestamp - m_nLastTimestamp;
            if (diff == 40 || diff == 83 || diff == 84)
                unsOutputDebug("abm ----------- 192.168.1.61 diff: %d \n", diff);
            else
                unsOutputDebug("abm -----------diffrent  192.168.1.61 diff: %d \n", diff);
            m_nLastTimestamp = m_nCurrTimestamp;
        }

        if (m_mediaFrame.tsMediaFrameHead.nChannelID == 1 && m_nLastTimestamp == 0)
            m_nLastTimestamp = m_mediaFrame.tsMediaFrameHead.nTimestamp;*/

        //m_mediaFrame.tsMediaFrameHead.nEncoderType = nEncodeType;
        m_mediaFrame.tsMediaFrameHead.nSequenceId++;
        //m_mediaFrame.tsMediaFrameHead.nBitRate = 0;
        //m_mediaFrame.tsMediaFrameHead.nImageWidth = m_subsession.videoWidth();
        //m_mediaFrame.tsMediaFrameHead.nImageHeight = m_subsession.videoHeight();
        //m_mediaFrame.tsMediaFrameHead.nFrameRate = m_subsession.videoFPS();

        /*if (0 != m_nFrameRate)
            m_mediaFrame.tsMediaFrameHead.nFrameRate = m_nFrameRate;*/

        m_mediaFrame.pszData = (char*)m_szReceiveBuffer;
        m_mediaFrame.tsMediaFrameHead.nDataLength = m_nFrameLen;
        (*funCb)(&m_mediaFrame, m_rtspUser);

        //printf("**** consume rtp:%u double:%f  frame:%lld test:%lld end *****\n", rtpTimestamp, dTimestamp, mediaFrame.tsMediaFrameHead.nTimestamp, nTimestamp);
    }

    m_nFrameLen = 4;
}

void TcUnsRTSPSink::consumeAudioFrame(unsigned frameSize)
{
    if (frameSize <= 0)
        return;

    if (NULL == funCb)
        return;

    //以下三个字段在RTSPMediaSource中填充
    //m_mediaFrame.tsMediaFrameHead.sDeviceID[ROBOT_ID_LEN];	//设备ID
    //m_mediaFrame.tsMediaFrameHead.nChannelID;					//视频通道号
    //m_mediaFrame.tsMediaFrameHead.nStreamID;					//流编号

    u_int32_t rtpTimestamp = m_subsession.rtpSource()->curPacketRTPTimestamp();
    unsigned int rtpTimestampFrequency = m_subsession.rtpTimestampFrequency();
    if (0 == rtpTimestampFrequency)
        rtpTimestampFrequency = 8000;

    //m_mediaFrame.tsMediaFrameHead.nStreamType = ENM_STREAM_TYPE_AUDIO;				//流类型，TeStreamType
    //if (0 == strcasecmp(m_subsession.codecName(), "PCMA"))
    //    m_mediaFrame.tsMediaFrameHead.nEncoderType = ENM_ENCODER_TYPE_G711;				//编码格式,TeEncoderType
    m_mediaFrame.tsMediaFrameHead.nSequenceId++;				//数据帧序号
    //m_mediaFrame.tsMediaFrameHead.nFrameType = ENM_FRAME_TYPE_UNKNOWN;					//数据帧类型,TeFrameType
    //m_mediaFrame.tsMediaFrameHead.nFrameRate = m_subsession.videoFPS();					//帧率
    //m_mediaFrame.tsMediaFrameHead.nBitRate = 0;					//当前码率　
    //m_mediaFrame.tsMediaFrameHead.nImageWidth = 0;				//视频宽度
    //m_mediaFrame.tsMediaFrameHead.nImageHeight = 0;				//视频高度
    //m_mediaFrame.tsMediaFrameHead.nVideoFormat = 0;				//当前视频制式,TeVideoFormat
    m_mediaFrame.tsMediaFrameHead.nTimestamp = (INT64)rtpTimestamp * 1000 / rtpTimestampFrequency;					//数据采集时间戳，单位为毫秒
    m_mediaFrame.tsMediaFrameHead.nDataLength = frameSize;				//数据有效长度
    m_mediaFrame.pszData = (char*)m_szReceiveBuffer;

    (*funCb)(&m_mediaFrame, m_rtspUser);
}

void TcUnsRTSPSink::fillHeader()
{
    char head[4] = {0x00, 0x00, 0x00, 0x01};
    memcpy(m_szReceiveBuffer + m_nFrameLen, head, 4);
    m_nFrameLen += 4;
}

bool TcUnsRTSPSink::checkH264Frame(unsigned frameSize, bool mark)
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
        m_mediaFrame.tsMediaFrameHead.nFrameType = ENM_FRAME_TYPE_I;
    }
    else
    {
        m_nFrameLen += frameSize;
        m_mediaFrame.tsMediaFrameHead.nFrameType = ENM_FRAME_TYPE_P;
    }

    if (0 == mark)
    {
        fillHeader();
        return false;
    }

    return true;
}

bool TcUnsRTSPSink::checkH265Frame(unsigned frameSize)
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
        m_mediaFrame.tsMediaFrameHead.nFrameType = ENM_FRAME_TYPE_I;
    }
    else
    {
        m_nFrameLen += frameSize;
        m_mediaFrame.tsMediaFrameHead.nFrameType = ENM_FRAME_TYPE_P;
    }
    return true;
}

Boolean TcUnsRTSPSink::continuePlaying()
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

int TcUnsRTSPSink::CurrentFramerate(INT64 last, INT64 curr, unsigned short framerate)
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

int TcUnsRTSPSink::FindFramerate(int diff)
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
    unsOutputDebug("%s %d Adapt Frame Rate : %d\n", __FUNCTION__, __LINE__, DefFrameRate);
    return 0;
}

