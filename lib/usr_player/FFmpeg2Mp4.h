#ifndef _FFMPEG2MP4_H_
#define _FFMPEG2MP4_H_

extern "C" {
#include "libavcodec/avcodec.h"
#include "libswscale/swscale.h"
#include "libavformat/avformat.h"
#include "libswresample/swresample.h"
#include "libavfilter/buffersink.h"
#include "libavfilter/buffersrc.h"
}
#include "UsrDomain.h"

#define RETRIEVAL_MODE_PLAYBACK   0
#define RETRIEVAL_MODE_BACKUP     1

typedef struct DecodeContext
{
    AVBufferRef* hw_device_ref;
} DecodeContext;

class FFmpeg2Mp4
{
public:
    FFmpeg2Mp4();
    ~FFmpeg2Mp4();

    int InitBackup(const TsMediaFrame mediaFrame, int framerate);
    int WriteBackupData(void* data, int len, unsigned short frametype);
    int WriteBackupAdata(void* data, int len);
    int StopBackup();
    int DeleteMp4();
    void SetBackupFile(const char* backupfile);

    int saveH264Data(unsigned char* avpkt_data, int avpkt_size);
    int saveYUVData(AVFrame* frameYUV);

    int FindFramerate(int diff);
    int CurrentFramerate(INT64 timediff, unsigned short framerate, int* outframerate);
    int ChangeFramerate(int num);

private:
    bool isIdrFrame2(uint8_t* buf, int len);
    bool isIdrFrameH265(uint8_t* buf);
    bool isIdrFrame1(uint8_t* buf, int size);
    bool isIdrFrameH265_1(uint8_t* buf, int size);
    int add_stream(AVCodec** codec, enum AVCodecID codec_id);
    int PcmPacket2AacPacket(void* data, int llen, AVPacket* ppacket, int size);



    int                        m_nAFramesize;
    char                       m_Backupfilename[MAX_FILE_PATH_LEN];

    AVOutputFormat*            m_ofmt;
    AVFormatContext*           m_ofmt_ctx;
    AVCodecContext*            m_pVCodecCtx;
    AVCodecContext*            m_pACodecCtx;
    AVCodec*                   m_video_codec;
    AVCodec*                   m_audio_codec;
    int                        m_audioindex_out;
    int                        m_videoindex_out;
    int                        m_frame_index_v;
    int                        m_frame_index_a;

    AVFrame*                   m_pFrame;
    SwrContext*                m_swr;

    int                        m_got_frame;

    uint8_t*                   m_outs[2];
    uint8_t*                   m_frame_buf;

    int                        m_waitkey;

    unsigned short             m_nEncodeType;
    uint                       m_nFrameHeight;
    uint                       m_nFrameWidth;
    bool                       m_initOK;

    short                      m_nTcount;
    int                        m_nFrameRate;
    int                        m_totaltimediff;
    AVPacket                   m_pkt;
    AVRational                 m_in_stream_time_base;
    AVRational                 m_i_frame_rate;

    INT64                      m_nCurrPTS;
    INT64                      m_nPTSBase;
};
#endif //_FFMPEG2MP4_H_

