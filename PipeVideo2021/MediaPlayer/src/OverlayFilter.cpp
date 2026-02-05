#include "OverlayFilter.h"
extern "C" {
#include "libavfilter/buffersink.h"
#include "libavfilter/buffersrc.h"
#include "libavutil/opt.h"
}
#include "SrodPipeVideoDefine.pb.h"
#include "SrodError.pb.h"
#include "logger.h"
#include "windows.h"
#include "iostream"
#include "string"
#include "codecvt"
#include <sstream>

OverlayFilter::OverlayFilter(VideoOsd_Ptr p_osd)
    : m_videoOSD(p_osd)
    , m_nOverlayCnt(0)
    , m_bDisable(false)
    , m_frameOut(nullptr)
{
}

OverlayFilter::~OverlayFilter(void)
{
    //log("./player.log", "%s %d %s\n", __FUNCTION__, __LINE__, "release OverlayFilter");
}

void OverlayFilter::setOsdType(Srod::PipeVideo::VIDEO_OSD_TYPE p_type)
{
    m_OSDType = p_type;
}

int OverlayFilter::getOsdType()
{
    return m_OSDType;
}

void OverlayFilter::disable(bool p_disable)
{
    m_bDisable = p_disable;
}

int OverlayFilter::modifyOSD(const char* p_osdName, const char* p_newText)
{
    if (NULL == m_frameOut)
        return Srod::Error::SROD_ERR_SUCCESS;
    /*{
        auto osds = m_videoOSD->mutable_osds();
        auto iter = osds->find(p_osdName);
        if (osds->end() == iter)
            return Srod::Error::SROD_ERR_NOT_FOUND;
        iter->second.set_text(p_newText);
        return Srod::Error::SROD_ERR_SUCCESS;
    }*/
    std::string osdTitle = p_osdName;
    std::string osdVal = p_newText;
    std::stringstream sstr1(osdTitle);
    std::stringstream sstr2(osdVal);
    std::string title = "";
    std::string val = "";
    while (getline(sstr1, title, ','))
    {
        getline(sstr2, val, ',');
        auto iter = m_indexMap.find(title.c_str());
        if (m_indexMap.end() == iter)
            continue;
        int index = iter->second + 2;
        if (index >= m_filterGraph->nb_filters)
            continue;
        char data[256] = { 0 };
        AVFilterContext* filter_ctx1 = m_filterGraph->filters[index];
        //av_opt_get(filter_ctx1->priv, "text", 0, (uint8_t**)&data);
        av_opt_set(filter_ctx1->priv, "text", val.c_str(), 0);
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

void OverlayFilter::recount(int p_frameRate)
{
    int effective = 0;
    if (m_OSDType == Srod::PipeVideo::VIDEO_OSD_TYPE_TITLES)
        effective = m_videoOSD->head_effective();
    else if (m_OSDType == Srod::PipeVideo::VIDEO_OSD_TYPE_VIDEO)
        effective = m_videoOSD->body_effective();
    else if (m_OSDType == Srod::PipeVideo::VIDEO_OSD_TYPE_TRAILER)
        effective = m_videoOSD->tail_effective();
    m_nOverlayCnt = effective * p_frameRate;
}

bool OverlayFilter::checkOverlayCnt()
{
    if (Srod::PipeVideo::VIDEO_OSD_TYPE_VIDEO == m_OSDType)
        return true;

    if (m_bDisable)
        return true;

    if (m_nOverlayCnt > 0)
        return true;

    return false;
}

void OverlayFilter::makeZero()
{
    m_nOverlayCnt = 0;
}

int OverlayFilter::init(AVFrame* p_srcFrame)
{
    int nPos = 0;

    //avfilter_register_all();

#if 0
   // av_log_set_level(AV_LOG_DEBUG);
   // av_log_set_flags(AV_LOG_SKIP_REPEATED);
   // av_log_set_callback(libffmpeg_log_callback);
#endif

    char args[512] = {0};
    const AVFilter* buffersrc  = avfilter_get_by_name("buffer");
    const AVFilter* buffersink = avfilter_get_by_name("buffersink");
    AVFilterInOut* outputs = avfilter_inout_alloc();
    AVFilterInOut* inputs  = avfilter_inout_alloc();
    static enum AVPixelFormat pix_fmts[] = { AV_PIX_FMT_YUV420P, AV_PIX_FMT_NONE };
    AVBufferSinkParams* buffersink_params;

    m_filterGraph = avfilter_graph_alloc();

    /* buffer video source: the decoded frames from the decoder will be inserted here. */
    snprintf(args, sizeof(args), "video_size=%dx%d:pix_fmt=%d:time_base=%d/%d:pixel_aspect=%d/%d",
             p_srcFrame->width, p_srcFrame->height, p_srcFrame->format, 1, 25, 1, 1);

    int ret = avfilter_graph_create_filter(&m_filterCtxSrc, buffersrc, "in", args, NULL, m_filterGraph);
    if (ret < 0)
    {
        char errbuf[1024] = { 0 };
        int nLen = av_strerror(ret, errbuf, 1024);
        log("player.log", "%s %d avfilter_graph_create_filter %s args:%s\n", __FUNCTION__, __LINE__, errbuf, args);
        return ret;
    }

    /* buffer video sink: to terminate the filter chain. */
    buffersink_params = av_buffersink_params_alloc();
    buffersink_params->pixel_fmts = pix_fmts;
    ret = avfilter_graph_create_filter(&m_filterCtxSink, buffersink, "out", NULL, buffersink_params, m_filterGraph);
    av_free(buffersink_params);
    if (ret < 0)
    {
        char errbuf[1024] = { 0 };
        int nLen = av_strerror(ret, errbuf, 1024);
        log("player.log", "%s %d avfilter_graph_create_filter %s\n", __FUNCTION__, __LINE__, errbuf);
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
    auto osds = m_videoOSD->osds();
    Srod::PipeVideo::OsdFont font;
    if (m_OSDType == Srod::PipeVideo::VIDEO_OSD_TYPE_TITLES)
        font = m_videoOSD->head_font();
    else if (m_OSDType == Srod::PipeVideo::VIDEO_OSD_TYPE_VIDEO)
        font = m_videoOSD->body_font();
    else if (m_OSDType == Srod::PipeVideo::VIDEO_OSD_TYPE_TRAILER)
        font = m_videoOSD->tail_font();
    int index = 0;
    for (auto iter = osds.begin(); iter != osds.end(); ++iter)
    {
        auto osdField = iter->second;
        int enable = 1;
        if (m_OSDType == Srod::PipeVideo::VIDEO_OSD_TYPE_TITLES)
            enable = osdField.enable() & 0x01;
        else if (m_OSDType == Srod::PipeVideo::VIDEO_OSD_TYPE_VIDEO)
            enable = osdField.enable() & 0x02;
        else if (m_OSDType == Srod::PipeVideo::VIDEO_OSD_TYPE_TRAILER)
            enable = osdField.enable() & 0x04;
        if (enable == 0)
            continue;

        if (index)
            nPos += sprintf(filter_image_descr + nPos, "[t%d];[t%d]", index - 1, index - 1);

        nPos += sprintf(filter_image_descr + nPos, "drawtext=");
        if (!font.file().empty())
            nPos += sprintf(filter_image_descr + nPos, "fontfile=%s:fontcolor=#%s:fontsize=%d:",
                            font.file().c_str(), font.color().c_str(), font.size());
        Srod::PipeVideo::OSDPosition position;
        if (m_OSDType == Srod::PipeVideo::VIDEO_OSD_TYPE_TITLES)
            position = osdField.head_pos();
        else if (m_OSDType == Srod::PipeVideo::VIDEO_OSD_TYPE_VIDEO)
            position = osdField.body_pos();
        else if (m_OSDType == Srod::PipeVideo::VIDEO_OSD_TYPE_TRAILER)
            position = osdField.tail_pos();
        int nWidth, nHeight;
        float scaleW = position.x() / (m_OsdWidth + 0.0);
        float scaleH = position.y() / (m_OsdHeight + 0.0);
        nWidth = scaleW * p_srcFrame->width;
        nHeight = scaleH * p_srcFrame->height;

        if (Srod::PipeVideo::OSD_FIELD_TIME == osdField.type())
            nPos += sprintf(filter_image_descr + nPos, "text='%%{localtime}':x=%d:y=%d", nWidth, nHeight);
        else if (Srod::PipeVideo::OSD_FIELD_TEXT == osdField.type())
        {
            std::string head = osdField.text();
            //if (iter->first != "title")
            //    head += osdField.text();
            //log("player.log", "1 %s\n", head.c_str());
            apostrophe(head);
            //log("player.log", "2 %s\n", head.c_str());
            nPos += sprintf(filter_image_descr + nPos, "text=%s:x=%d:y=%d", head.c_str(), nWidth, nHeight);
            //nPos += sprintf(filter_image_descr + nPos, "text=%s:x=%d:y=%d:margin=%d", "ABCD1234\nABCD1234", nWidth, nHeight, 10);
        }
        m_indexMap.insert(std::make_pair(iter->first, index++));
    }
    nPos += sprintf(filter_image_descr + nPos, "[out]");

    if ((ret = avfilter_graph_parse_ptr(m_filterGraph, filter_image_descr, &inputs, &outputs, NULL)) < 0)
    {
        char errbuf[1024] = {0};
        int nLen = av_strerror(ret, errbuf, 1024);
        log("player.log", "%s %d %s\n", __FUNCTION__, __LINE__, errbuf);
        return ret;
    }

    if ((ret = avfilter_graph_config(m_filterGraph, NULL)) < 0)
    {
        char errbuf[1024] = {0};
        int nLen = av_strerror(ret, errbuf, 1024);
        log("player.log", "%s %d %s\n", __FUNCTION__, __LINE__, errbuf);
        return ret;
    }

    m_frameOut = av_frame_alloc();
    //av_image_fill_arrays(m_frameOut->data, m_frameOut->linesize, dstBuff, (AVPixelFormat)srcFrame->format, srcFrame->width, srcFrame->height, 1);

    for (int i = 0; i < m_filterGraph->nb_filters; i++)
    {
        AVFilterContext* filter_ctxn = m_filterGraph->filters[i];
        //log("player.log", "%s %d %2d %s\n", __FUNCTION__, __LINE__, i, filter_ctxn->name);
    }
    return 0;
}

void OverlayFilter::close()
{
    if (NULL == m_filterGraph)
        return;
    av_frame_free(&m_frameOut);
    avfilter_graph_free(&m_filterGraph);
    m_frameOut = NULL;
    m_filterGraph = NULL;
}

void OverlayFilter::overlay(AVFrame* p_srcFrame, unsigned char* p_dstBuff, AVFrame** p_dstFrame)
{
    *p_dstFrame = p_srcFrame;
    if (m_bDisable)
        return;

    if (NULL == m_frameOut)
        init(p_srcFrame);
    else
        av_frame_unref(m_frameOut);
    int nRet = av_buffersrc_add_frame_flags(m_filterCtxSrc, p_srcFrame, AV_BUFFERSRC_FLAG_KEEP_REF);
    if (nRet < 0)
    {
        char szErr[AV_ERROR_MAX_STRING_SIZE] = { 0 };
        av_make_error_string(szErr, AV_ERROR_MAX_STRING_SIZE, nRet);
        log("player.log", "%s %d err:%d %s\n", __FUNCTION__, __LINE__, nRet, szErr);
        return;
    }

    /* pull filtered pictures from the filtergraph */
    nRet = av_buffersink_get_frame(m_filterCtxSink, m_frameOut);
    if (nRet < 0)
    {
        char szErr[AV_ERROR_MAX_STRING_SIZE] = { 0 };
        av_make_error_string(szErr, AV_ERROR_MAX_STRING_SIZE, nRet);
        log("player.log", "%s %d err:%d %s\n", __FUNCTION__, __LINE__, nRet, szErr);
        return;
    }
    *p_dstFrame = m_frameOut;

    if (Srod::PipeVideo::VIDEO_OSD_TYPE_VIDEO == m_OSDType)
        return ;

    m_nOverlayCnt--;
    //av_frame_unref(frame_out);
}

void OverlayFilter::setWindow(int p_width, int p_height)
{
    m_OsdWidth = p_width;
    m_OsdHeight = p_height;
}

int OverlayFilter::apostrophe(std::string& p_test)
{
    /*
    字幕特殊英文字符转义规则
    \\[
    \\]
    \\,
    \\;
    \\\"
    \\\\:
    \\\\\
    \\\\\\'
    \\\\\\\\%
    */
    int srcLen = p_test.length();
    if (srcLen <= 0)
    {
        p_test.append("");
        return -1;
    }

    int i = 0;
    while (i < p_test.length())
    {
        if (p_test.at(i) == '\"')
        {
            p_test.replace(i, 1, "\\\"", 0, 2);
            i += 2;
        }
        else if (p_test.at(i) == ':')
        {
            p_test.replace(i, 1, "\\\\:", 0, 3);
            i += 3;
        }
        else if (p_test.at(i) == '\'')
        {
            p_test.replace(i, 1, "\\\\\\'", 0, 4);
            i += 4;
        }
        else if (p_test.at(i) == '%')
        {
            p_test.replace(i, 1, "\\\\\\\\%", 0, 5);
            i += 5;
        }
        else if (p_test.at(i) == ',')
        {
            p_test.replace(i, 1, "\\,", 0, 2);
            i += 2;
        }
        else if (p_test.at(i) == ';')
        {
            p_test.replace(i, 1, "\\;", 0, 2);
            i += 2;
        }
        else if (p_test.at(i) == '[')
        {
            p_test.replace(i, 1, "\\['", 0, 2);
            i += 2;
        }
        else if (p_test.at(i) == ']')
        {
            p_test.replace(i, 1, "\\]", 0, 2);
            i += 2;
        }
        else
            i++;
    }

    return 0;
}