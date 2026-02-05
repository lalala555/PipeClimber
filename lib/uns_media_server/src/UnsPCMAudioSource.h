#ifndef _UNS_PCM_AUDIO_SOURCE_H_
#define _UNS_PCM_AUDIO_SOURCE_H_

#include "AudioInputDevice.hh"
#include "RTSPClientCommon.h"

//typedef enum
//{
//    WA_PCM = 0x01,
//    WA_PCMA = 0x06,
//    WA_PCMU = 0x07,
//    WA_IMA_ADPCM = 0x11,
//    WA_UNKNOWN
//} WAV_AUDIO_FORMAT;


class UnsPCMAudioSource: public AudioInputDevice
{
public:

    static UnsPCMAudioSource* createNew(UsageEnvironment& env, funAudioCaptureCallback cbAudioCapture, long dwUser);

    void seekToPCMByte(unsigned byteNumber);
    void limitNumBytesToStream(unsigned numBytesToStream);
    // if "numBytesToStream" is >0, then we limit the stream to that number of bytes, before treating it as EOF

    unsigned char getAudioFormat();

protected:
    UnsPCMAudioSource(UsageEnvironment& env, funAudioCaptureCallback cbAudioCapture, long dwUser);
    // called only by createNew()

    virtual ~UnsPCMAudioSource();

    static void fileReadableHandler(UnsPCMAudioSource* source, int mask);
    void doReadFromFile();

private:
    // redefined virtual functions:
    virtual void doGetNextFrame();
    virtual void doStopGettingFrames();
    virtual Boolean setInputPort(int portIndex);
    virtual double getAverageLevel() const;

protected:
    unsigned fPreferredFrameSize;

private:
    funAudioCaptureCallback     m_cbAudioCapture;   //回调获取音频数据接口
    long                        m_dwUser;           //回调用户数据
    bool                        m_bZero;

    double fPlayTimePerSample; // useconds
    unsigned fLastPlayTime; // useconds
    int fScaleFactor;
    Boolean fLimitNumBytesToStream;
    unsigned fNumBytesToStream; // used iff "fLimitNumBytesToStream" is True
    unsigned char fAudioFormat;
};

#endif //_UNS_PCM_AUDIO_SOURCE_H_
