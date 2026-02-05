#ifndef _YUV_H264_MUXER_H_
#define _YUV_H264_MUXER_H_

extern "C"
{
#include "libavcodec/avcodec.h"
#include "libavformat/avformat.h"
}
#include "UsrDomain.h"
#include "TcUnsThread.h"
//#include "ProxyThread.h"
#include <queue>

typedef std::queue<uint8_t*> BuffQueue;

class YuvH264Muxer : public TcUnsThread
{
public:
    YuvH264Muxer();
    ~YuvH264Muxer();

    void SetRecordFlag(int recordFlag);
    int GetRecordFlag();

    void SetRecordFile(const char* recordFile);
    const char* GetRecordFile();

    void SetCBRecordStatus(funcCBRecordStatus cbFunc, ulong dwUser);

    //·â×°MP4
    int init(AVFrame* frameYUV, const char* file);
    void WriteFrame(AVFrame* frameYUV);
    void CloseMp4();

private:
    //ProxyThread*            m_muxingThread;
    virtual bool BeforeThreadStart();
    virtual bool AfterThreadStop();
    virtual int Thread();

    int Muxing(int& wBuffSize, int& rBuffSize);
    int MuxingEnd();

private:
    int openMp4(const char* file);

private:
    int                     m_nRecordFlag;
    char                    m_szRecordFile[MAX_PATH];
    INT64                   m_nFrameCnt;

    AVCodec*                m_codec;
    AVCodecContext*         m_codecCtx;
    AVPacket                m_pkt;

    AVFormatContext*        m_formatCtx;
    int                     m_ptsInc;

    TcUnsMutex              m_mutex;
    uint8_t*                m_szPictureBuf;
    int                     m_nPictureSize;

    BuffQueue               m_wBuffQueue;
    BuffQueue               m_rBuffQueue;

    AVFrame*                m_frameYUV;
    bool                    m_bMuxing;

    INT64                   m_nWCnt;
    INT64                   m_nRSeq;
    INT64                   m_nTestLastEnd;

    funcCBRecordStatus  m_cbFunc;
    ulong               m_dwUser;
};


#endif //_YUV_H264_MUXER_H_

