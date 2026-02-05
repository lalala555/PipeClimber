#ifndef _YUV_TEXT_OVERLAY_H_
#define _YUV_TEXT_OVERLAY_H_

extern "C" {
#include "libavcodec/avcodec.h"
#include "libswscale/swscale.h"
#include "libavformat/avformat.h"

    //#include "libavfilter/avfiltergraph.h"
#include "libavfilter/buffersink.h"
#include "libavfilter/buffersrc.h"
}
#include "UsrDomain.h"
#include <string>

class YuvTextOverlay
{
public:
    YuvTextOverlay();
    ~YuvTextOverlay();

    void SetType(SrodFilterType type);
    int GetType();
    int SetFilter(SrodFilterFont* font, SrodFilterText* parrText, int size, int showFrameCnt);
    void Disable(bool disable);
    int ModifyText(SrodFilterType filterType, SrodFilterFont* font, SrodFilterText* parrText, int size, int showFrameCnt);
    int ModifyText(int textIndex, char* newText);
    //void SetFrameBuff(unsigned char* buff);

    void Recount();
    bool CheckOverlayCnt();
    void MakeZero();

    int Init(AVFrame* srcFrame, uchar* dstBuff);
    void Overlay(AVFrame* srcFrame, uchar* dstBuff, AVFrame** dstFrame);
    void Close();

    int AddWatermark(AVCodecContext* ocmt, AVFrame* frame);
    int SetImageFilter(SrodFilterFont* font, SrodFilterText* parrText, int size);

private:
    int InitFilter(AVCodecContext* codecContext);
    void ReleaseWatermark();

    SrodFilterType      m_overlayType;
    SrodFilterFont      m_filterFont;
    SrodFilterText*     m_arrFilterText;
    bool                m_bDisable;
    int                 m_nTextSize;
    int                 m_nShowCnt;

    int                        m_nOverlayCnt;

    AVFrame*                   m_frameOut;
    AVFilterContext*           m_filterCtxSink;
    AVFilterContext*           m_filterCtxSrc;
    AVFilterGraph*             m_filterGraph;

    AVFilterGraph*             m_pImageFiltergraph;
    AVFilterContext*           m_pImageBuffersink_ctx;
    AVFilterContext*           m_pImageBuffersrc_ctx;
    SrodFilterFont             m_ImageFilterfont;
    SrodFilterText*            m_pImageFilterText;
    int                        m_nImageTextSize;
};

#endif //_YUV_TEXT_OVERLAY_H_

