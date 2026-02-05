#include "WinAudioDecoder.h"
#ifdef WIN32
#include "TcUnsTime.h"
#include "USRError.h"

extern "C" {
#include "libavformat/avformat.h"
    //#include "libavfilter/avfilter.h"
#include "libavutil/opt.h"
#include "libavutil/imgutils.h"
#include "libavutil/error.h"
#include "libavutil/hwcontext.h"
}
#include "UnsOutputDebug.h"

WinAudioDecoder::WinAudioDecoder(void)
    : m_audioCodec(NULL)
    , m_audioCodecCtx(NULL)
    , m_audioFrame(NULL)
    , m_bOpen(false)
    , m_szBuffer(NULL)
    , m_nBufferSize(0)
{
    m_bOpen = false;
}

WinAudioDecoder::~WinAudioDecoder(void)
{
    Close();
    if (NULL != m_szBuffer)
    {
        delete[] m_szBuffer;
        m_szBuffer = NULL;
        m_nBufferSize = 0;
    }
}

int WinAudioDecoder::Open()
{
    if (m_bOpen)
        return 0;
    InitSdl(0);
    m_bOpen = true;
    return 0;
}
void WinAudioDecoder::Close()
{
    if (!m_bOpen)
        return;
    UninitSdl();
    UninitFfmpeg();
    m_bOpen = false;
}

int WinAudioDecoder::Play(const TsMediaFrame& mediaFrame)
{
    unsigned char* pData = (unsigned char*)mediaFrame.pszData;
    int nDataLen = mediaFrame.tsMediaFrameHead.nDataLength;

    return Play(pData, nDataLen, mediaFrame.tsMediaFrameHead.nEncoderType);
}
int WinAudioDecoder::Play(unsigned char* p_pData, int p_nDataLen, unsigned short p_nEncodeType)
{
    if (m_nEncoderType != p_nEncodeType)
    {
        UninitFfmpeg();

        int nRet = -1;
        if (ENM_ENCODER_TYPE_G711 == p_nEncodeType)
            nRet = InitFfmpeg(AV_CODEC_ID_PCM_ALAW);
        else
            nRet = InitFfmpeg(AV_CODEC_ID_H264);

        if ( USR_SUCCESS != nRet)
            return nRet;

        m_nEncoderType = p_nEncodeType;
    }
    int nRet = ffmpeg_decode(p_pData, p_nDataLen);
    if (USR_SUCCESS != nRet)
        return nRet;

    Display();
    return USR_SUCCESS;
}

#define AUDIO_DECODER_LOG 0
#if AUDIO_DECODER_LOG
#define LOG_BUF_PREFIX_SIZE 512
#define LOG_BUF_SIZE 1024
char libffmpeg_log_buf_prefix[LOG_BUF_PREFIX_SIZE];
char libffmpeg_log_buf[LOG_BUF_SIZE];
void libffmpeg_log_callback(void* ptr, int level, const char* fmt, va_list vl)
{
    int cnt = snprintf(libffmpeg_log_buf_prefix, LOG_BUF_PREFIX_SIZE, "%s", fmt);
    cnt = vsnprintf(libffmpeg_log_buf, LOG_BUF_SIZE, libffmpeg_log_buf_prefix, vl);

    unsOutputDebug("ffmpeg_log:%s\n", libffmpeg_log_buf);
}
#endif

int WinAudioDecoder::InitFfmpeg(AVCodecID p_enmAVCodecID)
{
    av_register_all();

#if AUDIO_DECODER_LOG
    av_log_set_level(AV_LOG_DEBUG);
    av_log_set_flags(AV_LOG_SKIP_REPEATED);
    av_log_set_callback(libffmpeg_log_callback);
#endif

    // AV_CODEC_ID H264是AV_CODEC_ID_H264, H265是AV_CODEC_ID_HEVC, 具体看ffmpeg源码中的宏定义
    m_audioCodec = avcodec_find_decoder(p_enmAVCodecID);
    m_audioCodecCtx = avcodec_alloc_context3(m_audioCodec);

    m_audioCodecCtx->sample_fmt = AV_SAMPLE_FMT_S16;
    m_audioCodecCtx->sample_rate = 8000;
    m_audioCodecCtx->channels = 1;

    int avcodecopenRes = avcodec_open2(m_audioCodecCtx, m_audioCodec, 0);
    if (avcodecopenRes < 0)
    {
        char szError[512] = {0};
        av_strerror(avcodecopenRes, szError, 512);
        if (m_audioCodecCtx)
        {
            av_free(m_audioCodecCtx);
            m_audioCodecCtx = NULL;
            return -1;
        }
    }
    m_audioFrame = av_frame_alloc();
    if (!m_audioFrame)
    {
        if (m_audioCodecCtx)
        {
            avcodec_close(m_audioCodecCtx);
            av_free(m_audioCodecCtx);
            m_audioCodecCtx = NULL;
        }
        return -1;
    }

    return USR_SUCCESS;
}

//释放解码器
void WinAudioDecoder::UninitFfmpeg()
{
    if (m_audioCodec && m_audioCodecCtx)
    {
        m_audioCodec->close(m_audioCodecCtx);
        m_audioCodec = NULL;
    }
    if (m_audioCodecCtx)
    {
        avcodec_close(m_audioCodecCtx);
        av_free(m_audioCodecCtx);
    }
    if (m_audioFrame)
        av_free(m_audioFrame);

    m_audioFrame = NULL;
    m_audioCodec = NULL;
    m_audioCodecCtx = NULL;
    m_nEncoderType = ENM_ENCODER_TYPE_UNKNOWN;
}

int WinAudioDecoder::InitSdl(unsigned long  hWnd)
{
    /*** 初始化SDL ***/
    if (SDL_Init(SDL_INIT_AUDIO | SDL_INIT_TIMER))
    {
        printf("Initialize SDL failed: %s\n", SDL_GetError());
        return -1;
    }

    /****************/

    /*** 初始化初始化SDL_AudioSpec结构体 ***/
    SDL_AudioSpec audioSpec;

    // 音频数据的采样率。常用的有48000，44100等
    audioSpec.freq = 8000;

    // 音频数据的格式
    audioSpec.format = AUDIO_S16SYS;

    // 声道数。例如单声道取值为1，立体声取值为2
    audioSpec.channels = 1;

    // 设置静音的值
    audioSpec.silence = 0;

    // 音频缓冲区中的采样个数，要求必须是2的n次方
    audioSpec.samples = 1024;//经测试，该值越大音频延迟越大

    // 填充音频缓冲区的回调函数
    audioSpec.callback = CB_FillAudioBuffer;
    audioSpec.userdata = this;
    /************************************/

    // 打开音频设备
#if USE_SDL_AUDIO_DEVICE
    m_nAudioDvs = 0;
    m_nAudioDvs = SDL_OpenAudioDevice(NULL, 0, &audioSpec, NULL, 1);
    if (m_nAudioDvs < 2)
    {
        const char* pszError = SDL_GetError();
        unsOutputDebug("Can not open audio! %s\n", pszError);
        return -1;
    }
    SDL_PauseAudioDevice(m_nAudioDvs, 0);
#else
    if (SDL_OpenAudio(&audioSpec, nullptr) < 0)
    {
        const char* pszError = SDL_GetError();
        unsOutputDebug("Can not open audio! %s\n", pszError);
        return -1;
    }
    SDL_PauseAudio(0);

#endif
    return USR_SUCCESS;
}

void WinAudioDecoder::UninitSdl()
{
#if USE_SDL_AUDIO_DEVICE
    SDL_CloseAudioDevice(m_nAudioDvs);
    m_nAudioDvs = 0;
#else
    SDL_CloseAudio();
#endif // USE_SDL_AUDIO_DEVICE
    //free(pcm_buffer);
    //SDL_Quit();
}

//解码, 把原始的H264/H265视频帧数据传入，得到解码后的YUV数据
/*
解码后的yuv数据在AVFrame *m_pic之中
m_pic->width 表示视频画面的像素宽度
m_pic->height 表示视频画面的像素高度
m_pic->format 表示yuv的格式，如比YUV420、YUV422、YUV444等，具体看ffmpeg源码中的枚举enum AVPixelFormat已经相关宏定义
m_pic->data[3] 表示解码后的yuv数据中元素data[0]、data[1]、data[2]分别表示Y、U、V
m_pic->linesize[3] 表示解码后的Y、U、V数据每行的size，linesize[0]、linesize[1]、linesize[2]分别表示Y、U、V
*/
int WinAudioDecoder::ffmpeg_decode(unsigned char* avpkt_data, int avpkt_size)
{
    AVPacket avpkt;
    memset(&avpkt, 0, sizeof(AVPacket));
    avpkt.data = avpkt_data;
    avpkt.size = avpkt_size;
    int nRet = avcodec_send_packet(m_audioCodecCtx, &avpkt);
    if (nRet != 0)
    {
        if (AVERROR(EAGAIN) == nRet)
        {
            unsOutputDebug("avcodec_send_packet return %d AVERROR(EAGAIN).\n\
                   input is not accepted in the current state - user \n\
                   must read output with avcodec_receive_frame() (once \n\
                   all output is read, the packet should be resent, and \n\
                   the call will not fail with EAGAIN).\n", nRet);
        }
        else if (AVERROR_EOF == nRet)
        {
            unsOutputDebug("avcodec_send_packet return %d AVERROR_EOF.\n\
                   the decoder has been flushed, and no new packets can \n\
                   be sent to it (also returned if more than 1 flush \n\
                   packet is sent).\n", nRet);
        }
        else if (AVERROR(EINVAL) == nRet)
        {
            unsOutputDebug("avcodec_send_packet return %d AVERROR(EINVAL).\n\
                   codec not opened, it is an encoder, or requires flush.\n", nRet);
        }
        else if (AVERROR(ENOMEM) == nRet)
        {
            unsOutputDebug("avcodec_send_packet return %d AVERROR(ENOMEM).\n\
                   failed to add packet to internal queue, or similar.\n", nRet);
        }
        else
        {
            //unsOutputDebug("avcodec_send_packet return %d.\n", nRet);
            char szErr[AV_ERROR_MAX_STRING_SIZE] = {0};
            av_make_error_string(szErr, AV_ERROR_MAX_STRING_SIZE, nRet);
            unsOutputDebug("%s %d err:%d %s\n", __FUNCTION__, __LINE__, nRet, szErr);
        }

        return -1;
    }

    //nRet = avcodec_receive_frame(m_audioCodecCtx, m_audioFrame);
    //if (nRet != 0)
    //{
    //    if (AVERROR(EAGAIN) == nRet)
    //    {
    //        unsOutputDebug("avcodec_receive_frame return %d AVERROR(EAGAIN).\n\
    //               input is not accepted in the current state - user \n\
    //               must read output with avcodec_receive_packet() (once \n\
    //               all output is read, the packet should be resent, and \n\
    //               the call will not fail with EAGAIN).\n", nRet);
    //    }
    //    else if (AVERROR_EOF == nRet)
    //    {
    //        unsOutputDebug("avcodec_receive_frame return %d AVERROR_EOF.\n\
    //               the encoder has been flushed, and no new frames can \n\
    //               be sent to it\n", nRet);
    //    }
    //    else if (AVERROR(EINVAL) == nRet)
    //    {
    //        unsOutputDebug("avcodec_receive_frame return %d AVERROR(EINVAL).\n\
    //               codec not opened, refcounted_frames not set, it is a \n\
    //               decoder, or requires flush\n", nRet);
    //    }
    //    else if (AVERROR(ENOMEM) == nRet)
    //    {
    //        unsOutputDebug("avcodec_receive_frame return %d AVERROR(ENOMEM).\n\
    //               failed to add packet to internal queue, or similar\n", nRet);
    //    }
    //    else
    //        unsOutputDebug("avcodec_receive_frame return %d.\n", nRet);
    //    return -1;
    //}

    return USR_SUCCESS;
}

void WinAudioDecoder::CB_FillAudioBuffer(void* userdata, Uint8* stream, int len)
{
    //unsOutputDebug("%s %d %p\n", __FUNCTION__, __LINE__, userdata);
    WinAudioDecoder* pDecoder = (WinAudioDecoder*)userdata;
    pDecoder->FillAudioBuffer(stream, len);
}

void WinAudioDecoder::FillAudioBuffer(Uint8* stream, int len)
{
    SDL_memset(stream, 0, len);
    // 判断是否有读到数据

#if 0
    int len1 = 0;
    while (len > 0)
    {
        len1 = m_audioBuffer.Read((uint8_t*)stream + len1, len);
        len = len - len1;
    }
#else
    len = len > m_nBufferSize ? m_nBufferSize : len;
    int nReadLen = m_audioBuffer.Read(m_szBuffer, len);
    if (0 >= nReadLen)
        return;

    //unsOutputDebugMsec("%s %d %p len:%d\n", __FUNCTION__, __LINE__, this, nReadLen);
    SDL_MixAudio(stream, m_szBuffer, nReadLen, SDL_MIX_MAXVOLUME);
#endif
}

void WinAudioDecoder::Display()
{
    int nRet = avcodec_receive_frame(m_audioCodecCtx, m_audioFrame);
    if (nRet != 0)
    {
        if (AVERROR(EAGAIN) == nRet)
        {
            unsOutputDebug("avcodec_receive_frame return %d AVERROR(EAGAIN).\n\
                   input is not accepted in the current state - user \n\
                   must read output with avcodec_receive_packet() (once \n\
                   all output is read, the packet should be resent, and \n\
                   the call will not fail with EAGAIN).\n", nRet);
        }
        else if (AVERROR_EOF == nRet)
        {
            unsOutputDebug("avcodec_receive_frame return %d AVERROR_EOF.\n\
                   the encoder has been flushed, and no new frames can \n\
                   be sent to it\n", nRet);
        }
        else if (AVERROR(EINVAL) == nRet)
        {
            unsOutputDebug("avcodec_receive_frame return %d AVERROR(EINVAL).\n\
                   codec not opened, refcounted_frames not set, it is a \n\
                   decoder, or requires flush\n", nRet);
        }
        else if (AVERROR(ENOMEM) == nRet)
        {
            unsOutputDebug("avcodec_receive_frame return %d AVERROR(ENOMEM).\n\
                   failed to add packet to internal queue, or similar\n", nRet);
        }
        else
            unsOutputDebug("avcodec_receive_frame return %d.\n", nRet);

        return;
    }
    if (!m_bOpen)
    {
        if (NULL == m_szBuffer)
        {
            m_nBufferSize = 1024 * 64;
            m_audioBuffer.Init(m_nBufferSize);
            m_szBuffer = new uint8_t[m_nBufferSize];
        }
        Open();
    }
    //data_count += m_audioFrame->linesize[0];

    m_audioBuffer.Write(m_audioFrame->data[0], m_audioFrame->linesize[0]);

    //unsOutputDebugMsec("%s %d %p len:%d\n", __FUNCTION__, __LINE__, this, m_audioFrame->linesize[0]);


#if 0
    FILE* pf = fopen("fromG711a.pcm", "ab+");
    if (NULL == pf)
        return;
    fwrite(m_audioFrame->data[0], 1, m_audioFrame->linesize[0], pf);
    fclose(pf);
#endif
}
#endif
