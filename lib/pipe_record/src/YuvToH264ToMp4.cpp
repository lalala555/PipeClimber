#include "YuvToH264ToMp4.h"
extern "C" {
#include "libavformat/avformat.h"
#include "libavutil/opt.h"
#include "libavutil/imgutils.h"
#include "libavutil/error.h"
#include "libavutil/hwcontext.h"
#include "libavutil/mem.h"

#include "libavutil/hwcontext_qsv.h"
#include "libswscale/swscale.h"
}
#include "BaseLogger.h"
#include "USRError.h"
#include "TcUnsTime.h"
#include "RecordXML.h"

#define ENM_ENCODER_TYPE_H264 1
#define ENM_ENCODER_TYPE_H265 2

YuvToH264ToMp4::YuvToH264ToMp4(void)
{
    m_nRecordFlag = 0;
    memset(m_szRecordFile, 0, MAX_PATH);

    m_codec = NULL;
    m_codecCtx = NULL;

    m_formatCtx = NULL;
    m_ptsInc = 0;
    m_nCurrFramerate = 0;
    m_framecnt = 0;
    m_nCurrPTS = 0;
    m_nPTSBase = 0;
    m_nGopSize = 25;
    m_nQmin = 0;
    m_nQmax = 35;
}

YuvToH264ToMp4::~YuvToH264ToMp4(void)
{
}

int YuvToH264ToMp4::openMp4(const char* file)
{
    if (m_formatCtx)
        return 0;

    const char* out_file = file;

    int nRet = avformat_alloc_output_context2(&m_formatCtx, NULL, NULL, out_file);
    if (0 > nRet)
    {
        char errbuf[1024] = {0};
        int nLen = av_strerror(nRet, errbuf, 1024);
        LogFileDebug("record.log", errbuf);
        return -1;
    }
    nRet = avio_open(&m_formatCtx->pb, out_file, AVIO_FLAG_READ_WRITE);
    if (0 > nRet)
    {
        char errbuf[1024] = {0};
        int nLen = av_strerror(nRet, errbuf, 1024);
        LogFileDebug("record.log", errbuf);

        avformat_free_context(m_formatCtx);
        return -1;
    }

    // 构建一个新stream
    AVStream* pAVStream = avformat_new_stream(m_formatCtx, 0);
    if ( pAVStream == NULL )
    {
        char errbuf[1024] = { 0 };
        int nLen = av_strerror(nRet, errbuf, 1024);
        LogFileDebug("record.log", errbuf);

        avio_close(m_formatCtx->pb);
        avformat_free_context(m_formatCtx);
        return -1;
    }

    avcodec_parameters_from_context(m_formatCtx->streams[0]->codecpar, m_codecCtx);
    av_dump_format(m_formatCtx, 0, out_file, 1);
    nRet = avformat_write_header(m_formatCtx, NULL);
    if ( nRet < 0 )
    {
        char errbuf[1024] = {0};
        int nLen = av_strerror(nRet, errbuf, 1024);
        LogFileDebug("record.log", errbuf);

        avio_close(m_formatCtx->pb);
        avformat_free_context(m_formatCtx);
        return -1;
    }
    av_init_packet(&m_pkt);
    return USR_SUCCESS;
}
//#define LOG_BUF_PREFIX_SIZE 512
#define LOG_BUF_SIZE 1024
//char libffmpeg_log_buf_prefix[LOG_BUF_PREFIX_SIZE];
char libffmpeg_log_buf[LOG_BUF_SIZE];
void libffmpeg_log_callback(void* ptr, int level, const char* fmt, va_list vl)
{
    //int cnt = snprintf(libffmpeg_log_buf_prefix, LOG_BUF_PREFIX_SIZE, "%s", fmt);
    int cnt = vsnprintf(libffmpeg_log_buf, LOG_BUF_SIZE, fmt, vl);

    //unsOutputDebug("ffmpeg_log:%s\n", libffmpeg_log_buf);
}
int YuvToH264ToMp4::init(AVFrame* frameYUV, const char* file, int framerate, int codectype)
{
    if (NULL != m_codecCtx)
        return USR_SUCCESS;
    AVDictionary* param = 0;
    m_nTestYuvBegin = 0;
    m_nTestYuvEnd = 0;

    ReadEncodecConfig();
    m_nCurrFramerate = framerate;
    CheckConfig();

    av_register_all();
    av_log_set_level(AV_LOG_DEBUG);
    av_log_set_flags(AV_LOG_SKIP_REPEATED);
    av_log_set_callback(libffmpeg_log_callback);

    if (codectype == ENM_ENCODER_TYPE_H265)
        m_codec = avcodec_find_encoder(AV_CODEC_ID_H265);
    else
        m_codec = avcodec_find_encoder(AV_CODEC_ID_H264);

    if (NULL == m_codec)
    {
        LogFileDebug("record.log", "find AV_CODEC_ID_H264 fail! \n");
        return USR_ERR_SYS_NOT_READY;
    }

    //分配AVCodecContex实例
    m_codecCtx = avcodec_alloc_context3(m_codec);
    if (NULL == m_codecCtx)
    {
        LogFileDebug("record.log", "avcodec_alloc_context3  ERROR\n");
        return USR_ERR_SYS_NOT_READY;
    }

    //设置编×××的参数
    m_codecCtx->width = frameYUV->width;//帧高
    m_codecCtx->height = frameYUV->height;
    m_codecCtx->bit_rate = frameYUV->sample_rate;//比特率
    AVRational r = {1, m_nCurrFramerate };//设置帧率
    m_codecCtx->time_base = r;
    m_codecCtx->pix_fmt = AV_PIX_FMT_YUV420P;
    m_codecCtx->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;

    m_codecCtx->gop_size = m_nGopSize;
    m_codecCtx->max_b_frames = 0;
    if (codectype == ENM_ENCODER_TYPE_H265)
    {
        av_dict_set(&param, "preset", "veryfast", 0);
        av_dict_set(&param, "tune", "zero-latency", 0);
    }
    else
    {
        m_codecCtx->qmin = m_nQmin;
        m_codecCtx->qmax = m_nQmax;
        //preset: ultrafast, superfast, veryfast, faster, fast,
        //medium, slow, slower, veryslow, placebo
        const char* pszPreset = "veryfast";
        av_opt_set(m_codecCtx->priv_data, "preset", pszPreset, 0);
    }

    if (avcodec_open2(m_codecCtx, m_codec, NULL) < 0)
    {
        LogFileDebug("record.log", "avcodec_open2 ERR\n");
        return USR_ERR_SYS_NOT_READY;
    }

    memcpy(&m_avFrame, frameYUV, sizeof(AVFrame));
    m_frameYUV = &m_avFrame;

    int nRet = openMp4(file);
    if ( USR_SUCCESS != nRet)
        return nRet;

    LogFileDebug("record.log", "YuvH264Muxing[%p] Start\n", this);
    return USR_SUCCESS;
}

int YuvToH264ToMp4::ChangeFramerate(int num)
{
    if (NULL == m_codecCtx || NULL == m_formatCtx || num == m_nCurrFramerate)
        return USR_SUCCESS;

    LogFileDebug("record.log", "ChangeFramerate current frame rate: %d m_nCurrFramerate: %d\n", num, m_nCurrFramerate);
    AVRational r = { 1, num };
    m_codecCtx->time_base = r;
    if (avcodec_open2(m_codecCtx, m_codec, 0) < 0)
    {
        LogFileDebug("record.log", "ChangeFramerate avcodec_open2 ERR\n");
        return USR_ERR_SYS_NOT_READY;
    }
    avcodec_parameters_from_context(m_formatCtx->streams[0]->codecpar, m_codecCtx);
    m_ptsInc = 1;
    m_nPTSBase = m_nCurrPTS;
    m_nCurrFramerate = num;
    return USR_SUCCESS;
}

int YuvToH264ToMp4::WriteFrame(const char* yuvBuff)
{
    if (NULL == m_codecCtx)
        return USR_ERR_THREAD_STOP;

    do
    {
        int YLen = m_frameYUV->width * m_frameYUV->height;
        int ULen = YLen / 4;
        int VLen = ULen;

        m_frameYUV->data[0] = (uint8_t*)yuvBuff;
        m_frameYUV->data[1] = (uint8_t*)(yuvBuff + YLen);
        m_frameYUV->data[2] = (uint8_t*)(yuvBuff + YLen + ULen);

        m_pkt.data = NULL;
        m_pkt.size = 0;

        //int got_picture = 0;
        //Encode 编码
        //m_nTestYuvBegin = TcUnsTime::GetMilliseconds();
        int nRet = avcodec_send_frame(m_codecCtx, m_frameYUV);
        if (USR_SUCCESS != nRet)
            break;

        nRet = avcodec_receive_packet(m_codecCtx, &m_pkt);
        if (USR_SUCCESS != nRet)
            break;
        //m_nTestYuvEnd = TcUnsTime::GetMilliseconds();

        //LogFileDebug("recordEncode.log", "Encode one frame success, cost: %d\n", m_nTestYuvEnd - m_nTestYuvBegin);
        m_pkt.pts = m_nPTSBase + av_rescale_q((m_ptsInc++), m_codecCtx->time_base, m_formatCtx->streams[0]->time_base);
        m_pkt.dts = m_pkt.pts;
        m_nCurrPTS = m_pkt.pts;
        m_pkt.duration = av_rescale_q(m_pkt.duration, m_codecCtx->time_base, m_formatCtx->streams[0]->time_base);
        av_interleaved_write_frame(m_formatCtx, &m_pkt);

        av_packet_unref(&m_pkt);

    }
    while (0);

    return USR_SUCCESS;
}

int YuvToH264ToMp4::CloseMp4()
{
    if (NULL == m_codecCtx)
        return USR_ERR_THREAD_STOP;
    m_nCurrFramerate = -1;
    m_nCurrPTS = 0;
    m_nPTSBase = 0;
    int nRet = 0;
    bool bFirst = true;
    while (true)
    {
        //经测试最后再插入一个空帧
        if (bFirst)
        {
            nRet = avcodec_send_frame(m_codecCtx, NULL);
            if ( USR_SUCCESS != nRet)
                break;
            bFirst = false;
        }

        nRet = avcodec_receive_packet(m_codecCtx, &m_pkt);
        if ( USR_SUCCESS != nRet)
            break;

        m_pkt.pts = av_rescale_q((m_ptsInc++), m_codecCtx->time_base, m_formatCtx->streams[0]->time_base);
        m_pkt.dts = m_pkt.pts;
        m_pkt.duration = av_rescale_q(m_pkt.duration, m_codecCtx->time_base, m_formatCtx->streams[0]->time_base);
        av_interleaved_write_frame(m_formatCtx, &m_pkt);

        av_packet_unref(&m_pkt);
    }

    av_write_trailer(m_formatCtx);
    if (m_formatCtx)
    {
        if (m_formatCtx->pb)
            avio_close(m_formatCtx->pb);
        avformat_free_context(m_formatCtx);
    }

    avcodec_close(m_codecCtx);
    av_free(m_codecCtx);
    //     if (m_frameYUV)
    //     {
    //         for (int i = 0; i < 3; ++i)
    //             m_frameYUV->data[i] = NULL;
    //
    //         av_free(m_frameYUV);
    //         m_frameYUV = NULL;
    //     }

    m_formatCtx = NULL;
    m_codecCtx = NULL;
    m_codec = NULL;
    m_ptsInc = 0;
    m_nRecordFlag = 0;
    return USR_ERR_THREAD_STOP;
}

int YuvToH264ToMp4::ReadEncodecConfig()
{
    RecordXML m_RecordCfg;
    ushort quality;
    m_RecordCfg.LoadFile("./RecordConfig.xml");
    m_RecordCfg.GetGopSzie(m_nGopSize);
    //m_RecordCfg.GetFrameRate(m_nCurrFramerate);
    m_RecordCfg.GetQMinQMax(m_nQmin, m_nQmax);
    m_RecordCfg.GetQuality(quality);
    itoa(quality, m_szQuality, 10);
    //printf(" gop: %d rate: %d qmin: %d qmax: %d m_szQuality: %s\n", m_nGopSize, m_nCurrFramerate, m_nQmin, m_nQmax, m_szQuality);
    return 0;
}

int YuvToH264ToMp4::CheckConfig()
{
    if (0 > m_nGopSize || 250 < m_nGopSize)
    {
        LogFileDebug("record.log", "error input gopsize!  m_nGopSize: %d\n", m_nGopSize);
        m_nGopSize = 25;
    }
    if (10 > m_nCurrFramerate || 30 < m_nCurrFramerate)
    {
        LogFileDebug("record.log", "error input framerate!  m_nCurrFramerate: %d\n", m_nCurrFramerate);
        m_nCurrFramerate = 25;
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