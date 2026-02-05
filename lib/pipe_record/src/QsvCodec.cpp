#include "QsvCodec.h"
#include "BaseLogger.h"
#include "RecordXML.h"

using namespace std;

#define H264_CODEC "h264_qsv"
#define HEVC_CODEC "hevc_qsv"
#define DEFAULT_VIDEO_WIDTH 1920
#define DEFAULT_VIDEO_HEIGHT 1080
#define ENM_CODERC_TYPE_H264_QSV 1
#define ENM_CODERC_TYPE_HEVC_QSV 2

QsvCodec::QsvCodec()
{
    avformat_context = nullptr;
    pCodec_context = nullptr;
    m_AVCodec = nullptr;
    pAVStream = nullptr;
    av_packet = nullptr;
    av_frame = nullptr;
    pSwsFrame = nullptr;
    pSwsContext = nullptr;
    uint8_t* out_buffer = NULL;
    uint8_t* Swout_buffer = NULL;
    frame_index = 0;
    m_nYsize = 0;
    m_nInWidth = 0;
    m_nInHeight = 0;
    m_nframecnt = 0;
    m_nFramerate = 0;
    m_nGopSize = 25;
    m_nQmin = 0;
    m_nQmax = 35;
    memcpy(m_szQuality, "38", 3);
    m_nPTSBase = 0;
    m_nCurrPTS = 0;
}

QsvCodec::~QsvCodec()
{

}

int QsvCodec::InitSwsContext(struct SwsContext** pSwsContext, SwsScaleContext* swsScaleContext)
{
    *pSwsContext = sws_getContext(swsScaleContext->srcWidth, swsScaleContext->srcHeight, swsScaleContext->iformat,
                                  swsScaleContext->dstWidth, swsScaleContext->dstHeight, swsScaleContext->oformat,
                                  SWS_POINT, NULL, NULL, NULL);
    if (pSwsContext == NULL)
        return 0;
    return 1;
}

int QsvCodec::InitQsvCodec(AVFrame* frameYUV, const char* outfilename, int framerate, int codectype)
{
    if (nullptr != avformat_context)
        return -1;
    int ret = 0;
    char* CodecType = NULL;
    if (ENM_CODERC_TYPE_HEVC_QSV == codectype)
        CodecType = HEVC_CODEC;
    else
        CodecType = H264_CODEC;
    m_nInWidth = frameYUV->width;
    m_nInHeight = frameYUV->height;
    DecodeContext decode = { NULL };
    ReadEncodecConfig();
    m_nFramerate = framerate;
    CheckConfig();

    ret = avformat_alloc_output_context2(&avformat_context, nullptr, nullptr, outfilename);
    if (0 > ret)
    {
        LogFileDebug("record.log", "avformat_alloc_output_context2 failed ret: %d\n", ret);
        return -1;
    }
    ret = avio_open(&avformat_context->pb, outfilename, AVIO_FLAG_WRITE);
    if (0 > ret)
    {
        LogFileDebug("record.log", "avio_open failed ret: %d\n", ret);
        goto INITERROR;
    }
    pAVStream = avformat_new_stream(avformat_context, 0);
    if (pAVStream == NULL)
    {
        LogFileDebug("record.log", "avformat_new_stream failed\n");
        goto INITERROR;
    }

    avformat_context->streams[0]->time_base = { 1, 90000 };

    ret = av_hwdevice_ctx_create(&decode.hw_device_ref, AV_HWDEVICE_TYPE_QSV, "auto", NULL, 0);
    if (0 > ret)
    {
        LogFileDebug("record.log", "Cannot open the hardware device ret: %d\n", ret);
        goto INITERROR;
    }
    m_AVCodec = avcodec_find_encoder_by_name(CodecType);
    if (!m_AVCodec)
    {
        LogFileDebug("record.log", "The QSV decoder is not present in libavcodec\n");
        goto INITERROR;
    }
    pCodec_context = avcodec_alloc_context3(m_AVCodec);
    if (!pCodec_context)
    {
        ret = AVERROR(ENOMEM);
        LogFileDebug("record.log", "avcodec_alloc_context3 failed : %d\n", ret);
        goto INITERROR;
    }
    AVDictionary* param = 0;
    pCodec_context->codec_id = m_AVCodec->id;                        //avformat_context->oformat->video_codec;
    pCodec_context->codec_type = AVMEDIA_TYPE_VIDEO;
    pCodec_context->pix_fmt = *(m_AVCodec->pix_fmts);
    pCodec_context->width = DEFAULT_VIDEO_WIDTH;
    pCodec_context->height = DEFAULT_VIDEO_HEIGHT;
    pCodec_context->time_base.num = 1;
    pCodec_context->time_base.den = m_nFramerate;
    pCodec_context->gop_size = m_nGopSize;
    pCodec_context->has_b_frames = 0;
    pCodec_context->max_b_frames = 0;
    pCodec_context->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
    pCodec_context->opaque = &decode;
    av_opt_set(pCodec_context->priv_data, "async_depth", "1", 0);
    //av_opt_set(pCodec_context->priv_data, "max_dec_frame_buffering", "1", 0);
    //av_opt_set(pCodec_context->priv_data, "bitrate_limit", "0", 0);
    //pCodec_context->sample_aspect_ratio.num = 4;           /*4:3*/
    //pCodec_context->sample_aspect_ratio.den = 3;
    av_opt_set(pCodec_context->priv_data, "look_ahead", "0", 0);
    if (ENM_CODERC_TYPE_HEVC_QSV == codectype)
    {
        av_dict_set(&param, "global_quality", m_szQuality, 0);
        //av_dict_set(&param, "x265-params", "qp=4", 0);
    }
    else
    {
        pCodec_context->qmin = m_nQmin;
        pCodec_context->qmax = m_nQmax;
    }
    LogFileDebug("record.log", "codecname£º%s, codec_id: %d, pix_fmt: %d\n", m_AVCodec->name, pCodec_context->codec_id, pCodec_context->pix_fmt);
    if (avcodec_open2(pCodec_context, m_AVCodec, &param) < 0)
    {
        LogFileDebug("record.log", "avcodec_open2 ret: %d\n", ret);
        goto INITERROR;
    }
    avcodec_parameters_from_context(avformat_context->streams[0]->codecpar, pCodec_context);
    av_dump_format(avformat_context, 0, outfilename, 1);
    int flag = avformat_write_header(avformat_context, NULL);

    int buffer_size = av_image_get_buffer_size(AV_PIX_FMT_YUV420P, m_nInWidth, m_nInHeight, 1);
    int Swbuff_size = av_image_get_buffer_size(AV_PIX_FMT_NV12, DEFAULT_VIDEO_WIDTH, DEFAULT_VIDEO_HEIGHT, 1);
    m_nYsize = pCodec_context->width * pCodec_context->height;
    out_buffer = (uint8_t*)av_malloc(buffer_size);
    Swout_buffer = (uint8_t*)av_malloc(Swbuff_size);

    av_frame = av_frame_alloc();
    /*av_frame->format = AV_PIX_FMT_YUV420P;
    av_frame->width = pCodec_context->width;
    av_frame->height = pCodec_context->height;
    av_image_fill_arrays(av_frame->data, av_frame->linesize, out_buffer, AV_PIX_FMT_YUV420P, m_nInWidth, m_nInHeight, 1);*/
    memcpy(av_frame, frameYUV, sizeof(AVFrame));

    pSwsFrame = av_frame_alloc();
    pSwsFrame->format = AV_PIX_FMT_NV12;
    pSwsFrame->width = DEFAULT_VIDEO_WIDTH;
    pSwsFrame->height = DEFAULT_VIDEO_HEIGHT;
    av_image_fill_arrays(pSwsFrame->data, pSwsFrame->linesize, Swout_buffer, AV_PIX_FMT_NV12, DEFAULT_VIDEO_WIDTH, DEFAULT_VIDEO_HEIGHT, 1);

    av_packet = (AVPacket*)av_malloc(sizeof(AVPacket));;
    av_init_packet(av_packet);
    if (nullptr == av_packet)
    {
        LogFileDebug("record.log", "av_init_packet failed\n");
        goto INITERROR;
    }
    int result = 0;
    SwsScaleContext pSwScaleCtx;
    pSwScaleCtx.srcWidth = m_nInWidth;
    pSwScaleCtx.srcHeight = m_nInHeight;
    pSwScaleCtx.dstWidth = DEFAULT_VIDEO_WIDTH;
    pSwScaleCtx.dstHeight = DEFAULT_VIDEO_HEIGHT;
    pSwScaleCtx.oformat = AV_PIX_FMT_NV12;
    pSwScaleCtx.iformat = AV_PIX_FMT_YUV420P;
    ret = InitSwsContext(&pSwsContext, &pSwScaleCtx);
    if (0 == ret)
    {
        LogFileDebug("record.log", "init swcontext failed\n");
        goto INITERROR;
    }
    return 0;
INITERROR:
    if (nullptr != pCodec_context)
        avcodec_close(pCodec_context);
    if (nullptr != av_frame)
        av_free(av_frame);
    if (nullptr != pSwsFrame)
        av_free(pSwsFrame);
    if (NULL != out_buffer)
        av_free(out_buffer);
    if (NULL != Swout_buffer)
        av_free(Swout_buffer);
    if (nullptr != av_packet)
        av_packet_free(&av_packet);
    if (nullptr != avformat_context)
    {
        avio_close(avformat_context->pb);
        avformat_free_context(avformat_context);
    }
    if (nullptr != pSwsContext)
        sws_freeContext(pSwsContext);
    return -1;
}

int QsvCodec::ChangeFramerate(int num)
{
    if (NULL == pCodec_context || NULL == avformat_context || num == m_nFramerate)
        return 0;

    LogFileDebug("record.log", "ChangeFramerate current frame rate: %d m_nFramerate: %d\n", num, m_nFramerate);
    AVRational r = { 1, num };
    pCodec_context->time_base = r;
    if (avcodec_open2(pCodec_context, m_AVCodec, 0) < 0)
    {
        LogFileDebug("record.log", "ChangeFramerate 201 avcodec_open2 ERR\n");
        return -1;
    }
    avcodec_parameters_from_context(avformat_context->streams[0]->codecpar, pCodec_context);
    frame_index = 1;
    m_nPTSBase = m_nCurrPTS;
    m_nFramerate = num;
    return 0;
}

int QsvCodec::EnecodeData(const char* yuvbuff)
{
    if (NULL == pCodec_context)
        return -1;
    av_frame->data[0] = (uint8_t*)yuvbuff;
    av_frame->data[1] = (uint8_t*)yuvbuff + m_nYsize;
    av_frame->data[2] = (uint8_t*)yuvbuff + m_nYsize * 5 / 4;
    av_frame->pts = m_nframecnt;
    m_nframecnt++;

    av_packet->data = NULL;
    av_packet->size = 0;

    sws_scale(pSwsContext, (const uint8_t* const*)av_frame->data, av_frame->linesize, 0, pCodec_context->height, (uint8_t* const*)pSwsFrame->data, pSwsFrame->linesize);
    avcodec_send_frame(pCodec_context, pSwsFrame);
    int result = avcodec_receive_packet(pCodec_context, av_packet);
    if (result == 0)
    {
        av_packet->pts = m_nPTSBase + av_rescale_q(frame_index, pCodec_context->time_base, avformat_context->streams[0]->time_base);  //current_frame_index * 3600;
        av_packet->dts = av_packet->pts;
        m_nCurrPTS = av_packet->pts;
        av_packet->duration = av_rescale_q(av_packet->duration, pCodec_context->time_base, avformat_context->streams[0]->time_base);
        av_packet->stream_index = pAVStream->index;
        result = av_interleaved_write_frame(avformat_context, av_packet);
        av_packet_unref(av_packet);
        frame_index++;
        return 0;
    }
    else
    {
        LogFileDebug("record.log", "encode failed result: %d\n", result);
        av_packet_unref(av_packet);
        return -1;
    }
}

int QsvCodec::flush_encoder(AVFormatContext* fmt_ctx, AVCodecContext* codec_ctx, unsigned int stream_index)
{
    int ret;
    int got_frame;
    AVPacket enc_pkt;
    if (!(codec_ctx->codec->capabilities & AV_CODEC_CAP_DELAY))
        return 0;
    while (1)
    {
        enc_pkt.data = NULL;
        enc_pkt.size = 0;
        av_init_packet(&enc_pkt);
        ret = avcodec_receive_packet(pCodec_context, &enc_pkt);
        if (ret < 0 || enc_pkt.size <= 0)
            break;
        enc_pkt.pts = av_rescale_q(frame_index, pCodec_context->time_base, avformat_context->streams[0]->time_base);
        enc_pkt.dts = enc_pkt.pts;
        enc_pkt.duration = av_rescale_q(enc_pkt.duration, pCodec_context->time_base, avformat_context->streams[0]->time_base);
        enc_pkt.stream_index = pAVStream->index;
        //LogFileDebug("record.log", "Flush Encoder: Succeed to encode 1 frame!\tsize : % 5d\n", enc_pkt.size);
        ret = av_write_frame(fmt_ctx, &enc_pkt);
        frame_index++;
    }
    return ret;
}

int QsvCodec::CloseQsvCodec()
{
    //flush_encoder(avformat_context, pCodec_context, 0);
    av_write_trailer(avformat_context);

    frame_index = 0;
    m_nframecnt = 0;
    m_nPTSBase = 0;
    m_nCurrPTS = 0;
    avcodec_close(pCodec_context);
    av_free(av_frame);
    av_free(pSwsFrame);
    av_free(out_buffer);
    av_free(Swout_buffer);
    av_packet_free(&av_packet);
    avio_close(avformat_context->pb);
    avformat_free_context(avformat_context);
    sws_freeContext(pSwsContext);

    return 0;
}

int QsvCodec::ReadEncodecConfig()
{
    RecordXML m_RecordCfg;
    ushort quality;
    m_RecordCfg.LoadFile("./RecordConfig.xml");
    m_RecordCfg.GetGopSzie(m_nGopSize);
    //m_RecordCfg.GetFrameRate(m_nFramerate);
    m_RecordCfg.GetQMinQMax(m_nQmin, m_nQmax);
    m_RecordCfg.GetQuality(quality);
    itoa(quality, m_szQuality, 10);
    //printf(" gop: %d rate: %d qmin: %d qmax: %d m_szQuality: %s\n", m_nGopSize, m_nFramerate, m_nQmin, m_nQmax, m_szQuality);
    return 0;
}

int QsvCodec::CheckConfig()
{
    if (0 > m_nGopSize || 250 < m_nGopSize)
    {
        LogFileDebug("record.log", "error input gopsize!  m_nGopSize: %d\n", m_nGopSize);
        m_nGopSize = 25;
    }
    if (10 > m_nFramerate || 30 < m_nFramerate)
    {
        LogFileDebug("record.log", "error input framerate!  m_nGopSize: %d\n", m_nFramerate);
        m_nFramerate = 25;
    }
    if (0 > m_nQmin || 50 < m_nQmin)
    {
        LogFileDebug("record.log", "error input framerate!  m_nQmin: %d\n", m_nQmin);
        m_nQmin = 0;
    }
    if (1 > m_nQmax || 51 < m_nQmax)
    {
        LogFileDebug("record.log", "error input framerate!  m_nQmax: %d\n", m_nQmax);
        m_nQmax = 35;
    }
    if (2 > atoi(m_szQuality) || 51 < atoi(m_szQuality))
    {
        LogFileDebug("record.log", "error input framerate!  m_szQuality: %s\n", m_szQuality);
        memcpy(m_szQuality, "38", 3);
    }
    return 0;
}