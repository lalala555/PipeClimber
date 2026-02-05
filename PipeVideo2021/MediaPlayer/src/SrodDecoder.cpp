#include "SrodDecoder.h"
#include "logger.h"
extern "C" {
#include "libavformat/avformat.h"
#include "libavutil/opt.h"
#include "libavutil/imgutils.h"
#include "libavutil/error.h"

#include "libavcodec/avcodec.h"

#include "libavutil/buffer.h"
#include "libavutil/hwcontext.h"
#include "libavutil/hwcontext_qsv.h"
#include "libavutil/mem.h"

    unsigned char sps_pps[] = { 0x00, 0x00, 0x00, 0x01, 0x67,
                                0x64, 0x00, 0x2a, 0xad, 0x84,
                                0x01, 0x0c, 0x20, 0x08, 0x61,
                                0x00, 0x43, 0x08, 0x02, 0x18,
                                0x40, 0x10, 0xc2, 0x00, 0x84,
                                0x3b, 0x50, 0x3c, 0x01, 0x13,
                                0xf2, 0xcd, 0xc0, 0x40, 0x40,
                                0x50, 0x00, 0x00, 0x03, 0x00,
                                0x10, 0x00, 0x00, 0x03, 0x03,
                                0x28, 0x40, 0x00, 0x00, 0x00,
                                0x01, 0x68, 0xee, 0x3c, 0xb0
                              };
}
#include "SrodError.pb.h"
static enum AVPixelFormat hw_pix_fmt;
#define ENABLE_HW 0;
struct SwsContext* img_convert_ctx = nullptr; //用于解码后的格式转换
void YUYV422_TO_YUV420P(AVFrame* src, AVFrame* dst)
{
    AVFrame* Input_pFrame = nullptr;
    AVFrame* Output_pFrame = nullptr;

    //     /*1. 申请空间*/
    //     Input_pFrame = av_frame_alloc();
    //     Output_pFrame = av_frame_alloc();
    //     /*2.设置转码参数*/
    //     img_convert_ctx = sws_getContext(video_width, video_height, AV_PIX_FMT_YUVJ422P, //输入
    //                                      video_width, video_height, AV_PIX_FMT_YUV420P,   //输出
    //                                      SWS_BICUBIC, nullptr, nullptr, nullptr);
    //     /*3. 申请转码需要空间*/
    //     /*4. 设置转码的源数据地址*/
    //     int a = avpicture_fill((AVPicture*)Input_pFrame, yuyv422, AV_PIX_FMT_YUVJ422P, video_width, video_height);
    //     int b = avpicture_fill((AVPicture*)Output_pFrame, yuv420p, AV_PIX_FMT_YUV420P, video_width, video_height);
    //
    //     //转格式
    //     sws_scale(img_convert_ctx,
    //               (uint8_t const**)Input_pFrame->data, Input_pFrame->linesize,
    //               0, video_height, Output_pFrame->data, Output_pFrame->linesize);
    //     //释放空间
    //     if (Input_pFrame)
    //         av_free(Input_pFrame);
    //     if (Output_pFrame)
    //         av_free(Output_pFrame);
    //     if (img_convert_ctx)
    //         sws_freeContext(img_convert_ctx);
    /* create scaling context */


    /* convert to destination format */
    sws_scale(img_convert_ctx, src->data,
              src->linesize, 0, 1200, dst->data, dst->linesize);
    //sws_freeContext(img_convert_ctx);

    // yuv420p = *dst_data;
    // yuyv422 = *dst_data;

}

enum AVPixelFormat find_fmt_by_hw_type(const enum AVHWDeviceType type)
{
    enum AVPixelFormat fmt;
    switch (type)
    {
    case AV_HWDEVICE_TYPE_VAAPI:
        fmt = AV_PIX_FMT_VAAPI;
        break;
    case AV_HWDEVICE_TYPE_DXVA2:
        fmt = AV_PIX_FMT_DXVA2_VLD;
        break;
    case AV_HWDEVICE_TYPE_D3D11VA:
        fmt = AV_PIX_FMT_D3D11;
        break;
    case AV_HWDEVICE_TYPE_QSV:
        fmt = AV_PIX_FMT_QSV;
        break;
    case AV_HWDEVICE_TYPE_VDPAU:
        fmt = AV_PIX_FMT_VDPAU;
        break;
    case AV_HWDEVICE_TYPE_VIDEOTOOLBOX:
        fmt = AV_PIX_FMT_VIDEOTOOLBOX;
        break;
    default:
        fmt = AV_PIX_FMT_NONE;
        break;
    }
    return fmt;
}

static enum AVPixelFormat get_hw_format(AVCodecContext* ctx,
                                        const enum AVPixelFormat* pix_fmts)
{
    const enum AVPixelFormat* p;

    for (p = pix_fmts; *p != -1; p++)
    {
        if (*p == hw_pix_fmt)
            return *p;
    }

    fprintf(stderr, "Failed to get HW surface format.\n");
    return AV_PIX_FMT_NONE;
}

int SrodDecoder::InitHwDecoder(AVCodecContext* ctx)
{
    int err = av_hwdevice_ctx_create(&m_hwDeviceCtx, m_hwDeviceType, NULL, NULL, 0);
    if (err < 0)
    {
        char szErr[AV_ERROR_MAX_STRING_SIZE] = { 0 };
        av_strerror(err, szErr, AV_ERROR_MAX_STRING_SIZE);
        fprintf(stderr, "%s\n", szErr);
        return err;
    }
    ctx->hw_device_ctx = av_buffer_ref(m_hwDeviceCtx);

    return err;
}

SrodDecoder::SrodDecoder(void)
    : m_encodingType(ENCODING_UNKNOWN)
    , m_codec(nullptr)
    , m_codecCtx(nullptr)
    , m_frameYUV(nullptr)
    , m_frameYUV1(nullptr)
    , m_frameHw(nullptr)
    , m_hwDeviceCtx(NULL)
    , m_hwDeviceType(AV_HWDEVICE_TYPE_NONE)
    , m_hwPixFmt(AV_PIX_FMT_NONE)
{

}
SrodDecoder::~SrodDecoder(void)
{
    uninitFfmpeg();
}

std::queue<std::pair<unsigned char*, int>>  m_frams;
int SrodDecoder::decode(const void* p_srodFrame)
{
    SrodFrame* srodFrame = (SrodFrame*)p_srodFrame;
#if ENABLE_HW

    m_frams.push({ (unsigned char*)srodFrame->_frame, srodFrame->_head._frameLen });
#endif

    if (m_encodingType != srodFrame->_head._encodingType)
    {
        uninitFfmpeg();

        int nRet = initFfmpeg(static_cast<EncodingType>(srodFrame->_head._encodingType));
        if (Srod::Error::SROD_ERR_SUCCESS != nRet)
            return nRet;

        m_encodingType = (EncodingType)srodFrame->_head._encodingType;
    }

    if (ENCODING_H265 == srodFrame->_head._encodingType || ENCODING_H264 == srodFrame->_head._encodingType  || ENCODING_MJPEG == srodFrame->_head._encodingType)
    {
        unsigned char* pData = (unsigned char*)srodFrame->_frame;
        int nDataLen = srodFrame->_head._frameLen;
        int nRet = ffmpegDecode(pData, nDataLen);
        if (Srod::Error::SROD_ERR_SUCCESS != nRet)
        {
            uninitFfmpeg();
            return nRet;
        }
    }

    else if (ENCODING_YV12 == srodFrame->_head._encodingType)
    {
        av_image_fill_arrays(m_frameYUV->data, m_frameYUV->linesize, (const uint8_t*)srodFrame->_frame, AV_PIX_FMT_YUV420P, srodFrame->_head._imageWidth, srodFrame->_head._imageHeight, 1);

        //交换UV数据, YV12转YUV420
        uint8_t* yuvBuff = m_frameYUV->data[1];
        m_frameYUV->data[1] = m_frameYUV->data[2];
        m_frameYUV->data[2] = yuvBuff;
        m_frameYUV->width = srodFrame->_head._imageWidth;
        m_frameYUV->height = srodFrame->_head._imageHeight;
        m_frameYUV->format = AV_PIX_FMT_YUV420P;
    }

    return Srod::Error::SROD_ERR_SUCCESS;
}

AVFrame* SrodDecoder::getYUV()
{
    if (ENCODING_MJPEG == m_encodingType)
        return m_frameYUV1;
    else
        return m_frameYUV;
}

typedef struct DecodeContext
{
    AVBufferRef* hw_device_ref;
} DecodeContext;

static AVPixelFormat get_format(AVCodecContext* avctx, const enum AVPixelFormat* pix_fmts)
{
    while (*pix_fmts != AV_PIX_FMT_NONE)
    {
        if (*pix_fmts == AV_PIX_FMT_QSV)
        {
            DecodeContext* decode = (DecodeContext*)avctx->opaque;
            AVHWFramesContext*  frames_ctx;
            AVQSVFramesContext* frames_hwctx;
            int ret;

            /* create a pool of surfaces to be used by the decoder */
            avctx->hw_frames_ctx = av_hwframe_ctx_alloc(decode->hw_device_ref);
            if (!avctx->hw_frames_ctx)
                return AV_PIX_FMT_NONE;
            frames_ctx = (AVHWFramesContext*)avctx->hw_frames_ctx->data;
            frames_hwctx = (AVQSVFramesContext*)frames_ctx->hwctx;

            frames_ctx->format = AV_PIX_FMT_QSV;
            frames_ctx->sw_format = avctx->sw_pix_fmt;
            frames_ctx->width = FFALIGN(avctx->coded_width, 32);
            frames_ctx->height = FFALIGN(avctx->coded_height, 32);
            frames_ctx->initial_pool_size = 32;

            frames_hwctx->frame_type = MFX_MEMTYPE_VIDEO_MEMORY_DECODER_TARGET;

            ret = av_hwframe_ctx_init(avctx->hw_frames_ctx);
            if (ret < 0)
                return AV_PIX_FMT_NONE;

            return AV_PIX_FMT_QSV;
        }

        pix_fmts++;
    }

    fprintf(stderr, "The QSV pixel format not offered in get_format()\n");

    return AV_PIX_FMT_NONE;
}

std::mutex mtx;
void mylogger(void* pttr, int level, const char* fmt, va_list vl)
{
    /* FILE* fp = fopen("FFmpegLog.txt", "a+");
     if (fp)
     {
         vfprintf(fp, fmt, vl);
         fflush(fp);
         fclose(fp);
     }

     std::cout << fmt << std::endl;*/
}



static int read_packet(void* opaque, uint8_t* buf, int buf_size)
{
    // std::lock_guard<std::mutex> lock(mtx);
    if (!m_frams.empty())
    {
        auto ele = m_frams.front();
        m_frams.pop();

        memcpy(buf, ele.first, ele.second);
        return ele.second;
    }
    else
        return 0;
}

AVStream* video_st = NULL;
AVFormatContext* fmt_ctx = NULL;
DecodeContext decode1 = { NULL };

int SrodDecoder::initFfmpeg(EncodingType p_encodingType)
{
   // av_log_set_level(AV_LOG_DEBUG);
    //av_log_set_callback(mylogger);

    //av_log(NULL, AV_LOG_DEBUG, "hello");

    //av_log(NULL, AV_LOG_DEBUG, "FFmpeg version: %s\n", av_version_info());

    m_encodingType = p_encodingType;
    //if (ENCODING_H265 == p_encodingType || ENCODING_H264 == p_encodingType || ENCODING_MJPEG == p_encodingType)
    //{
    //    AVCodecID codecID = AV_CODEC_ID_H264;// = ENCODING_H265 == p_encodingType ? AV_CODEC_ID_HEVC : AV_CODEC_ID_H264;
    //    if (ENCODING_H265 == p_encodingType)
    //        codecID = AV_CODEC_ID_HEVC;
    //    else if (ENCODING_MJPEG == p_encodingType)
    //    {
    //        codecID = AV_CODEC_ID_MJPEG;
    //        img_convert_ctx = sws_getContext(1600, 1200, AV_PIX_FMT_YUVJ422P,
    //                                         1600, 1200, AV_PIX_FMT_YUV420P,
    //                                         SWS_BILINEAR, NULL, NULL, NULL);
    //    }
    //    m_codec = avcodec_find_decoder(codecID);
    //    m_codecCtx = avcodec_alloc_context3(m_codec);
    // }

    //av_register_all();



    //     av_log_set_flags(AV_LOG_SKIP_REPEATED);
    //     av_log_set_callback(libffmpeg_log_callback);

    //avcodec_register_all();
    // AV_CODEC_ID H264是AV_CODEC_ID_H264, H265是AV_CODEC_ID_HEVC, 具体看ffmpeg源码中的宏定义
#if !ENABLE_HW

    // m_codec = avcodec_find_decoder(codecID);
    // m_codecCtx = avcodec_alloc_context3(m_codec);
#endif

#if ENABLE_HW
    AVIOContext* avio_ctx = NULL;
    uint8_t* buffer = NULL, *avio_ctx_buffer = NULL;
    size_t buffer_size, avio_ctx_buffer_size = 4096000;


    //1
    fmt_ctx = avformat_alloc_context();
    avio_ctx_buffer = (uint8_t*)av_malloc(avio_ctx_buffer_size);

    /* 为AVIOContext分配内存 */
    avio_ctx = avio_alloc_context(avio_ctx_buffer, avio_ctx_buffer_size,
                                  0, NULL, &read_packet, NULL, NULL);
    fmt_ctx->pb = avio_ctx;

    //2
    int ret = 0;
    ret = avformat_open_input(&fmt_ctx, NULL, NULL, NULL);


    ret = avformat_find_stream_info(fmt_ctx, NULL);

    for (int i = 0; i < fmt_ctx->nb_streams; i++)
    {
        AVStream* st = fmt_ctx->streams[i];

        if (st->codecpar->codec_id == AV_CODEC_ID_H264 && !video_st)
            video_st = st;
        else
            st->discard = AVDISCARD_ALL;
    }

    ret = av_hwdevice_ctx_create(&decode1.hw_device_ref, AV_HWDEVICE_TYPE_QSV,
                                 "auto", NULL, 0);
    if (ret < 0)
    {
        fprintf(stderr, "Cannot open the hardware device\n");
        // goto finish;
    }

    /* initialize the decoder */
    m_codec = avcodec_find_decoder_by_name("h264_qsv");
    if (!m_codec)
    {
        fprintf(stderr, "The QSV decoder is not present in libavcodec\n");
        // goto finish;
    }

    m_codecCtx = avcodec_alloc_context3(m_codec);
    if (!m_codecCtx)
    {
        ret = AVERROR(ENOMEM);
        // goto finish;
    }

    m_codecCtx->codec_id = AV_CODEC_ID_H264;
    if (video_st->codecpar->extradata_size)
    {
        m_codecCtx->extradata = (uint8_t*)av_mallocz(video_st->codecpar->extradata_size +
                                AV_INPUT_BUFFER_PADDING_SIZE);
        memcpy(m_codecCtx->extradata, video_st->codecpar->extradata,
               video_st->codecpar->extradata_size);
        m_codecCtx->extradata_size = video_st->codecpar->extradata_size;
    }


    m_codecCtx->opaque = &decode1;
    m_codecCtx->get_format = get_format;
    int avcodecopenRes = avcodec_open2(m_codecCtx, NULL, NULL);
    if (avcodecopenRes < 0)
    {
        if (m_codecCtx)
        {
            av_free(m_codecCtx);
            m_codecCtx = NULL;
            return -1;
        }
    }
#else
    if (ENCODING_H265 == p_encodingType || ENCODING_H264 == p_encodingType || ENCODING_MJPEG == p_encodingType)
    {
        AVCodecID codecID = AV_CODEC_ID_H264;// = ENCODING_H265 == p_encodingType ? AV_CODEC_ID_HEVC : AV_CODEC_ID_H264;
        if (ENCODING_H265 == p_encodingType)
            codecID = AV_CODEC_ID_HEVC;
        else if (ENCODING_MJPEG == p_encodingType)
        {
            codecID = AV_CODEC_ID_MJPEG;
            img_convert_ctx = sws_getContext(1600, 1200, AV_PIX_FMT_YUVJ422P,
                                             1600, 1200, AV_PIX_FMT_YUV420P,
                                             SWS_BILINEAR, NULL, NULL, NULL);
        }
        m_codec = avcodec_find_decoder(codecID);
        m_codecCtx = avcodec_alloc_context3(m_codec);
        int avcodecopenRes = avcodec_open2(m_codecCtx, NULL, NULL);
        if (avcodecopenRes < 0)
        {
            if (m_codecCtx)
            {
                av_free(m_codecCtx);
                m_codecCtx = NULL;
                return -1;
            }
        }
    }
    if (ENCODING_MJPEG == m_encodingType)
    {
        m_frameYUV1 = av_frame_alloc();

        m_frameYUV1->width = 1600;
        m_frameYUV1->height = 1200;
        m_frameYUV1->format = AV_PIX_FMT_YUV420P;
        av_image_fill_linesizes(m_frameYUV1->linesize, AV_PIX_FMT_YUV420P, m_frameYUV1->width);

        av_image_alloc(m_frameYUV1->data, m_frameYUV1->linesize,
                       1600, 1200, AV_PIX_FMT_YUV420P, 1);
    }

#endif

    m_frameYUV = av_frame_alloc();

    if (!m_frameYUV)
    {
        if (m_codecCtx)
        {
            avcodec_close(m_codecCtx);
            av_free(m_codecCtx);
            m_codecCtx = NULL;
        }
        return -1;
    }
#if ENABLE_HW
    m_frameHw = av_frame_alloc();
#endif
    return Srod::Error::SROD_ERR_SUCCESS;
}
//释放解码器
void SrodDecoder::uninitFfmpeg()
{
    if (m_codec && m_codecCtx)
    {
        m_codec->close(m_codecCtx);
        m_codec = NULL;
    }
    if (m_codecCtx)
    {
        avcodec_close(m_codecCtx);
        av_free(m_codecCtx);
    }
    if (m_frameYUV)
        av_free(m_frameYUV);
    if (m_frameYUV1)
        av_free(m_frameYUV1);
    //if (img_convert_ctx)
    // sws_freeContext(img_convert_ctx);
    m_frameYUV = nullptr;
    m_frameYUV1 = nullptr;
    m_codec = nullptr;
    m_codecCtx = nullptr;
    m_encodingType = ENCODING_UNKNOWN;
}
struct SwsContext* img_convert_ctx1 = sws_getContext(1920, 1080, AV_PIX_FMT_YUVJ420P,
                                      1920, 1080, AV_PIX_FMT_NV12,
                                      SWS_BILINEAR, NULL, NULL, NULL);
int SrodDecoder::test(AVFrame* src, AVFrame* dst)
{
    //av_image_fill_linesizes(dst->linesize, AV_PIX_FMT_NV12, dst->width);

    //av_image_alloc(dst->data, dst->linesize,
    //1920, 1080, AV_PIX_FMT_NV12, 1);
    //av_image_fill_arrays(dst->data, dst->linesize, dst->format, AV_PIX_FMT_NV12, src->width, src->height, 1);
    // av_image_alloc(dst->data, dst->linesize, 1920, 1080, AV_PIX_FMT_NV12, 32);
    // dst->format = AV_PIX_FMT_NV12;
    dst->width = 1920;
    dst->height = 1080;
    dst->format = AV_PIX_FMT_NV12;
    //dst->width = src->width;
    // dst->height = src->height;
    //  av_frame_get_buffer(dst, 32); // 为输出帧分配缓冲区
    //  SwsContext* img_convert_ctx1 = sws_getContext(1920, 1080, AV_PIX_FMT_NV12,
    //  1920, 1080, AV_PIX_FMT_YUV420P,
    //SWS_BILINEAR, NULL, NULL, NULL);


    int ret = sws_scale(img_convert_ctx1, src->data, src->linesize, 0, 1080, dst->data, dst->linesize);
    //sws_freeContext(img_convert_ctx1);
    return ret;

}

int SrodDecoder::ffmpegDecode(unsigned char* avpkt_data, int avpkt_size)
{
#if ENABLE_HW
    AVPacket* avpkt = av_packet_alloc();
    int ret = av_read_frame(fmt_ctx, avpkt);
    if (ret < 0)
        return Srod::Error::SROD_ERR_SUCCESS;
    if (avpkt->stream_index != video_st->index)
        return Srod::Error::SROD_ERR_SUCCESS;
    //     char AvccBuffer[204800];
    //     avpkt.size = AnnexbToMp4((char*)avpkt_data, AvccBuffer, avpkt_size);
    //fv
    //     avpkt.data = (uint8_t*)AvccBuffer;
#else
    AVPacket avpkt;
    memset(&avpkt, 0, sizeof(AVPacket));
    //avpkt.data = avpkt_data + 58;
    //avpkt.size = avpkt_size - 58;
    avpkt.data = avpkt_data;
    avpkt.size = avpkt_size;
#endif

    // m_codecCtx->width = 1920;
    // m_codecCtx->height = 1080;
#if ENABLE_HW
    int nRet = avcodec_send_packet(m_codecCtx, avpkt);
#else
    int nRet = avcodec_send_packet(m_codecCtx, &avpkt);
#endif

    if (nRet != 0)
    {
        char szErr[AV_ERROR_MAX_STRING_SIZE] = { 0 };
        av_make_error_string(szErr, AV_ERROR_MAX_STRING_SIZE, nRet);
        return nRet;
    }
#if ENABLE_HW
    nRet = avcodec_receive_frame(m_codecCtx, m_frameHw);
    if (nRet == AVERROR(EAGAIN) || nRet == AVERROR_EOF)
        return Srod::Error::SROD_ERR_SUCCESS;
#else
    nRet = avcodec_receive_frame(m_codecCtx, m_frameYUV);
#endif

#if ENABLE_HW
    /* retrieve data from GPU to CPU */
    int nRet1 = av_hwframe_transfer_data(m_frameYUV, m_frameHw, 0);

    if (nRet1 < 0)
    {
        char szErr[AV_ERROR_MAX_STRING_SIZE] = { 0 };
        av_make_error_string(szErr, AV_ERROR_MAX_STRING_SIZE, nRet1);
        //MediaInfo("%s %u/%u av_hwframe_transfer_data:%d %s\n", __FUNCTION__, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, nRet, szErr);
        return nRet1;
    }
#endif
    //m_frameYUV->format = static_cast<AVPixelFormat>(AV_PIX_FMT_YUV420P);
    //int aa = AVPixelFormat(m_frameYUV->format);
    if (nRet != 0)
    {
        char szErr[AV_ERROR_MAX_STRING_SIZE] = { 0 };
        av_make_error_string(szErr, AV_ERROR_MAX_STRING_SIZE, nRet);
        return nRet;
    }
    //m_frameYUV1 = m_frameYUV;
    if (ENCODING_MJPEG == m_encodingType)
        YUYV422_TO_YUV420P(m_frameYUV, m_frameYUV1);
#if ENABLE_HW
    av_packet_unref(avpkt);
#else
    // av_packet_unref(&avpkt);
#endif

    return Srod::Error::SROD_ERR_SUCCESS;
}
