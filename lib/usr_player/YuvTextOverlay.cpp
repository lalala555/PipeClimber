#include "YuvTextOverlay.h"
#include "TcUnsTime.h"
#include "USRError.h"
extern "C" {
#include "libavformat/avformat.h"
#include "libavfilter/avfilter.h"
#include "libavutil/opt.h"
#include "libavutil/imgutils.h"
#include "libavutil/error.h"
#include "libavutil/hwcontext.h"

#include "libavutil/avutil.h"
#include "libavutil/imgutils.h"
}
#include "UnsOutputDebug.h"
#include "TcUnsTime.h"
#include <vector>
#include "UnsIconv.h"

YuvTextOverlay::YuvTextOverlay()
{
    m_frameOut = NULL;
    m_filterCtxSink = NULL;
    m_filterCtxSrc = NULL;
    m_filterGraph = NULL;

    UNS_ZERO(m_filterFont);
    UNS_ZERO(m_ImageFilterfont);
    m_arrFilterText = NULL;
    m_nTextSize = 0;
    m_nImageTextSize = 0;
    m_nShowCnt = 0;
    m_nOverlayCnt = 0;
    m_overlayType = Srod_Filter_UNKNOWN;
    m_bDisable = false;
    m_pImageFiltergraph = nullptr;
    m_pImageBuffersink_ctx = nullptr;
    m_pImageBuffersrc_ctx = nullptr;
    m_pImageFilterText = NULL;
}
YuvTextOverlay::~YuvTextOverlay()
{
    if (NULL != m_arrFilterText)
    {
        delete [] m_arrFilterText;
        m_arrFilterText = NULL;
        m_nTextSize = 0;
    }
    Close();
    ReleaseWatermark();
}

void YuvTextOverlay::SetType(SrodFilterType type)
{
    m_overlayType = type;
}

int YuvTextOverlay::GetType()
{
    return m_overlayType;
}

int YuvTextOverlay::SetFilter(SrodFilterFont* font, SrodFilterText* parrText, int size, int showFrameCnt)
{
    if (NULL == font || NULL == parrText || 0 == size)
        return USR_ERR_SYS_NULL_POINTER;

    if (NULL != m_arrFilterText)
    {
        delete [] m_arrFilterText;
        m_arrFilterText = NULL;
        m_nTextSize = 0;
    }

    memcpy(&m_filterFont, font, sizeof(SrodFilterFont));
    m_arrFilterText = new SrodFilterText[sizeof(SrodFilterText) * size];
    memcpy(m_arrFilterText, parrText, sizeof(SrodFilterText) * size);
    m_nTextSize = size;
    m_nShowCnt = showFrameCnt;
    return USR_SUCCESS;
}

void YuvTextOverlay::Disable(bool disable)
{
    m_bDisable = disable;
}

int YuvTextOverlay::ModifyText(SrodFilterType filterType, SrodFilterFont* font, SrodFilterText* parrText, int size, int showFrameCnt)
{
    //if (filterType != m_overlayType || m_nTextSize != size)    //修改水印颜色等设置
    Close();
    SetType(filterType);
    SetFilter(font, parrText, size, showFrameCnt);
    /*
     for (int i = 0; i < size; ++i)
     {
         if (1 != parrText[i].nType)
             continue;
         ModifyText(i, parrText[i].szText);
         m_nShowCnt = showFrameCnt;
     }*/
    return USR_SUCCESS;
}

int YuvTextOverlay::ModifyText(int textIndex, char* newText)
{
    if (NULL == m_frameOut)
    {
        if (textIndex >= m_nTextSize)
            return USR_ERR_SYS_BAD_PARAM;
        strcpy(m_arrFilterText[textIndex].szText, newText);
        return USR_SUCCESS;
    }

    int index = textIndex + 2;
    if (index >= m_filterGraph->nb_filters)
        return USR_ERR_SYS_BAD_PARAM;

    AVFilterContext* filter_ctx1 = m_filterGraph->filters[index];
    av_opt_set(filter_ctx1->priv, "text", newText, 0);
    return USR_SUCCESS;
}

void YuvTextOverlay::Recount()
{
    m_nOverlayCnt = m_nShowCnt;
}

bool YuvTextOverlay::CheckOverlayCnt()
{
    if (Srod_Filter_BODY == m_overlayType)
        return true;

    if (m_bDisable)
        return true;

    if (m_nOverlayCnt > 0)
        return true;

    return false;
}

void YuvTextOverlay::MakeZero()
{
    m_nOverlayCnt = 0;
}

int YuvTextOverlay::Init(AVFrame* srcFrame, uchar* dstBuff)
{
    int nPos = 0;

    avfilter_register_all();

#if 0
    av_log_set_level(AV_LOG_DEBUG);
    av_log_set_flags(AV_LOG_SKIP_REPEATED);
    av_log_set_callback(libffmpeg_log_callback);
#endif

    char args[512];
    const AVFilter* buffersrc  = avfilter_get_by_name("buffer");
    const AVFilter* buffersink = avfilter_get_by_name("buffersink");
    AVFilterInOut* outputs = avfilter_inout_alloc();
    AVFilterInOut* inputs  = avfilter_inout_alloc();
    static enum AVPixelFormat pix_fmts[] = { AV_PIX_FMT_YUV420P, AV_PIX_FMT_NONE };
    AVBufferSinkParams* buffersink_params;

    m_filterGraph = avfilter_graph_alloc();

    /* buffer video source: the decoded frames from the decoder will be inserted here. */
    snprintf(args, sizeof(args), "video_size=%dx%d:pix_fmt=%d:time_base=%d/%d:pixel_aspect=%d/%d",
             srcFrame->width, srcFrame->height, srcFrame->format, 1, 25, 1, 1);

    int ret = avfilter_graph_create_filter(&m_filterCtxSrc, buffersrc, "in", args, NULL, m_filterGraph);
    if (ret < 0)
    {
        printf("Cannot create buffer source\n");
        return ret;
    }

    /* buffer video sink: to terminate the filter chain. */
    buffersink_params = av_buffersink_params_alloc();
    buffersink_params->pixel_fmts = pix_fmts;
    ret = avfilter_graph_create_filter(&m_filterCtxSink, buffersink, "out", NULL, buffersink_params, m_filterGraph);
    av_free(buffersink_params);
    if (ret < 0)
    {
        printf("Cannot create buffer sink\n");
        return ret;
    }

    /* Endpoints for the filter graph. */
    outputs->name       = av_strdup("in");
    outputs->filter_ctx = m_filterCtxSrc;
    outputs->pad_idx    = 0;
    outputs->next       = NULL;

    inputs->name       = av_strdup("out");
    inputs->filter_ctx = m_filterCtxSink;
    inputs->pad_idx    = 0;
    inputs->next       = NULL;

    char filter_image_descr[1024 * 5] = {0};
    nPos = 0;
    //nPos += sprintf(filter_image_descr + nPos, "[in]drawtext=fontfile=simfang.ttf:fontcolor=white:fontsize=30:text='%%{localtime}':x=w-tw:y=0[t1];[t1]drawtext=fontfile=simfang.ttf:fontcolor=white:fontsize=30:x=0:y=300:text='HelloWorld'[t2]");

    nPos += sprintf(filter_image_descr + nPos, "[in]");
    for (int i = 0; i < m_nTextSize; ++i)
    {
        if (i > 0)
            nPos += sprintf(filter_image_descr + nPos, "[t%d];[t%d]", i - 1, i - 1);

        SrodFilterText* filterText = &(m_arrFilterText[i]);
        if (0 == filterText->nType)
        {
            //nPos += sprintf(filter_image_descr + nPos, "drawtext=fontfile=%s:fontcolor=%s:fontsize=%d:text='%%{localtime}':x=w-tw:y=0",
            nPos += sprintf(filter_image_descr + nPos, "drawtext=fontfile=%s:fontcolor=%s:fontsize=%d:text='%%{localtime}':x=%d:y=%d",
                            m_filterFont.szFontFile, m_filterFont.szFontColor, m_filterFont.nFontSize, filterText->nX, filterText->nY);
        }
        else if (1 == filterText->nType)
        {
            nPos += sprintf(filter_image_descr + nPos, "drawtext=fontfile=%s:fontcolor=%s:fontsize=%d:text='%s':x=%d:y=%d",
                            m_filterFont.szFontFile, m_filterFont.szFontColor, m_filterFont.nFontSize,
                            filterText->szText, filterText->nX, filterText->nY);
        }
    }
    nPos += sprintf(filter_image_descr + nPos, "[out]");

    if ((ret = avfilter_graph_parse_ptr(m_filterGraph, filter_image_descr, &inputs, &outputs, NULL)) < 0)
    {
        char errbuf[1024] = {0};
        int nLen = av_strerror(ret, errbuf, 1024);
        unsOutputDebug("%s %d %s\n", __FUNCTION__, __LINE__, errbuf);
        return ret;
    }

    if ((ret = avfilter_graph_config(m_filterGraph, NULL)) < 0)
    {
        char errbuf[1024] = {0};
        int nLen = av_strerror(ret, errbuf, 1024);
        unsOutputDebug("%s %d %s\n", __FUNCTION__, __LINE__, errbuf);
        return ret;
    }

    m_frameOut = av_frame_alloc();
    //av_image_fill_arrays(m_frameOut->data, m_frameOut->linesize, dstBuff, (AVPixelFormat)srcFrame->format, srcFrame->width, srcFrame->height, 1);

    for (int i = 0; i < m_filterGraph->nb_filters; i++)
    {
        AVFilterContext* filter_ctxn = m_filterGraph->filters[i];
        unsOutputDebug("%s %d %2d %s\n", __FUNCTION__, __LINE__, i, filter_ctxn->name);
    }
    return 0;
}
void YuvTextOverlay::Overlay(AVFrame* srcFrame, uchar* dstBuff, AVFrame** dstFrame)
{
    *dstFrame = srcFrame;
    if (m_bDisable)
        return ;

    if (NULL == m_frameOut)
        Init(srcFrame, dstBuff);
    else
        av_frame_unref(m_frameOut);

    //int nRet = av_buffersrc_add_frame(m_filterCtxSrc, srcFrame);
    int nRet = av_buffersrc_add_frame_flags(m_filterCtxSrc, srcFrame, AV_BUFFERSRC_FLAG_KEEP_REF);
    if (nRet < 0)
    {
        char szErr[AV_ERROR_MAX_STRING_SIZE] = { 0 };
        av_make_error_string(szErr, AV_ERROR_MAX_STRING_SIZE, nRet);
        unsOutputDebug("%s %d err:%d %s\n", __FUNCTION__, __LINE__, nRet, szErr);
        return;
    }

    /* pull filtered pictures from the filtergraph */
    nRet = av_buffersink_get_frame(m_filterCtxSink, m_frameOut);
    if (nRet < 0)
    {
        char szErr[AV_ERROR_MAX_STRING_SIZE] = { 0 };
        av_make_error_string(szErr, AV_ERROR_MAX_STRING_SIZE, nRet);
        unsOutputDebug("%s %d err:%d %s\n", __FUNCTION__, __LINE__, nRet, szErr);
        return;
    }
    *dstFrame = m_frameOut;

    if (Srod_Filter_BODY == m_overlayType)
        return ;

    m_nOverlayCnt--;
    //av_frame_unref(frame_out);
}

void YuvTextOverlay::Close()
{
    if (NULL == m_filterGraph)
        return ;
    av_frame_free(&m_frameOut);
    avfilter_graph_free(&m_filterGraph);
    m_frameOut = NULL;
    m_filterGraph = NULL;
}


int YuvTextOverlay::InitFilter(AVCodecContext* codecContext)
{
    char args[512];
    int nRet = 0;

    const AVFilter* buffersrc = avfilter_get_by_name("buffer");
    const AVFilter* buffersink = avfilter_get_by_name("buffersink");
    AVFilterInOut* outputs = avfilter_inout_alloc();
    AVFilterInOut* inputs = avfilter_inout_alloc();
    char filters_descr[1024] = { 0 };
    int nPos = 0;

    nPos += sprintf(filters_descr + nPos, "[in]");
    for (int i = 0; i < m_nImageTextSize; i++)
    {
        if (i > 0)
            nPos += sprintf(filters_descr + nPos, "[t%d];[t%d]", i - 1, i - 1);

        SrodFilterText* filterText = &(m_pImageFilterText[i]);
        char temp[450] = { 0 };
        UnsIconv::GB2312ToUTF8(filterText->szText, temp);
        //拉伸 "scale=iw*2:ih*2" 透明度 white@0.5
        nPos += sprintf(filters_descr + nPos, "drawtext=fontfile=%s:fontcolor=%s:fontsize=%d:text='%s':x=%d:y=%d", m_ImageFilterfont.szFontFile,
                        m_ImageFilterfont.szFontColor, m_ImageFilterfont.nFontSize, temp, filterText->nX, filterText->nY);
    }
    nPos += sprintf(filters_descr + nPos, "[out]");

    enum AVPixelFormat pix_fmts[] = { AV_PIX_FMT_YUV420P, AV_PIX_FMT_NONE };

    m_pImageFiltergraph = avfilter_graph_alloc();
    if (!outputs || !inputs || !m_pImageFiltergraph)
    {
        nRet = AVERROR(ENOMEM);
        return nRet;
    }

    /* buffer video source: the decoded frames from the decoder will be inserted here. */
    sprintf_s(args, sizeof(args),
              "video_size=%dx%d:pix_fmt=%d:time_base=%d/%d:pixel_aspect=%d/%d",
              codecContext->width, codecContext->height, codecContext->pix_fmt,
              codecContext->time_base.num, codecContext->time_base.den,
              codecContext->sample_aspect_ratio.num, codecContext->sample_aspect_ratio.den);

    nRet = avfilter_graph_create_filter(&m_pImageBuffersrc_ctx, buffersrc, "in",
                                        args, NULL, m_pImageFiltergraph);
    if (nRet < 0)
    {
        unsOutputDebug("%s %d Cannot create buffer source\n", __FUNCTION__, __LINE__);
        return nRet;
    }

    /* buffer video sink: to terminate the filter chain. */
    nRet = avfilter_graph_create_filter(&m_pImageBuffersink_ctx, buffersink, "out",
                                        NULL, NULL, m_pImageFiltergraph);
    if (nRet < 0)
    {
        unsOutputDebug("%s %d Cannot create buffer sink\n", __FUNCTION__, __LINE__);
        return nRet;
    }

    nRet = av_opt_set_int_list(m_pImageBuffersink_ctx, "pix_fmts", pix_fmts,
                               AV_PIX_FMT_YUV420P, AV_OPT_SEARCH_CHILDREN);
    if (nRet < 0)
    {
        unsOutputDebug("%s %d Cannot set output pixel format\n", __FUNCTION__, __LINE__);
        return nRet;
    }

    /* Endpoints for the filter graph. */
    outputs->name = av_strdup("in");
    outputs->filter_ctx = m_pImageBuffersrc_ctx;
    outputs->pad_idx = 0;
    outputs->next = NULL;

    inputs->name = av_strdup("out");
    inputs->filter_ctx = m_pImageBuffersink_ctx;
    inputs->pad_idx = 0;
    inputs->next = NULL;
    if ((nRet = avfilter_graph_parse_ptr(m_pImageFiltergraph, filters_descr,
                                         &inputs, &outputs, NULL)) < 0)
    {
        unsOutputDebug("%s %d avfilter_graph_parse_ptr failed\n", __FUNCTION__, __LINE__);
        return nRet;
    }


    if ((nRet = avfilter_graph_config(m_pImageFiltergraph, NULL)) < 0)
    {
        unsOutputDebug("%s %d avfilter_graph_config failed\n", __FUNCTION__, __LINE__);
        return nRet;
    }

    avfilter_inout_free(&inputs);
    avfilter_inout_free(&outputs);
    return USR_SUCCESS;
}

int YuvTextOverlay::AddWatermark(AVCodecContext* CodecCtx, AVFrame* frame)
{
    if (NULL == &m_ImageFilterfont || NULL == m_pImageFilterText || 0 == m_nImageTextSize)
        return USR_ERR_SYS_NULL_POINTER;

    int nRet;
    nRet = InitFilter(CodecCtx);

    nRet = av_buffersrc_add_frame_flags(m_pImageBuffersrc_ctx, frame, AV_BUFFERSRC_FLAG_KEEP_REF);
    if (nRet < 0)
    {
        unsOutputDebug("%s %d Error while feeding the filtergraph\n", __FUNCTION__, __LINE__);
        return -1;
    }
    nRet = av_buffersink_get_frame(m_pImageBuffersink_ctx, frame);
    if (nRet == AVERROR(EAGAIN) || nRet == AVERROR_EOF)
        return nRet;
    if (nRet < 0)
        return -1;
    ReleaseWatermark();
    return 0;
}

int YuvTextOverlay::SetImageFilter(SrodFilterFont* font, SrodFilterText* parrText, int size)
{
    if (NULL == font || NULL == parrText || 0 == size)
        return USR_ERR_SYS_NULL_POINTER;

    if (NULL != m_pImageFilterText)
    {
        delete[] m_pImageFilterText;
        m_pImageFilterText = NULL;
        m_nImageTextSize = 0;
    }

    memcpy(&m_ImageFilterfont, font, sizeof(SrodFilterFont));
    m_pImageFilterText = new SrodFilterText[sizeof(SrodFilterText) * size];
    memcpy(m_pImageFilterText, parrText, sizeof(SrodFilterText) * size);
    m_nImageTextSize = size;
    return USR_SUCCESS;
}

void YuvTextOverlay::ReleaseWatermark()
{
    if (NULL != m_pImageFilterText)
    {
        delete[] m_pImageFilterText;
        m_pImageFilterText = NULL;
        m_nImageTextSize = 0;
    }

    if (NULL == m_pImageFiltergraph)
        return;
    avfilter_graph_free(&m_pImageFiltergraph);
    m_pImageFiltergraph = NULL;
}