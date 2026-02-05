#include "FFmpeg2Mp4.h"
#include "TcUnsTime.h"
#include "USRError.h"
extern "C" {
#include "libavformat/avformat.h"
    //#include "libavfilter/avfilter.h"
#include "libavutil/opt.h"
#include "libavutil/imgutils.h"
#include "libavutil/error.h"
#include "libavutil/hwcontext.h"
#include "libavfilter/avfilter.h"
#include "libavutil/opt.h"
}
#include "UnsOutputDebug.h"

/**
* Place global headers in extradata instead of every keyframe.
*将全局头部信息放在extradata指针中，而不是每一个关键帧中
*/
#define AV_CODEC_FLAG_GLOBAL_HEADER   (1 << 22)
#define CODEC_FLAG_GLOBAL_HEADER AV_CODEC_FLAG_GLOBAL_HEADER
#define AVFMT_RAWPICTURE 0x0020

#define ENM_ENCODER_TYPE_H264 1
#define ENM_ENCODER_TYPE_H265 2

FFmpeg2Mp4::FFmpeg2Mp4(void)
    : m_ofmt(NULL)
    , m_ofmt_ctx(NULL)
    , m_audioindex_out(-1)
    , m_videoindex_out(-1)
    , m_frame_index_v(0)
    , m_frame_index_a(0)
    , m_got_frame(0)
    , m_frame_buf(NULL)
    , m_waitkey(1)
    , m_nEncodeType(0)
    , m_nFrameHeight(0)
    , m_nFrameWidth(0)
    , m_initOK(false)
    , m_nTcount(0)
    , m_totaltimediff(0)
{
    UNS_ZERO(m_Backupfilename);
}

FFmpeg2Mp4::~FFmpeg2Mp4(void)
{
    if (m_outs[0])
    {
        for (int i = 0; i <= 1; i++)
            av_free(m_outs[i]);
    }
    m_outs[0] = NULL;
    /* close output */
    if (m_ofmt_ctx && !(m_ofmt->flags & AVFMT_NOFILE))
        avio_close(m_ofmt_ctx->pb);
    avformat_free_context(m_ofmt_ctx);
    m_ofmt_ctx = NULL;
}

bool FFmpeg2Mp4::isIdrFrame2(uint8_t* buf, int len)
{
    switch (buf[0] & 0x1f)
    {
    case 7: // SPS
        return true;
    case 8: // PPS
        return true;
    case 5: // IDR
        return true;
    case 1:
        return false;

    default:
        return false;
        break;
    }
    return false;
}

bool FFmpeg2Mp4::isIdrFrameH265(uint8_t* buf)
{
    switch ((buf[0] & 0x7E) >> 1)
    {
    case 33: // SPS
        return true;
    case 34: // PPS
        return true;
    case 19: // IDR
        return true;
    case 1:
        return false;

    default:
        return false;
        break;
    }
    return false;
}

bool FFmpeg2Mp4::isIdrFrame1(uint8_t* buf, int size)
{
    //主要是解析idr前面的sps pps

    int last = 0;
    for (int i = 2; i <= size; ++i)
    {
        if (i == size)
        {
            if (last)
            {
                bool ret = isIdrFrame2(buf + last, i - last);
                if (ret)
                    return true;
            }
        }
        else if (buf[i - 2] == 0x00 && buf[i - 1] == 0x00 && buf[i] == 0x01)
        {
            if (last)
            {
                int size = i - last - 3;
                if (buf[i - 3])
                    ++size;
                bool ret = isIdrFrame2(buf + last, size);
                if (ret)
                    return true;
            }
            last = i + 1;
        }
    }
    return false;
}

bool FFmpeg2Mp4::isIdrFrameH265_1(uint8_t* buf, int size)
{
    //主要是解析idr前面的sps pps

    for (int i = 2; i <= size; ++i)
    {
        if (buf[i - 2] == 0x00 && buf[i - 1] == 0x00 && buf[i] == 0x01)
        {
            bool ret = isIdrFrameH265(buf + i + 1);
            if (ret)
                return true;
        }
    }
    return false;
}

/* Add an output stream */
int FFmpeg2Mp4::add_stream(AVCodec** codec, enum AVCodecID codec_id)
{
    switch ((*codec)->type)
    {
    case AVMEDIA_TYPE_AUDIO:
        m_pACodecCtx->sample_fmt = (*codec)->sample_fmts ? (*codec)->sample_fmts[0] : AV_SAMPLE_FMT_FLTP;
        m_pACodecCtx->bit_rate = 64000;
        m_pACodecCtx->sample_rate = 8000;
        m_pACodecCtx->channels = 2;
        m_pACodecCtx->codec_id = codec_id;
        m_pACodecCtx->codec_type = AVMEDIA_TYPE_AUDIO;
        m_pACodecCtx->channel_layout = AV_CH_LAYOUT_STEREO;
        m_pACodecCtx->profile = FF_PROFILE_AAC_MAIN;
        m_pACodecCtx->strict_std_compliance = FF_COMPLIANCE_EXPERIMENTAL;

        break;
    case AVMEDIA_TYPE_VIDEO:
        if (ENM_ENCODER_TYPE_H264 == m_nEncodeType)
            m_pVCodecCtx->codec_id = AV_CODEC_ID_H264;
        else
            m_pVCodecCtx->codec_id = AV_CODEC_ID_HEVC;
        m_pVCodecCtx->bit_rate = 0;
        m_pVCodecCtx->width = m_nFrameWidth;
        m_pVCodecCtx->height = m_nFrameHeight;
        m_pVCodecCtx->time_base.den = m_nFrameRate;
        m_pVCodecCtx->time_base.num = 1;
        m_pVCodecCtx->gop_size = 1;
        m_pVCodecCtx->pix_fmt = AV_PIX_FMT_YUV420P;
        if (m_pVCodecCtx->codec_id == AV_CODEC_ID_MPEG2VIDEO)
            m_pVCodecCtx->max_b_frames = 2;
        if (m_pVCodecCtx->codec_id == AV_CODEC_ID_MPEG1VIDEO)
            m_pVCodecCtx->mb_decision = 2;

        break;
    default:
        break;
    }
    return USR_SUCCESS;
}

void FFmpeg2Mp4::SetBackupFile(const char* backupfile)
{

    if (NULL == backupfile)
        return;
    memset(m_Backupfilename, '\0', MAX_FILE_PATH_LEN);
    strncpy(m_Backupfilename, backupfile, strlen(backupfile));
}

int FFmpeg2Mp4::InitBackup(const TsMediaFrame mediaFrame, int framerate)
{
    if (m_initOK || framerate <= 0)
        return 0;
    m_initOK = true;
    m_nCurrPTS = 0;
    m_nPTSBase = 0;
    m_waitkey = 1;
    int nRet;
    AVCodec* audio_codec;
    m_nFrameWidth = mediaFrame.tsMediaFrameHead.nImageWidth;
    m_nFrameHeight = mediaFrame.tsMediaFrameHead.nImageHeight;
    m_nEncodeType = mediaFrame.tsMediaFrameHead.nEncoderType;
    m_nFrameRate = framerate;

    av_register_all();
    avformat_alloc_output_context2(&m_ofmt_ctx, NULL, NULL, m_Backupfilename);
    if (!m_ofmt_ctx)
    {
        unsOutputDebug("%s %d Could not deduce output format from file extension: using MPEG.\n", __FUNCTION__, __LINE__);
        avformat_alloc_output_context2(&m_ofmt_ctx, NULL, "mpeg", m_Backupfilename);
    }
    if (!m_ofmt_ctx)
        return 1;

    m_ofmt = m_ofmt_ctx->oformat;
    if (!(m_ofmt->flags & AVFMT_NOFILE))
    {
        if (avio_open(&m_ofmt_ctx->pb, m_Backupfilename, AVIO_FLAG_WRITE) < 0)
        {
            unsOutputDebug("%s %d Could not open output file '%s'\n", __FUNCTION__, __LINE__, m_Backupfilename);
            return -1;
        }
    }

    if (ENM_ENCODER_TYPE_H265 == m_nEncodeType)
        m_ofmt->video_codec = AV_CODEC_ID_HEVC;
    else if (ENM_ENCODER_TYPE_H264 == m_nEncodeType)
        m_ofmt->video_codec = AV_CODEC_ID_H264;

    m_video_codec = avcodec_find_encoder(m_ofmt->video_codec);
    if (NULL == m_video_codec)
    {
        unsOutputDebug("%s %d video avcodec_find_encoder fail m_ofmt->video_codec: %d\n", __FUNCTION__, __LINE__, m_ofmt->video_codec);
        avformat_free_context(m_ofmt_ctx);
        return -1;
    }

    AVStream* pVideoSt = avformat_new_stream(m_ofmt_ctx, 0);
    if (NULL == pVideoSt)
    {
        unsOutputDebug("%s %d vidoe avformat_new_stream fail \n", __FUNCTION__, __LINE__);
        avformat_free_context(m_ofmt_ctx);
        return -1;
    }

    pVideoSt->id = m_ofmt_ctx->nb_streams - 1;
    m_pVCodecCtx = avcodec_alloc_context3(m_video_codec);
    if (NULL == m_pVCodecCtx)
    {
        unsOutputDebug("%s %d avcodec_alloc_context3 fail \n", __FUNCTION__, __LINE__);
        avformat_free_context(m_ofmt_ctx);
        return -1;
    }

    add_stream(&m_video_codec, m_ofmt->video_codec);
    m_videoindex_out = pVideoSt->index;
    if (m_ofmt_ctx->oformat->flags & AVFMT_GLOBALHEADER)
        m_pVCodecCtx->flags |= CODEC_FLAG_GLOBAL_HEADER;

    nRet = avcodec_open2(m_pVCodecCtx, m_video_codec, NULL);
    if (0 > nRet)
    {
        unsOutputDebug("%s %d video avcodec_open2 fail \n", __FUNCTION__, __LINE__);
        avformat_free_context(m_ofmt_ctx);
        return -1;
    }
    avcodec_parameters_from_context(m_ofmt_ctx->streams[0]->codecpar, m_pVCodecCtx);
#ifdef AUDIO
    m_audio_codec = avcodec_find_encoder(m_ofmt->audio_codec);
    if (NULL == m_audio_codec)
    {
        unsOutputDebug("%s %d audio avcodec_find_encoder fail \n", __FUNCTION__, __LINE__);
        avformat_free_context(m_ofmt_ctx);
        return -1;
    }

    AVStream* pAudioSt = avformat_new_stream(m_ofmt_ctx, 0);
    if (NULL == pAudioSt)
    {
        unsOutputDebug("%s %d audio avformat_new_stream fail \n", __FUNCTION__, __LINE__);
        avformat_free_context(m_ofmt_ctx);
        return -1;
    }

    pAudioSt->id = m_ofmt_ctx->nb_streams - 1;
    add_stream(&m_audio_codec, m_ofmt->audio_codec);
    m_pACodecCtx = pAudioSt->codec;
    m_audioindex_out = pAudioSt->index;
    m_outs[0] = (uint8_t*)av_malloc(4096); //len 为4096
    m_outs[1] = (uint8_t*)av_malloc(4096);
    m_swr = swr_alloc();
    av_opt_set_int(m_swr, "in_channel_layout", AV_CH_LAYOUT_MONO, 0);
    av_opt_set_int(m_swr, "out_channel_layout", AV_CH_LAYOUT_STEREO, 0);
    av_opt_set_int(m_swr, "in_sample_rate", 8000, 0);
    av_opt_set_int(m_swr, "out_sample_rate", 8000, 0);
    av_opt_set_sample_fmt(m_swr, "in_sample_fmt", AV_SAMPLE_FMT_S16, 0);
    av_opt_set_sample_fmt(m_swr, "out_sample_fmt", AV_SAMPLE_FMT_FLTP, 0);
    swr_init(m_swr);

    m_pFrame = av_frame_alloc();
    m_pFrame->nb_samples = m_pACodecCtx->frame_size;
    m_pFrame->format = audio_codec->sample_fmts[0];

    m_nAFramesize = av_samples_get_buffer_size(NULL, m_pACodecCtx->channels, m_pACodecCtx->frame_size, m_pACodecCtx->sample_fmt, 1);
    m_nAFramesize /= 4;
    avcodec_fill_audio_frame(m_pFrame, m_pACodecCtx->channels, m_pACodecCtx->sample_fmt, (const uint8_t*)m_frame_buf, m_nAFramesize, 1);
#endif // AUDIO

    av_dump_format(m_ofmt_ctx, 0, m_Backupfilename, 1);

    //Write file header
    int header_ret = avformat_write_header(m_ofmt_ctx, NULL);
    if (header_ret < 0)
    {
        unsOutputDebug("Error occurred when opening output file:%d\n", header_ret);
        StopBackup();
        return -1;
    }
    unsOutputDebug("%s %d create mp4 file success\n", __FUNCTION__, __LINE__);



    m_in_stream_time_base.den = 1; //1200000
    m_in_stream_time_base.num = 90000;

    av_init_packet(&m_pkt);
    return 0;
}

int FFmpeg2Mp4::WriteBackupData(void* data, int len, unsigned short frametype)
{
    if (!m_ofmt_ctx)
        return -1;

    int stream_index = m_videoindex_out;

    //int isI = 0;
    //isI = isIdrFrame1((uint8_t*)data, len);
    //pkt.flags |= isI ? AV_PKT_FLAG_KEY : 0;
    m_pkt.stream_index = stream_index;
    m_pkt.data = (uint8_t*)data;
    m_pkt.size = len;

    if (m_waitkey)
    {
        //if (0 == (pkt.flags & AV_PKT_FLAG_KEY))
        if (ENM_FRAME_TYPE_I != frametype)
        {
            unsOutputDebug("%s key frame does not exist\n", __FUNCTION__);
            return -1;
        }
        else
            m_waitkey = 0;
    }

    /*if (m_pkt.pts == AV_NOPTS_VALUE)
    {
        int64_t calc_duration = (double)AV_TIME_BASE / av_q2d(m_i_frame_rate);
        m_pkt.pts = m_nPTSBase + (double)(m_frame_index_v * calc_duration) / (double)(av_q2d(m_in_stream_time_base) * AV_TIME_BASE);
        m_pkt.dts = m_pkt.pts;
        m_pkt.duration = (double)calc_duration / (double)(av_q2d(m_in_stream_time_base) * AV_TIME_BASE);
        m_nCurrPTS = m_pkt.pts;
        m_frame_index_v++;
    }*/

    //Convert PTS / DTS
    /*m_pkt.pts = av_rescale_q_rnd(m_pkt.pts, m_in_stream_time_base, m_ofmt_ctx->streams[stream_index]->time_base, (AVRounding)(AV_ROUND_NEAR_INF | AV_ROUND_PASS_MINMAX));
    m_pkt.dts = m_pkt.pts;
    m_pkt.duration = av_rescale_q(m_pkt.duration, m_in_stream_time_base, m_ofmt_ctx->streams[stream_index]->time_base);*/
    m_pkt.pts = m_nPTSBase + av_rescale_q(m_frame_index_v, m_pVCodecCtx->time_base, m_ofmt_ctx->streams[0]->time_base);
    m_pkt.dts = m_pkt.pts;
    m_nCurrPTS = m_pkt.pts;
    m_pkt.duration = av_rescale_q(m_pkt.duration, m_pVCodecCtx->time_base, m_ofmt_ctx->streams[0]->time_base);
    m_pkt.pos = -1;
    m_pkt.stream_index = stream_index;
    m_frame_index_v++;
    int nRet = av_interleaved_write_frame(m_ofmt_ctx, &m_pkt);
    if (nRet < 0)
    {
        unsOutputDebug("%s %d Error muxing packet nRet: %d\n", __FUNCTION__, __LINE__, nRet);
        return -1;
    }

    av_free_packet(&m_pkt);
    return 0;
}

int FFmpeg2Mp4::WriteBackupAdata(void* data, int len)
{
    if (!m_ofmt_ctx)
        return -1;
    int stream_index = m_audioindex_out;
    AVStream* out_stream;
    AVPacket pkt;

    //Get an AVPacket

    out_stream = m_ofmt_ctx->streams[stream_index];

    PcmPacket2AacPacket(data, len, &pkt, m_nAFramesize);
    pkt.pos = -1;
    pkt.stream_index = stream_index;

    //unsOutputDebug("Write 1 Packet. audio size:%5d\t pts:%lld, stream_index: %d\n", pkt.size, pkt.pts, pkt.stream_index);

    if (av_interleaved_write_frame(m_ofmt_ctx, &pkt) < 0)
    {
        unsOutputDebug("Error muxing packet\n");
        return -1;
    }
    av_free_packet(&pkt);

    return 0;
}

int FFmpeg2Mp4::PcmPacket2AacPacket(void* data, int llen, AVPacket* ppacket, int size)
{
    int ret;
    av_new_packet(ppacket, size);
    int count = swr_convert(m_swr, m_outs, 1024, (const uint8_t**)&data, 1024);
    m_pFrame->data[0] = (uint8_t*)m_outs[0];//audioFrame 是VFrame
    m_pFrame->data[1] = (uint8_t*)m_outs[1];

    //pFrame->data[0] = frame_buf;  //PCM Data
    m_pFrame->pts = m_frame_index_a * 1024;

    m_got_frame = 0;
    m_frame_index_a++;
    //Encode
    ret = avcodec_encode_audio2(m_pACodecCtx, ppacket, m_pFrame, &m_got_frame);
    if (ret < 0)
    {
        unsOutputDebug("%s, %d Failed to encode!\n", __FUNCTION__, __LINE__);
        return -1;
    }
    memset(m_outs[0], '\0', 4096);
    memset(m_outs[1], '\0', 4096);
    return 0;
}

int FFmpeg2Mp4::StopBackup()
{
    //Write file trailer
    if (m_ofmt_ctx)
        av_write_trailer(m_ofmt_ctx);
    if (m_outs[0])
    {
        for (int i = 0; i <= 1; i++)
            av_free(m_outs[i]);
    }
    m_outs[0] = NULL;

    /* close output */
    avcodec_close(m_pVCodecCtx);
    avcodec_close(m_pACodecCtx);
    if (m_ofmt_ctx)
    {
        if (m_ofmt_ctx->pb)
            avio_close(m_ofmt_ctx->pb);

        avformat_free_context(m_ofmt_ctx);
    }
    m_ofmt_ctx = NULL;
    m_pVCodecCtx = NULL;
    m_pACodecCtx = NULL;
    unsOutputDebug("%s, %d muxer mp4 success!\n", __FUNCTION__, __LINE__);
    m_frame_index_v = 0;
    m_frame_index_a = 0;
    m_nCurrPTS = 0;
    m_nPTSBase = 0;
    m_initOK = false;
    return 0;
}

int FFmpeg2Mp4::DeleteMp4()
{
    FILE* fp = fopen(m_Backupfilename, "r");
    if (NULL == fp)
    {
        unsOutputDebug("%s, %d open file fail: %s\n", __FUNCTION__, __LINE__, m_Backupfilename);
        return -1;
    }
    fseek(fp, 0, SEEK_END);
    uint size = ftell(fp);
    fclose(fp);
    if (1024 > size)
        remove(m_Backupfilename);
    return 0;
}

int FFmpeg2Mp4::saveH264Data(unsigned char* avpkt_data, int avpkt_size)
{
    FILE* fpOpen;
    char* filename = "E:\\temp\\abc.h264";
    if ((fpOpen = fopen(filename, "ab")) == NULL)
    {
        unsOutputDebug("Unable to open %s...\n", filename);
        return -1;
    }
    fwrite(avpkt_data, 1, avpkt_size, fpOpen);
    fclose(fpOpen);
    return 0;
}

int FFmpeg2Mp4::saveYUVData(AVFrame* frameYUV)
{
    FILE* fpOpen;
    char* filename = "E:\\temp\\abc.yuv";
    if ((fpOpen = fopen(filename, "ab")) == NULL)
    {
        unsOutputDebug("Unable to open %s...\n", filename);
        return -1;
    }

    int YLen = frameYUV->width * frameYUV->height;
    int ULen = frameYUV->width * frameYUV->height / 4;
    int VLen = frameYUV->width * frameYUV->height / 4;

    fwrite(frameYUV->data[0], 1, YLen, fpOpen);
    fwrite(frameYUV->data[1], 1, ULen, fpOpen);
    fwrite(frameYUV->data[2], 1, VLen, fpOpen);
    fclose(fpOpen);
    return 0;
}

int FFmpeg2Mp4::CurrentFramerate(INT64 timediff, unsigned short framerate, int* outframerate)
{
    int regualstamp = 1000 / framerate;
    if ( abs(timediff - regualstamp) > 2)
    {
        m_totaltimediff += timediff;
        m_nTcount++;
    }
    else
    {
        *outframerate = framerate;
        m_totaltimediff = 0;
        m_nTcount = 0;
        return 1;
    }
    if (m_nTcount >= 5)
    {
        int averagediff = m_totaltimediff / 5;
        unsOutputDebug("%s, %d find current framerate! averagediff %d,m_totaltimediff %d\n", __FUNCTION__, __LINE__, averagediff, m_totaltimediff);
        *outframerate = FindFramerate(averagediff);
        m_nTcount = 0;
        m_totaltimediff = 0;
        return 1;
    }
    return 0;
}

int FFmpeg2Mp4::FindFramerate(int diff)
{
    int DefFrameRate = 25;
    if (diff >= 90 && diff <= 110)
        DefFrameRate = 10;
    else if (diff >= 89 && diff <= 92)
        DefFrameRate = 11;
    else if (diff >= 80 && diff <= 88)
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

    unsOutputDebug("%s %d DefFrameRate: %d\n", __FUNCTION__, __LINE__, DefFrameRate);
    return DefFrameRate;
}

int FFmpeg2Mp4::ChangeFramerate(int num)
{
    if (NULL == m_pVCodecCtx || NULL == m_ofmt_ctx)
        return USR_SUCCESS;

    if (m_pVCodecCtx->time_base.den == num)
        return USR_SUCCESS;
    m_pVCodecCtx->time_base.den = num;

    unsOutputDebug("%s %d ChangeFramerate: %d\n", __FUNCTION__, __LINE__, num);
    if (avcodec_open2(m_pVCodecCtx, m_video_codec, 0) < 0)
        return USR_ERR_SYS_NOT_READY;
    avcodec_parameters_from_context(m_ofmt_ctx->streams[0]->codecpar, m_pVCodecCtx);
    m_frame_index_v = 0;
    m_nPTSBase = m_nCurrPTS;
    return USR_SUCCESS;
}