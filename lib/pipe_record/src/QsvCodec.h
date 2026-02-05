#ifndef _QSVCODEC_H_
#define _QSVCODEC_H_

//#pragma once
#include <string>
#include <time.h>
#include <iostream>
#include <windows.h>
extern "C" {
#include "libavcodec/avcodec.h"
#include "libavformat/avformat.h"
#include "libavutil/opt.h"
#include "libavutil/imgutils.h"
    //#include "libavutil/error.h"
#include "libavutil/hwcontext.h"
#include "libavfilter/avfilter.h"
#include "libavutil/hwcontext_qsv.h"
#include "libswscale/swscale.h"
#include "libavutil/opt.h"
}

typedef unsigned short ushort;

typedef struct DecodeContext
{
    AVBufferRef* hw_device_ref;
} DecodeContext;

typedef struct SwsScaleContext
{
    int srcWidth;
    int srcHeight;
    int dstWidth;
    int dstHeight;
    AVPixelFormat iformat;
    AVPixelFormat oformat;
} SwsScaleContext;

class QsvCodec
{
public:
    QsvCodec();
    ~QsvCodec();

    int InitQsvCodec(AVFrame* frameYUV, const char* outfilename, int framerate, int codectype);
    int EnecodeData(const char* yuvbuff);
    int CloseQsvCodec();
    int ChangeFramerate(int num);

private:
    AVFormatContext* avformat_context;
    AVCodecContext* pCodec_context;
    AVCodec* m_AVCodec;
    AVStream* pAVStream;
    AVPacket* av_packet;
    AVFrame* av_frame;
    AVFrame* pSwsFrame;
    struct SwsContext* pSwsContext;
    int frame_index;
    uint8_t* out_buffer;
    uint8_t* Swout_buffer;
    int m_nYsize;

    int m_nInWidth;
    int m_nInHeight;
    int m_nframecnt;

    ushort m_nFramerate;
    ushort m_nGopSize;
    ushort m_nQmin;
    ushort m_nQmax;
    char m_szQuality[4];
    INT64 m_nPTSBase;
    INT64 m_nCurrPTS;

    int InitSwsContext(struct SwsContext** pSwsContext, SwsScaleContext* swsScaleContext);
    int flush_encoder(AVFormatContext* fmt_ctx, AVCodecContext* codec_ctx, unsigned int stream_index);
    int ReadEncodecConfig();
    int CheckConfig();
};

#endif // !_QSVCODEC_H_
