#include "YuvH264Muxer.h"
extern "C" {
#include "libavformat/avformat.h"
#include "libavutil/opt.h"
#include "libavutil/imgutils.h"
#include "libavutil/error.h"
#include "libavutil/hwcontext.h"
#include "libavutil/mem.h"
}
#include "UnsOutputDebug.h"
#include "USRError.h"
#include "TcUnsTime.h"
#include "iconv.h"
#include "BaseLogger.h"
#include <exception>

YuvH264Muxer::YuvH264Muxer(void)
    : TcUnsThread("YuvH264Muxer")
{
    m_nRecordFlag = 0;
    UNS_ZERO(m_szRecordFile);
    m_nFrameCnt = 0;

    m_codec = NULL;
    m_codecCtx = NULL;

    m_formatCtx = NULL;
    m_ptsInc = 0;
}

YuvH264Muxer::~YuvH264Muxer(void)
{
    if (m_nPictureSize > 0)
    {
        av_free(m_szPictureBuf);
        m_nPictureSize = 0;
    }
}

void YuvH264Muxer::SetRecordFlag(int recordFlag)
{
    m_nRecordFlag = recordFlag;
}
int YuvH264Muxer::GetRecordFlag()
{
    return m_nRecordFlag;
}

void YuvH264Muxer::SetRecordFile(const char* recordFile)
{
    strcpy(m_szRecordFile, recordFile);
}
const char* YuvH264Muxer::GetRecordFile()
{
    return m_szRecordFile;
}

int YuvH264Muxer::openMp4(const char* file)
{
    if (m_formatCtx)
        return USR_SUCCESS;

    const char* out_file = file;
    //char out_file[128] = {0};
    //sprintf(out_file, "E:\\temp\\video2Mp4\\usr_yuv_h264\\yuv2h264_%s.mp4", preset);

    //char szTmp[128] = {0};
    //sprintf(szTmp, "del /F /Q %s", out_file);
    //system(szTmp);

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
    //Write Header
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

    unsOutputDebug("ffmpeg_log:%s\n", libffmpeg_log_buf);
}
int YuvH264Muxer::init(AVFrame* frameYUV, const char* file)
{
    if (TcUnsThread::IsRunning())
        return USR_ERR_SYS_SERVER_BUSY;

    if (NULL != m_codecCtx)
        return USR_SUCCESS;

    //avcodec_register_all();//注册编解码组件
    av_register_all();

    av_log_set_level(AV_LOG_DEBUG);
    av_log_set_flags(AV_LOG_SKIP_REPEATED);
    av_log_set_callback(libffmpeg_log_callback);

    m_codec = avcodec_find_encoder(AV_CODEC_ID_H264);//查找编×××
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
    AVRational r = {1, 25};//设置帧率
    m_codecCtx->time_base = r;//设置帧率
    m_codecCtx->gop_size = 12;
    m_codecCtx->max_b_frames = 1;
    m_codecCtx->pix_fmt = AV_PIX_FMT_YUV420P;
    m_codecCtx->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;

    //preset: ultrafast, superfast, veryfast, faster, fast,
    //medium, slow, slower, veryslow, placebo
    const char* pszPreset = "veryfast";
    av_opt_set(m_codecCtx->priv_data, "preset", pszPreset, 0);

    //打开编码器
    if (avcodec_open2(m_codecCtx, m_codec, NULL) < 0)
    {
        LogFileDebug("record.log", "avcodec_open2 ERR\n");
        return USR_ERR_SYS_NOT_READY;
    }

    ///{{{
    //m_frameYUV = av_frame_alloc();
    m_frameYUV = av_frame_clone(frameYUV);
    int nCellSize = avpicture_get_size(m_codecCtx->pix_fmt, m_codecCtx->width, m_codecCtx->height);
    int nNum = 40;
    int nMallocSize = nCellSize * nNum;
    if (m_nPictureSize < nMallocSize)
    {
        if (0 == m_nPictureSize)
            m_szPictureBuf = (uint8_t*)av_malloc(nMallocSize);
        else
            m_szPictureBuf = (uint8_t*)av_realloc(m_szPictureBuf, nMallocSize);

        m_nPictureSize = nMallocSize;

        for (int i = 0; i < nNum; ++i)
            m_wBuffQueue.push(m_szPictureBuf + nCellSize * i);
    }

    uint nPixelLen = frameYUV->width * frameYUV->height * 1.5;

    //int YLen = frameYUV->width * frameYUV->height;
    //int ULen = frameYUV->width * frameYUV->height / 4;
    //int VLen = frameYUV->width * frameYUV->height / 4;

    //m_frameYUV->data[0] = picture_buf;
    //m_frameYUV->data[1] = picture_buf + YLen;
    //m_frameYUV->data[2] = picture_buf + YLen + ULen;

    //avpicture_fill((AVPicture *)m_frameYUV, picture_buf, m_codecCtx->pix_fmt, m_codecCtx->width, m_codecCtx->height);
    ///}}}

    int nRet = openMp4(file);
    if ( USR_SUCCESS != nRet)
        return nRet;

    m_bMuxing = true;
    m_nTestLastEnd = TcUnsTime::GetMilliseconds();
    m_nWCnt = 0;
    m_nRSeq = 0;
    TcUnsThread::Start();
    LogFileDebug("record.log", "YuvH264Muxing[%p] Start\n", this);

    //char out_file[128] = {0};
    //sprintf(out_file, "E:\\temp\\video2Mp4\\usr_yuv_h264\\yuv2h264_%s.mp4", pszPreset);
    //openMp4(out_file);

    //         char outputFileName[128] = {0};
    //         sprintf(outputFileName, "E:\\temp\\video2Mp4\\usr_yuv_h264\\yuv_%s.h264", pszPreset);
    //
    //         char szTmp[128] = {0};
    //         sprintf(szTmp, "del /F /Q %s", outputFileName);
    //         system(szTmp);
    //
    //         pFileOutput = fopen(outputFileName, "wb+");
    return USR_SUCCESS;
}

void YuvH264Muxer::WriteFrame(AVFrame* frameYUV)
{
    m_nWCnt++;
    uint8_t* pBuff = NULL;
    {
        LOCK_UNSMUTEX(m_mutex);
        if (m_wBuffQueue.empty())
        {
            LogFileDebug("record.log", "[%p] Record muxer drop frame seq:%lld, wBuff:%d rBuff:%d\n", this, m_nWCnt, m_wBuffQueue.size(), m_rBuffQueue.size());
            return ;
        }
        pBuff = m_wBuffQueue.front();
        m_wBuffQueue.pop();
    }

    int YLen = m_frameYUV->width * m_frameYUV->height;
    int ULen = m_frameYUV->width * m_frameYUV->height / 4;
    int VLen = m_frameYUV->width * m_frameYUV->height / 4;

    memcpy(pBuff,               frameYUV->data[0], YLen);
    memcpy(pBuff + YLen,        frameYUV->data[1], VLen);
    memcpy(pBuff + YLen + ULen, frameYUV->data[2], ULen);

    {
        LOCK_UNSMUTEX(m_mutex);
        m_rBuffQueue.push(pBuff);
        //unsOutputDebugMsec("%s %d wBuff:%d rBuff:%d\n", __FUNCTION__, __LINE__, m_wBuffQueue.size(), m_rBuffQueue.size());
    }
}

void YuvH264Muxer::CloseMp4()
{
    if (NULL == m_codec)
        return ;

    m_bMuxing = false;
}

void YuvH264Muxer::SetCBRecordStatus(funcCBRecordStatus cbFunc, ulong dwUser)
{
    m_cbFunc = cbFunc;
    m_dwUser = dwUser;
}

bool YuvH264Muxer::BeforeThreadStart()
{
    return true;
}
bool YuvH264Muxer::AfterThreadStop()
{
    if (NULL != m_cbFunc)
        m_cbFunc(USR_ERR_THREAD_STOP, m_dwUser);
    return true;
}

int YuvH264Muxer::Thread()
{
    INT64 nTestBegin = TcUnsTime::GetMilliseconds();
    //m_nTestRunningCnt++;
    //unsOutputDebugNTime("%s %d interval=%lld lastHandle=%lld, cnt:%u\n", __FUNCTION__, __LINE__, nTest - m_nTestLastRunning, m_nTestLastHandle, m_nTestRunningCnt);
    //m_nTestLastRunning = nTest;

    int nRet = USR_SUCCESS;
    int wBuffSize = 0;
    int rBuffSize = 0;
    if (m_bMuxing)
    {
        nRet = Muxing(wBuffSize, rBuffSize);
        if (USR_ERR_SYS_NOT_READY == nRet)
        {
            TcUnsTime::Wait(5);
            nRet = USR_SUCCESS;
        }
        else
        {

        }
    }
    else
        nRet = MuxingEnd();

    INT64 nInterval = nTestBegin - m_nTestLastEnd;
    m_nTestLastEnd = TcUnsTime::GetMilliseconds();
    INT64 nWaste = m_nTestLastEnd - nTestBegin;

    if (USR_SUCCESS != nRet)
        LogFileDebug("record.log", "YuvH264Muxing[%p] Stop %d. waste:%lld interval:%lld\n", this, nRet, nWaste, nInterval);

    //else //if (nWaste > 40 || rBuffSize > 4 || nInterval > 10)
    //    MediaInfo("[%p] waste:%lld interval:%lld seq:%lld wBuff:%d rBuff:%d\n", this, nWaste, nInterval, m_nRSeq, wBuffSize, rBuffSize);

    return nRet;
}

int YuvH264Muxer::Muxing(int& wBuffSize, int& rBuffSize)
{
    //unsOutputDebugMsec("%s %d begin\n", __FUNCTION__, __LINE__);
    if (NULL == m_codecCtx)
    {
        LogFileDebug("record.log", "%s %d NULL==m_codecCtx, USR_ERR_THREAD_STOP\n", __FUNCTION__, __LINE__);
        return USR_ERR_THREAD_STOP;
    }

    //INT64 nBeginTime = TcUnsTime::GetMilliseconds();
    //Read raw YUV data
    uint8_t* pBuff = NULL;
    {
        LOCK_UNSMUTEX(m_mutex);
        wBuffSize = m_wBuffQueue.size();
        rBuffSize = m_rBuffQueue.size();
        //if (m_rBuffQueue.empty())
        if (0 == rBuffSize)
        {
            //unsOutputDebugMsec("%s %d end\n", __FUNCTION__, __LINE__);
            return USR_ERR_SYS_NOT_READY;
        }
        rBuffSize--;
        //unsOutputDebugMsec("%s %d ---\n", __FUNCTION__, __LINE__);
        pBuff = m_rBuffQueue.front();
        m_rBuffQueue.pop();
        m_nRSeq++;
    }
    do
    {
        int YLen = m_frameYUV->width * m_frameYUV->height;
        int ULen = YLen / 4; //m_frameYUV->width * m_frameYUV->height / 4;
        int VLen = ULen; //m_frameYUV->width * m_frameYUV->height / 4;

        m_frameYUV->data[0] = pBuff;
        m_frameYUV->data[1] = pBuff + YLen;
        m_frameYUV->data[2] = pBuff + YLen + ULen;

        try
        {
            av_init_packet(&m_pkt);
            m_pkt.data = NULL;
            m_pkt.size = 0;

            int nRet = avcodec_send_frame(m_codecCtx, m_frameYUV);
            if (USR_SUCCESS != nRet)
                break;

            nRet = avcodec_receive_packet(m_codecCtx, &m_pkt);
            if (USR_SUCCESS != nRet)
                break;

            m_pkt.pts = av_rescale_q((m_ptsInc++), m_codecCtx->time_base, m_formatCtx->streams[0]->time_base);
            m_pkt.dts = m_pkt.pts;
            m_pkt.duration = av_rescale_q(m_pkt.duration, m_codecCtx->time_base, m_formatCtx->streams[0]->time_base);
            av_interleaved_write_frame(m_formatCtx, &m_pkt);

            av_packet_unref(&m_pkt);
        }
        catch (std::exception* e)
        {
            LogFileDebug("exception.log", "%s %d %s\n", __FUNCTION__, __LINE__, e->what());
        }
    }
    while (0);

    LOCK_UNSMUTEX(m_mutex);
    m_wBuffQueue.push(pBuff);

    //INT64 nWasteTime = TcUnsTime::GetMilliseconds() - nBeginTime;
    //unsOutputDebug("%s %d waste:%lld wBuff:%d rBuff:%d\n", __FUNCTION__, __LINE__, nWasteTime, m_wBuffQueue.size(), m_rBuffQueue.size());
    //unsOutputDebugMsec("%s %d wBuff:%d rBuff:%d end\n", __FUNCTION__, __LINE__, m_wBuffQueue.size(), m_rBuffQueue.size());
    return USR_SUCCESS;
}

int YuvH264Muxer::MuxingEnd()
{
    if (NULL == m_codecCtx)
        return USR_ERR_THREAD_STOP;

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

    //fclose(pFileOutput);
    avcodec_close(m_codecCtx);
    av_free(m_codecCtx);
    if (m_frameYUV)
    {
        for (int i = 0; i < 3; ++i)
            m_frameYUV->data[i] = NULL;

        av_free(m_frameYUV);
        m_frameYUV = NULL;
    }
    //if (picture_size > 0)
    //{
    //    av_free(picture_buf);
    //    picture_size = 0;
    //}
    m_formatCtx = NULL;
    m_codecCtx = NULL;
    m_codec = NULL;
    m_ptsInc = 0;
    m_nRecordFlag = 0;
    return USR_ERR_THREAD_STOP;
}