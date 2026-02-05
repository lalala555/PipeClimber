#include "USRPlayer.h"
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
#include "BaseLogger.h"

#define USR_FRAMERATE_ADAPTIVE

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
    //     const enum AVPixelFormat *p;
    //
    //     for (p = pix_fmts; *p != -1; p++) {
    //         if (*p == hw_pix_fmt)
    //             return *p;
    //     }

    fprintf(stderr, "Failed to get HW surface format.\n");
    return AV_PIX_FMT_NONE;
}


USRPlayer::USRPlayer(void)
    : m_codec(NULL)
    , m_codecCtx(NULL)
    , m_frameYUV(NULL)
    , m_swsCtx(NULL)
    , m_hwDeviceCtx(NULL)
    , m_hwDeviceType(AV_HWDEVICE_TYPE_NONE)
    , m_hwPixFmt(AV_PIX_FMT_NONE)
    , m_nEncoderType(ENM_ENCODER_TYPE_UNKNOWN)
    , m_cbFormat(NULL)
    , m_cbGetCache(NULL)
    , m_cbDisplay(NULL)
#ifdef WIN32
    , m_SDLRender(NULL)
#endif
    , m_nWidth(0)
    , m_nHeight(0)
    , m_nSnapshotType(Snapshot_IDLE)
    , m_nSnapshotRet(0)
    , m_cbStreamYUV(NULL)
    , m_dwUser(0)
    , m_nDisplayWnd(0)
    , m_pszYuvBuff(NULL)
    , m_nYuvBuffSize(0)
    , m_bPlayAudio(false)
    , m_nFrameRate(25)
    , m_nLastTimestamp(0)
    , m_nCurrTimestamp(0)
    , m_nLastTdiff(0)
    , m_nCurrTdiff(0)
{
#ifdef WIN32
    UNS_ZERO(m_arrYuvTextOverlay);
    m_currYuvTextOverlay = NULL;
#endif
    //int nRet = InitFfmpeg(AV_CODEC_ID_H264);
    // 	m_nEncoderType = ENM_ENCODER_TYPE_H264;
}

USRPlayer::~USRPlayer(void)
{
    UninitFfmpeg();

    if (NULL != m_pszYuvBuff)
    {
        delete [] m_pszYuvBuff;
        m_pszYuvBuff = NULL;
    }
    //     if (NULL != m_pszFrameBuff)
    //     {
    //         av_free(m_pszFrameBuff);
    //         m_pszFrameBuff = NULL;
    //         m_nBuffSize = 0;
    //     }
}

void USRPlayer::SetCallbackPlay(funcCallbackFormat cbFormat, funcCallbackGetCache cbGetCache, funcCallbackDisplay cbDisplay)
{
    m_cbFormat = cbFormat;
    m_cbGetCache = cbGetCache;
    m_cbDisplay = cbDisplay;
}

void USRPlayer::SetCBStreamYUV(funcCBStreamYUV cbStreamYUV, ulong dwUser)
{
    m_cbStreamYUV = cbStreamYUV;
    m_dwUser = dwUser;
}

void USRPlayer::SetDisplayWnd(ulong hwnd)
{
    m_nDisplayWnd = hwnd;
}

ulong USRPlayer::GetDisplayWnd()
{
    return m_nDisplayWnd;
}

void USRPlayer::SetMediaSourceID(const TsMediaSourceID& mediaSourceID)
{
    memcpy(&m_mediaSourceID, &mediaSourceID, sizeof(TsMediaSourceID));
#ifdef WIN32
    if (NULL != m_SDLRender)
        m_SDLRender->SetMediaSourceID(mediaSourceID);
#endif
}

int USRPlayer::Open()
{
    //     int nRet = InitFfmpeg(AV_CODEC_ID_H264);
    //     m_nEncoderType = ENM_ENCODER_TYPE_H264;
    int nRet = InitSdl(m_nDisplayWnd);
    if ( USR_SUCCESS != nRet)
        return nRet;
    m_nSPDFrameRate = 0;
    m_nSameFRcnt = 0;
    return 0;
}
void USRPlayer::Close()
{
    UninitSdl();
    //UninitFfmpeg();
#ifdef WIN32
    //m_yuvH264Muxer.CloseMp4();
#endif
    m_nWidth = 0;
    m_nHeight = 0;
    m_nSameFRcnt = 0;
}

void USRPlayer::SetStretch(bool p_bStretch)
{
#ifdef WIN32
    if (NULL == m_SDLRender)
        return ;
    m_SDLRender->SetStretch(p_bStretch);
#endif
}

void USRPlayer::ResizeWindow(int width, int height)
{
#ifdef WIN32
    if (NULL == m_SDLRender)
        return ;
    m_SDLRender->ResizeWindow(width, height);
#endif
}

int USRPlayer::DecodeFrame2Image(const TsMediaFrame& mediaFrame, const char* imageFullPath)
{
    int nRet = pri_InitSnapshot(imageFullPath);
    if (USR_SUCCESS != nRet)
        return nRet;

    return Play(mediaFrame);
}

int USRPlayer::LocalSnapshot(const char* filename)
{
    int nRet = pri_InitSnapshot(filename);
    if (USR_SUCCESS != nRet)
        return nRet;

    for (int i = 0; i < 50; ++i)//等待500毫秒
    {
        TcUnsTime::Wait(10);
        if (Snapshot_IDLE != m_nSnapshotType)
            continue;

        break;
    }
    return m_nSnapshotRet;
}

int USRPlayer::pri_InitSnapshot(const char* filename)
{
    if (NULL == filename)
        return USR_ERR_SYS_NULL_POINTER;

    if (strlen(filename) >= MAX_PATH)
        return USR_ERR_SYS_BAD_LENGTH;

    const char* suffix = strrchr(filename, '.');
    suffix += 1;

    if (0 == strcmp(suffix, "bmp"))
        m_nSnapshotType = Snapshot_BMP;
    else if (0 == strcmp(suffix, "jpg") || 0 == strcmp(suffix, "jpeg"))
        m_nSnapshotType = Snapshot_JPG;
    else
        return USR_ERR_SYS_NOT_SUPPORT;

    strcpy(m_szSnapshotFile, filename);

    m_nSnapshotRet = USR_ERR_SYS_NOT_READY;
    return USR_SUCCESS;
}


int USRPlayer::AudioOn()
{
    m_bPlayAudio = true;
    return USR_SUCCESS;
}
int USRPlayer::AudioOff()
{
    m_bPlayAudio = false;
    return USR_SUCCESS;
}

#define TEST 0
#define TEST_FILE_2_MP4 0
#define TEST_FRAME_2_MP4 0
#define TEST_OSD 0

#if TEST
    #include "FFmpeg2Mp4.h"
    int g_nTestCnt = 0;
#endif

int USRPlayer::Play(const TsMediaFrame& mediaFrame)
{
    unsigned char* pData = (unsigned char*)mediaFrame.pszData;
    int nDataLen = mediaFrame.tsMediaFrameHead.nDataLength;
    m_nSPDFrameRate = mediaFrame.tsMediaFrameHead.nFrameRate;


    if (0 != m_nLastTimestamp)
        m_nSPDFrameRate = mediaFrame.tsMediaFrameHead.nTimestamp - m_nLastTimestamp;
    m_nLastTimestamp = mediaFrame.tsMediaFrameHead.nTimestamp;
#ifdef WIN32
    if (ENM_STREAM_TYPE_AUDIO == mediaFrame.tsMediaFrameHead.nStreamType)
    {
        if (m_bPlayAudio)
            return m_audioDecoder.Play(mediaFrame);
        else
        {
            m_audioDecoder.Close();
            return USR_SUCCESS;
        }
    }
#endif
    return Play(pData, nDataLen, mediaFrame.tsMediaFrameHead.nEncoderType);
}
int USRPlayer::Play(unsigned char* p_pData, int p_nDataLen, unsigned short p_nEncodeType)
{
    INT64 nBegin = TcUnsTime::GetMilliseconds();
    if (m_nEncoderType != p_nEncodeType)
    {
        UninitFfmpeg();

        int nRet = -1;
        if (ENM_ENCODER_TYPE_H265 == p_nEncodeType)
            nRet = InitFfmpeg(AV_CODEC_ID_HEVC);
        else
            nRet = InitFfmpeg(AV_CODEC_ID_H264);

        if ( USR_SUCCESS != nRet)
            return nRet;

        m_nEncoderType = p_nEncodeType;
    }
    int nRet = ffmpeg_decode(p_pData, p_nDataLen);
    if (USR_SUCCESS != nRet)
    {
        unsOutputDebug("this:%p %s %d channel:%d\n", this, __FUNCTION__, __LINE__, m_mediaSourceID.nChannelID);
        UninitFfmpeg();
        return nRet;
    }
    INT64 nM = TcUnsTime::GetMilliseconds();

    Display();

    INT64 nEnd = TcUnsTime::GetMilliseconds();
    INT64 nTotal = nEnd - nBegin;
    if (nTotal > 40)
        unsOutputDebug("%s %p dataLen:%6d total:%3lld decode:%3lld display:%3lld yuv:%3lld\n", __FUNCTION__, this, p_nDataLen, nTotal, nM - nBegin, nEnd - nM, m_nTestYuvEnd - m_nTestYuvBegin);
    return USR_SUCCESS;
}

int USRPlayer::Backup(const TsMediaFrame& mediaFrame)
{
    unsigned char* pData = (unsigned char*)mediaFrame.pszData;
    int nDataLen = mediaFrame.tsMediaFrameHead.nDataLength;
    unsigned short p_nEncodeType = mediaFrame.tsMediaFrameHead.nEncoderType;
#ifdef USR_FRAMERATE_ADAPTIVE
    if (0 == m_nLastTimestamp)
    {
        m_nLastTimestamp = mediaFrame.tsMediaFrameHead.nTimestamp;
        return 0;
    }

    m_nCurrTdiff = abs(mediaFrame.tsMediaFrameHead.nTimestamp - m_nLastTimestamp);
    if (m_nLastTdiff == 0)
    {
        m_nLastTdiff = m_nCurrTdiff;
        return 0;
    }
    int nDiffDelta = abs(m_nCurrTdiff - m_nLastTdiff);
    if (3 >= nDiffDelta)
    {
        if (m_nSameFRcnt > 0)
            m_nSameFRcnt++;
    }
    else if (nDiffDelta < 105 && nDiffDelta > 3)
    {
        unsOutputDebug("The frame rate changes m_nCurrTdiff: %d, m_nSameFRcnt: %d\n", m_nCurrTdiff, m_nSameFRcnt);
        m_nSameFRcnt = 1;
    }

    if (0 == m_nSPDFrameRate && m_nSameFRcnt > 5)
    {
        m_nSPDFrameRate = m_FFmpeg2Mp4.FindFramerate(m_nCurrTdiff);
        m_nSameFRcnt = 0;
    }
    m_nLastTimestamp = mediaFrame.tsMediaFrameHead.nTimestamp;
    m_nLastTdiff = m_nCurrTdiff;
#else
    /*if (0 == m_nLastTimestamp)
    {
        m_nLastTimestamp = mediaFrame.tsMediaFrameHead.nTimestamp;
        return 0;
    }
    fcnt++;
    m_nCurrTdiff = abs(mediaFrame.tsMediaFrameHead.nTimestamp - m_nLastTimestamp);
    if (abs(m_nCurrTdiff - m_nLastTdiff) > 3)
    {
        unsOutputDebug("abm ---------------- m_nLastTdiff: %d m_nCurrTdiff: %d cnt: %d\n", m_nLastTdiff, m_nCurrTdiff, fcnt);
        fcnt = 0;
    }
    m_nLastTdiff = m_nCurrTdiff;
    m_nLastTimestamp = mediaFrame.tsMediaFrameHead.nTimestamp;*/
    m_nSPDFrameRate = mediaFrame.tsMediaFrameHead.nFrameRate;
#endif // USR_FRAMERATE_ADAPTIVE
    m_FFmpeg2Mp4.InitBackup(mediaFrame, m_nSPDFrameRate);

#ifdef WIN32
    if (ENM_STREAM_TYPE_AUDIO == mediaFrame.tsMediaFrameHead.nStreamType)
    {
        if (m_bPlayAudio)
            return m_audioDecoder.Play(mediaFrame);
        else
        {
            m_audioDecoder.Close();
            return USR_SUCCESS;
        }
    }
#endif

    if (m_nSameFRcnt > 10)
    {
        m_nSameFRcnt = 0;
        m_FFmpeg2Mp4.ChangeFramerate(m_FFmpeg2Mp4.FindFramerate(m_nCurrTdiff));
    }
    m_FFmpeg2Mp4.WriteBackupData(pData, nDataLen, mediaFrame.tsMediaFrameHead.nFrameType);
    return USR_SUCCESS;
}

int USRPlayer::InitFfmpeg(AVCodecID p_enmAVCodecID)
{
    av_register_all();

    //     av_log_set_level(AV_LOG_DEBUG);
    //     av_log_set_flags(AV_LOG_SKIP_REPEATED);
    //     av_log_set_callback(libffmpeg_log_callback);

    //avcodec_register_all();
    // AV_CODEC_ID H264是AV_CODEC_ID_H264, H265是AV_CODEC_ID_HEVC, 具体看ffmpeg源码中的宏定义
    m_codec = avcodec_find_decoder(p_enmAVCodecID);
    m_codecCtx = avcodec_alloc_context3(m_codec);

    //     m_hwDeviceType = av_hwdevice_find_type_by_name("dxva2");
    //     m_hwPixFmt = find_fmt_by_hw_type(m_hwDeviceType);
    //     if (AV_PIX_FMT_NONE != m_hwPixFmt)
    //     {
    //         av_opt_set_int(m_codecCtx, "refcounted_frames", 1, 0);
    //         if (InitHwDecoder(m_codecCtx) < 0)
    //         {
    //             return -1;
    //         }
    //     }

    int avcodecopenRes = avcodec_open2(m_codecCtx, m_codec, 0);
    if (avcodecopenRes < 0)
    {
        if (m_codecCtx)
        {
            av_free(m_codecCtx);
            m_codecCtx = NULL;
            return -1;
        }
    }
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

    return USR_SUCCESS;
}
/*
int USRPlayer::InitAudioFFmpeg()
{
    av_register_all();//注册组件

    //查找解码器
    AVCodec*	audio_codec = avcodec_find_decoder(AV_CODEC_ID_PCM_ALAW);

    AVCodecContext*	m_AudioCodecCtx = avcodec_alloc_context3(audio_codec);

    //解码器没有找到
    if (audio_codec == NULL)
        return -1;

    //打开解码器
    if (avcodec_open2(m_AudioCodecCtx, audio_codec, NULL) < 0)
        return -1;

    //======音频转码准备======start======
    enum AVSampleFormat in_sample_fmt = m_AudioCodecCtx->sample_fmt;//输入的采样格式
    sample_rate = m_AudioCodecCtx->sample_rate;//输入的采样率
    uint64_t in_ch_layout = m_AudioCodecCtx->channel_layout;//输入的声道布局

    audio_convert_ctx = swr_alloc();
    swr_alloc_set_opts(audio_convert_ctx, out_ch_layout, out_sample_fmt, sample_rate, in_ch_layout, in_sample_fmt, sample_rate, 0, NULL);
    swr_init(audio_convert_ctx);

    nb_channels = av_get_channel_layout_nb_channels(out_ch_layout);//获取声道个数
    audio_out_buffer = (uint8_t*)av_malloc(sample_rate * 2); //存储pcm数据
    //======音频转码准备======end======

    av_init_packet(packet);


    avcodec_send_packet(); avcodec_receive_frame()
    if (avcodec_decode_audio4(m_AudioCodecCtx, original_audio_frame, &got_frame, packet) >= 0)
    {
        if (got_frame)
        {
            //音频格式转换
            swr_convert(audio_convert_ctx,//音频转换上下文
                &audio_out_buffer,//输出缓存
                sample_rate * 2,//每次输出大小
                (const uint8_t **)original_audio_frame->data,//输入数据
                original_audio_frame->nb_samples);//输入

            audio_out_buffer_size = av_samples_get_buffer_size(NULL, nb_channels, original_audio_frame->nb_samples, out_sample_fmt, 1);
            ret = 1;
        }
    }

    return 0;
}
*/
//释放解码器
void USRPlayer::UninitFfmpeg()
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
    if (m_swsCtx)
    {
        sws_freeContext(m_swsCtx);
        av_free(m_swsCtx);
    }
    m_frameYUV = NULL;
    m_codec = NULL;
    m_codecCtx = NULL;
    m_swsCtx = NULL;
    m_nEncoderType = ENM_ENCODER_TYPE_UNKNOWN;
}

int USRPlayer::InitHwDecoder(AVCodecContext* ctx)
{
    int err = av_hwdevice_ctx_create(&m_hwDeviceCtx, m_hwDeviceType, NULL, NULL, 0);
    if (err < 0)
    {
        char szErr[AV_ERROR_MAX_STRING_SIZE] = {0};
        av_strerror(err, szErr, AV_ERROR_MAX_STRING_SIZE);
        fprintf(stderr, "%s\n", szErr);
        return err;
    }
    ctx->hw_device_ctx = av_buffer_ref(m_hwDeviceCtx);

    return err;
}

int USRPlayer::InitSdl(unsigned long  hWnd)
{
    if (0 == hWnd)
        return USR_SUCCESS;

    //UninitSdl();
#ifdef WIN32
    if (NULL == m_SDLRender)
        m_SDLRender = new SDLRender();

    m_SDLRender->SetMediaSourceID(m_mediaSourceID);
    int nRet = m_SDLRender->InitVideo((HWND)hWnd);
    if (USR_SUCCESS != nRet)
        return nRet;
#endif
    return USR_SUCCESS;
}

void USRPlayer::UninitSdl()
{
#ifdef WIN32
    if (NULL == m_SDLRender)
        return ;

    m_SDLRender->Close();
#endif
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
int USRPlayer::ffmpeg_decode(unsigned char* avpkt_data, int avpkt_size)
{
    AVPacket avpkt;
    memset(&avpkt, 0, sizeof(AVPacket));
    avpkt.data = avpkt_data;
    avpkt.size = avpkt_size;
    int nRet = avcodec_send_packet(m_codecCtx, &avpkt);
    if (nRet != 0)
    {
        char szErr[AV_ERROR_MAX_STRING_SIZE] = { 0 };
        av_make_error_string(szErr, AV_ERROR_MAX_STRING_SIZE, nRet);
        MediaInfo("%s %u/%u avcodec_send_packet:%d %s\n", __FUNCTION__, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, nRet, szErr);

        return nRet;
    }

    nRet = avcodec_receive_frame(m_codecCtx, m_frameYUV);
    if (nRet != 0)
    {
        char szErr[AV_ERROR_MAX_STRING_SIZE] = { 0 };
        av_make_error_string(szErr, AV_ERROR_MAX_STRING_SIZE, nRet);
        MediaInfo("%s %u/%u avcodec_receive_frame:%d %s\n", __FUNCTION__, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, nRet, szErr);

        return nRet;
    }

    return USR_SUCCESS;
}

void USRPlayer::Display()
{
#if 1
    //回调处理
    if (NULL != m_cbStreamYUV)
    {
        if (AV_PIX_FMT_YUV420P == m_frameYUV->format || AV_PIX_FMT_YUVJ420P == m_frameYUV->format)
        {
            int YLen = m_frameYUV->width * m_frameYUV->height;
            int ULen = m_frameYUV->width * m_frameYUV->height / 4;
            int VLen = m_frameYUV->width * m_frameYUV->height / 4;

            uint nPixelLen = m_frameYUV->width * m_frameYUV->height * 1.5;
            if (m_nYuvBuffSize < nPixelLen)
            {
                if (0 == m_nYuvBuffSize)
                    delete [] m_pszYuvBuff;

                m_pszYuvBuff = new uchar[nPixelLen];
                m_nYuvBuffSize = nPixelLen;

                //                 m_linesize[0] = m_frameYUV->width;
                //                 m_linesize[1] = m_frameYUV->width / 4;
                //                 m_linesize[2] = m_frameYUV->width / 4;

                m_pszYuvData[0] = m_pszYuvBuff;
                m_pszYuvData[1] = m_pszYuvBuff + YLen;
                m_pszYuvData[2] = m_pszYuvBuff + YLen + ULen;
            }

            memcpy(m_pszYuvData[0], m_frameYUV->data[0], YLen);
            memcpy(m_pszYuvData[1], m_frameYUV->data[1], VLen);
            memcpy(m_pszYuvData[2], m_frameYUV->data[2], ULen);

            m_nTestYuvBegin = TcUnsTime::GetMilliseconds();
#ifdef WIN32
            //m_cbStreamYUV(m_pszYuvBuff, m_frameYUV->linesize, m_frameYUV->width, m_frameYUV->height, m_yuvH264Muxer.GetRecordFlag(), m_yuvH264Muxer.GetRecordFile(), m_dwUser);
#endif
            m_nTestYuvEnd = TcUnsTime::GetMilliseconds();
        }
    }
#endif

    AVFrame* dstFrame = NULL;
#ifdef WIN32
    //渲染播放
    if (NULL != m_SDLRender)
    {
        if (NULL != m_pszYuvBuff)
            int nRet = m_SDLRender->Play(m_pszYuvData, m_frameYUV->linesize, m_frameYUV->width, m_frameYUV->height);
        else
        {
            //字幕叠加
            if (NULL != m_currYuvTextOverlay)
            {
                LOCK_UNSMUTEX(m_mutex);
                m_currYuvTextOverlay->Overlay(m_frameYUV, NULL, &dstFrame);
                if (!m_currYuvTextOverlay->CheckOverlayCnt())
                {
                    if (Srod_Filter_TAIL == m_currYuvTextOverlay->GetType())
                        m_yuvH264Muxer.SetRecordFlag(0);
                    m_currYuvTextOverlay = m_arrYuvTextOverlay[1];
                }
            }
            else
                dstFrame = m_frameYUV;

            int nRet = m_SDLRender->Play(dstFrame->data, dstFrame->linesize, dstFrame->width, dstFrame->height);
        }
    }
#endif

    //回调播放
    CallbackDisplay();

#ifdef WIN32
    //录像保存
    if (0 == m_yuvH264Muxer.GetRecordFlag())
        m_yuvH264Muxer.CloseMp4();
    else if (1 == m_yuvH264Muxer.GetRecordFlag())
    {
        if (NULL == dstFrame)
            dstFrame = m_frameYUV;
        m_yuvH264Muxer.init(dstFrame, m_nSPDFrameRate);
        m_yuvH264Muxer.WriteFrame(dstFrame);
    }
#endif

    //抓拍
    if (Snapshot_JPG == m_nSnapshotType)
    {
        if (NULL == dstFrame)
            dstFrame = m_frameYUV;
        SaveAsJPEG(dstFrame);
        m_nSnapshotType = Snapshot_IDLE;
    }

    if (Snapshot_BMP == m_nSnapshotType)
    {
        SaveAsBMP();
        m_nSnapshotType = Snapshot_IDLE;
    }
}

int USRPlayer::CallbackDisplay()
{
    if (NULL == m_cbFormat)
        return USR_SUCCESS;

    unsigned long cache = 0;
    m_nWidth = m_codecCtx->width;
    m_nHeight = m_codecCtx->height;
    cache = m_cbFormat(m_nWidth, m_nHeight);
    if (m_nWidth != m_codecCtx->width || m_nHeight != m_codecCtx->height)
    {
        if (m_swsCtx)
        {
            sws_freeContext(m_swsCtx);
            //av_free(m_swsCtx);
            m_swsCtx = NULL;
        }
    }
    //PrintMemory("cbFormat", cache);
    if (NULL == m_cbGetCache)
        return USR_SUCCESS;
    cache = m_cbGetCache();
    if (0 == cache)
        return USR_SUCCESS;

    if (NULL == m_swsCtx)
        m_swsCtx = sws_getContext(m_nWidth, m_nHeight, m_codecCtx->pix_fmt, m_nWidth, m_nHeight, AV_PIX_FMT_RGB32, SWS_POINT, NULL, NULL, NULL);

    uint8_t* rgb_src[3] = {(uint8_t*)cache, NULL, NULL};
    int rgb_stride[3] = { 4 * m_codecCtx->width, 0, 0};

    int nRet = sws_scale(m_swsCtx, m_frameYUV->data, m_frameYUV->linesize, 0, m_codecCtx->height, rgb_src, rgb_stride);

    if (NULL == m_cbDisplay)
        return USR_SUCCESS;
    m_cbDisplay();

    return USR_SUCCESS;
}
void USRPlayer::SaveAsBMP(/*AVFrame *pFrameRGB, int width, int height, int index, int bpp*/)
{
#ifdef WIN32
    /*int nRet = m_currYuvTextOverlay->AddWatermark(m_codecCtx, m_frameYUV);
    if (0 != nRet)
        MediaInfo("%s %d playback AddWatemark fail\n", __FUNCTION__, __FUNCTION__, __LINE__);*/
    //反转图像 ，否则生成的图像是上下调到的
    m_frameYUV->data[0] += m_frameYUV->linesize[0] * (m_codecCtx->height - 1);
    m_frameYUV->linesize[0] *= -1;
    m_frameYUV->data[1] += m_frameYUV->linesize[1] * (m_codecCtx->height / 2 - 1);
    m_frameYUV->linesize[1] *= -1;
    m_frameYUV->data[2] += m_frameYUV->linesize[2] * (m_codecCtx->height / 2 - 1);
    m_frameYUV->linesize[2] *= -1;

    int bpp = 32;
    if (m_nWidth != m_codecCtx->width || m_nHeight != m_codecCtx->height)
    {
        m_nWidth = m_codecCtx->width;
        m_nHeight = m_codecCtx->height;
        if (m_swsCtx)
        {
            sws_freeContext(m_swsCtx);
            av_free(m_swsCtx);
            m_swsCtx = NULL;
        }
    }

    if (NULL == m_swsCtx)
        m_swsCtx = sws_getContext(m_nWidth, m_nHeight, m_codecCtx->pix_fmt, m_nWidth, m_nHeight, AV_PIX_FMT_RGB32, SWS_POINT, NULL, NULL, NULL);

    char* bmpBuff = new char[m_nWidth * m_nHeight * 4];
    uint8_t* rgb_src[3] = {(uint8_t*)bmpBuff, NULL, NULL};
    int rgb_stride[3] = { 4 * m_codecCtx->width, 0, 0};

    int nRet = sws_scale(m_swsCtx, m_frameYUV->data, m_frameYUV->linesize, 0, m_codecCtx->height, rgb_src, rgb_stride);

    BITMAPFILEHEADER bmpheader;
    BITMAPINFOHEADER bmpinfo;
    FILE* pf = fopen(m_szSnapshotFile, "wb+");
    if ( pf == NULL )
    {
        delete [] bmpBuff;
        m_nSnapshotRet = USR_ERR_FILE_OPEN_FAILED;
        return;
    }

    bmpheader.bfType = 0x4d42;
    bmpheader.bfReserved1 = 0;
    bmpheader.bfReserved2 = 0;
    bmpheader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
    bmpheader.bfSize = bmpheader.bfOffBits + m_nWidth * m_nHeight * bpp / 8;

    bmpinfo.biSize = sizeof(BITMAPINFOHEADER);
    bmpinfo.biWidth = m_nWidth;
    bmpinfo.biHeight = m_nHeight;
    bmpinfo.biPlanes = 1;
    bmpinfo.biBitCount = bpp;
    bmpinfo.biCompression = BI_RGB;
    bmpinfo.biSizeImage = (m_nWidth * bpp + 31) / 32 * 4 * m_nHeight;
    bmpinfo.biXPelsPerMeter = 100;
    bmpinfo.biYPelsPerMeter = 100;
    bmpinfo.biClrUsed = 0;
    bmpinfo.biClrImportant = 0;

    fwrite(&bmpheader, sizeof(bmpheader), 1, pf);
    fwrite(&bmpinfo, sizeof(bmpinfo), 1, pf);
    fwrite(bmpBuff, m_nWidth * m_nHeight * bpp / 8, 1, pf);

    fclose(pf);
    delete [] bmpBuff;
    m_nSnapshotRet = USR_SUCCESS;
#else
    m_nSnapshotRet = USR_ERR_SYS_NOT_SUPPORT;
#endif
}

void USRPlayer::SaveAsJPEG(AVFrame* frame)
{
    //av_register_all();
    AVPacket pkt;
    bool bNewPkt = false;
    AVCodecContext* pCodecCtx = NULL;
    AVFormatContext* pFormatCtx = NULL;
    int nRet = USR_SUCCESS;
    std::string strOperation;
    do
    {
        // 分配AVFormatContext对象
        pFormatCtx = avformat_alloc_context();

        // 设置输出文件格式
        pFormatCtx->oformat = av_guess_format("mjpeg", NULL, NULL);
        // 创建并初始化一个和该url相关的AVIOContext
        nRet = avio_open(&pFormatCtx->pb, m_szSnapshotFile, AVIO_FLAG_READ_WRITE);
        //pFormatCtx->pb = avio_alloc_context();//avio_context_free()
        if (0 > nRet)
        {
            strOperation = "avio_open";
            m_nSnapshotRet = USR_ERR_FILE_OPEN_FAILED;
            break;
        }

        m_nSnapshotRet = USR_ERR_SYS_TERMINATION;
        nRet = 0;

        // 构建一个新stream
        AVStream* pAVStream = avformat_new_stream(pFormatCtx, 0);
        if (pAVStream == NULL)
        {
            strOperation = "avformat_new_stream";
            break;
        }

        av_dump_format(pFormatCtx, 0, m_szSnapshotFile, 1);

        // 查找解码器
        AVCodec* pCodec = avcodec_find_encoder(pFormatCtx->oformat->video_codec);
        if (!pCodec)
        {
            strOperation = "avcodec_find_encoder codec:";
            strOperation.append(std::to_string(pFormatCtx->oformat->video_codec));
            break;
        }

        // 设置pCodecCtx的解码器为pCodec
        pCodecCtx = avcodec_alloc_context3(pCodec);
        pCodecCtx->codec_id = pFormatCtx->oformat->video_codec;
        pCodecCtx->codec_type = AVMEDIA_TYPE_VIDEO;
        pCodecCtx->pix_fmt = AV_PIX_FMT_YUVJ420P;
        pCodecCtx->width = m_codecCtx->width;
        pCodecCtx->height = m_codecCtx->height;
        pCodecCtx->time_base.num = 1;
        pCodecCtx->time_base.den = 25;
        pCodecCtx->qcompress = 1.0; //默认质量0.5，这里改成成1.0，按最好质量保存
        nRet = avcodec_open2(pCodecCtx, pCodec, NULL);
        if ( nRet < 0 )
        {
            strOperation = "avcodec_open2";
            break;
        }
        avcodec_parameters_from_context(pFormatCtx->streams[0]->codecpar, pCodecCtx);
        //Write Header
        avformat_write_header(pFormatCtx, NULL);

        int y_size = pCodecCtx->width * pCodecCtx->height;

        //Encode
        // 给AVPacket分配足够大的空间
        nRet = av_new_packet(&pkt, y_size * 3);
        if ( USR_SUCCESS != nRet)
        {
            strOperation = "av_new_packet";
            break;
        }
        bNewPkt = true;
        m_ImageYuvTextOverlay.AddWatermark(pCodecCtx, frame);
        nRet = avcodec_send_frame(pCodecCtx, frame);
        if ( USR_SUCCESS != nRet)
        {
            strOperation = "avcodec_send_frame";
            break;
        }

        nRet = avcodec_receive_packet(pCodecCtx, &pkt);
        if (USR_SUCCESS != nRet)
        {
            strOperation = "avcodec_receive_packet";
            break;
        }

        nRet = av_write_frame(pFormatCtx, &pkt);
        if ( nRet < 0 )
        {
            strOperation = "av_write_frame";
            break;
        }

        //Write Trailer
        nRet = av_write_trailer(pFormatCtx);
        if (nRet < 0)
        {
            strOperation = "av_write_trailer";
            break;
        }

        m_nSnapshotRet = USR_SUCCESS;
    }
    while (0);

    //记录错误日志
    if (USR_SUCCESS != m_nSnapshotRet)
    {
        if (0 == nRet)
            MediaInfo("%s %u/%u %s failed.\n", __FUNCTION__, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, strOperation.c_str());
        else
        {
            char szErr[AV_ERROR_MAX_STRING_SIZE] = { 0 };
            av_make_error_string(szErr, AV_ERROR_MAX_STRING_SIZE, nRet);
            MediaInfo("%s %u/%u %s failed:%d %s\n", __FUNCTION__,
                      m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, strOperation.c_str(), nRet, szErr);
        }
    }

    if (bNewPkt)
        av_packet_unref(&pkt);

    if (pCodecCtx)
    {
        avcodec_close(pCodecCtx);
        avcodec_free_context(&pCodecCtx);
    }
    if (pFormatCtx)
    {
        if (pFormatCtx->pb)
            avio_close(pFormatCtx->pb);

        avformat_free_context(pFormatCtx);
    }
}

#ifdef WIN32
int GetFilterTextIndex(int filterType)
{
    switch (filterType)
    {
    case Srod_Filter_HEADER:
        return 0;
    case Srod_Filter_BODY:
        return 1;
    case Srod_Filter_TAIL:
        return 2;
    }
    return -1;
}
int USRPlayer::SetFilterText(SrodFilterType filterType, SrodFilterFont* font, SrodFilterText* parrText, int size, int showFrameCnt)
{
    int nIndex = GetFilterTextIndex(filterType);
    if (0 > nIndex)
        return USR_ERR_SYS_BAD_PARAM;

    LOCK_UNSMUTEX(m_mutex);
    YuvTextOverlay* textOverlay = m_arrYuvTextOverlay[nIndex];
    if (NULL == textOverlay)
    {
        textOverlay = new YuvTextOverlay();
        int nRet = textOverlay->SetFilter(font, parrText, size, showFrameCnt);
        if (USR_SUCCESS != nRet)
        {
            delete textOverlay;
            return nRet;
        }
        textOverlay->SetType(filterType);
        if (NULL != m_currYuvTextOverlay)
        {
            if (filterType == m_currYuvTextOverlay->GetType())
                m_currYuvTextOverlay = textOverlay;
        }
        else
        {
            if (Srod_Filter_BODY == filterType)
                m_currYuvTextOverlay = textOverlay;
        }
        YuvTextOverlay* tmpTextOverlay = m_arrYuvTextOverlay[nIndex];
        m_arrYuvTextOverlay[nIndex] = textOverlay;
        if (NULL != tmpTextOverlay)
            delete tmpTextOverlay;
    }
    else
        return textOverlay->ModifyText(filterType, font, parrText, size, showFrameCnt);


    return USR_SUCCESS;
}

int USRPlayer::SetImageFilters(SrodFilterFont* font, SrodFilterText* parrText, int size)
{
    int nRet = m_ImageYuvTextOverlay.SetImageFilter(font, parrText, size);
    if (0 != nRet)
    {
        MediaInfo("%s %d set image filter fail ret: %d\n", __FUNCTION__, __LINE__, nRet);
        return nRet;
    }
    return 0;
}

int USRPlayer::ModifyFilterText(SrodFilterType filterType, int textIndex, char* newText)
{
    int nIndex = GetFilterTextIndex(filterType);
    if (0 > nIndex)
        return USR_ERR_SYS_BAD_PARAM;

    LOCK_UNSMUTEX(m_mutex);
    YuvTextOverlay* textOverlay = m_arrYuvTextOverlay[nIndex];
    if (NULL == textOverlay)
        return USR_ERR_SYS_NOT_READY;

    return textOverlay->ModifyText(textIndex, newText);
}
int USRPlayer::DisableFilterText(SrodFilterType filterType, char disable)
{
    int nIndex = GetFilterTextIndex(filterType);
    if (0 > nIndex)
        return USR_ERR_SYS_BAD_PARAM;

    LOCK_UNSMUTEX(m_mutex);
    YuvTextOverlay* textOverlay = m_arrYuvTextOverlay[nIndex];
    if (NULL == textOverlay)
        return USR_ERR_SYS_NOT_READY;

    textOverlay->Disable(disable);
    return USR_SUCCESS;
}

void USRPlayer::SetCBRecordStatus(funcCBRecordStatus cbFunc, ulong dwUser)
{
    m_yuvH264Muxer.SetCBRecordStatus(cbFunc, dwUser);
}

int USRPlayer::StartRecord(const char* backupfile)
{
    do
    {
        LOCK_UNSMUTEX(m_mutex);
        if (NULL == m_currYuvTextOverlay)
            break;

        if (Srod_Filter_TAIL == m_currYuvTextOverlay->GetType())
        {
            if (m_currYuvTextOverlay->CheckOverlayCnt())
                return USR_ERR_SYS_SERVER_BUSY;
        }
        m_currYuvTextOverlay->MakeZero();
    }
    while (0);

    YuvTextOverlay* textOverlay = m_arrYuvTextOverlay[0];
    if (NULL == textOverlay)
        return USR_SUCCESS;

    if (textOverlay->CheckOverlayCnt())
        return USR_SUCCESS;

    textOverlay->Recount();

    LOCK_UNSMUTEX(m_mutex);
    m_yuvH264Muxer.SetRecordFile(backupfile);
    m_yuvH264Muxer.StartRecordPipe();
    m_yuvH264Muxer.SetRecordFlag(1);
    m_currYuvTextOverlay = textOverlay;
    return USR_SUCCESS;
}

int USRPlayer::PauseRecord(char pause)
{
    LOCK_UNSMUTEX(m_mutex);
    if (pause)
        m_yuvH264Muxer.SetRecordFlag(2);
    else
        m_yuvH264Muxer.SetRecordFlag(1);

    return USR_SUCCESS;
}

int USRPlayer::StopRecord(int forceStop)
{
    m_nSPDFrameRate = 0;
    {
        //当前字幕叠加计数归零
        LOCK_UNSMUTEX(m_mutex);
        if (m_currYuvTextOverlay)
            m_currYuvTextOverlay->MakeZero();
    }

    //强制停止
    if (forceStop)
    {
        m_yuvH264Muxer.SetRecordFlag(0);
        m_yuvH264Muxer.CloseMp4();
        return USR_SUCCESS;
    }

    //准备录制片尾
    YuvTextOverlay* textOverlay = m_arrYuvTextOverlay[2];
    if (NULL == textOverlay)
    {
        //片尾未设置
        m_yuvH264Muxer.SetRecordFlag(0);
        m_yuvH264Muxer.CloseMp4();
        return USR_SUCCESS;
    }

    //片尾未启用
    if (textOverlay->CheckOverlayCnt())
    {
        m_yuvH264Muxer.SetRecordFlag(0);
        m_yuvH264Muxer.CloseMp4();
        return USR_SUCCESS;
    }

    //片尾重新计数
    textOverlay->Recount();

    //暂停状态改为录像状态
    if (2 == m_yuvH264Muxer.GetRecordFlag())
        m_yuvH264Muxer.SetRecordFlag(1);

    //设置片尾
    LOCK_UNSMUTEX(m_mutex);
    m_currYuvTextOverlay = textOverlay;

    return USR_SUCCESS;
}

void USRPlayer::SetBackupFile(const char* backupfile)
{
    m_FFmpeg2Mp4.SetBackupFile(backupfile);
}

void USRPlayer::StopplayBackup()
{
    m_nLastTimestamp = 0;
    m_nLastTdiff = 0;
    m_nCurrTdiff = 0;
    m_nSameFRcnt = 0;
    m_FFmpeg2Mp4.StopBackup();
    m_FFmpeg2Mp4.DeleteMp4();
}
#endif