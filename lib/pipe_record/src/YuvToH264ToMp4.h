#ifndef _YUV_TO_H264_TO_MP4_H_
#define _YUV_TO_H264_TO_MP4_H_

extern "C" {
#include "libavcodec/avcodec.h"
#include "libavformat/avformat.h"
}

#include <windows.h>

typedef unsigned short ushort;
class YuvToH264ToMp4
{
public:
    YuvToH264ToMp4();
    ~YuvToH264ToMp4();

    //·â×°MP4
    int init(AVFrame* frameYUV, const char* file, int framerate, int codectype);
    int WriteFrame(const char* yuvBuff);
    int CloseMp4();
    int ChangeFramerate(int num);
    int CheckConfig();

private:
    int YuvToH264ToMp4::ReadEncodecConfig();

    int openMp4(const char* file);

public:
    int                     m_nRecordFlag;
    char                    m_szRecordFile[MAX_PATH];

    AVCodec*                m_codec;
    AVCodecContext*         m_codecCtx;
    AVPacket                m_pkt;

    AVFormatContext*        m_formatCtx;
    int                     m_ptsInc;

    AVFrame*                m_frameYUV;
    AVFrame                 m_avFrame;

    int                     m_nEncodeType;

    INT64                   m_nTestYuvBegin;
    INT64                   m_nTestYuvEnd;
    int                     m_nCurrFramerate;
    int                     m_framecnt;
    INT64                   m_nCurrPTS;
    INT64                   m_nPTSBase;

    ushort m_nGopSize;
    ushort m_nQmin;
    ushort m_nQmax;
    char m_szQuality[4];
};


#endif //_YUV_TO_H264_TO_MP4_H_

