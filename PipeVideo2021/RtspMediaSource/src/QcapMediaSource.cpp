#include "QcapMediaSource.h"
#include <string.h>
#include "SrodError.pb.h"
#include "MediaFactory.h"
#include "PropertyFactory.h"
#include "logger.h"
#include <memory>

void* QcapMediaSource::m_videoDevice = nullptr;
bool flag = true;               // 初始时首先进回调，然后进线程渲染
std::condition_variable cv;
//void PropertyFactory::ClearInstance()
//{
//    if (m_Obj != nullptr)
//    {
//        delete m_Obj;
//        m_Obj = nullptr;
//    }
//    if (m_Instance != nullptr)
//    {
//        delete m_Instance;
//        m_Instance = nullptr;
//    }
//}

IMediaSource* MediaFactory::createQcapSource()
{
    return new QcapMediaSource();
}

QcapMediaSource::QcapMediaSource(void)
{

    m_streamlist.clear();
    m_open = true;
}

QcapMediaSource::~QcapMediaSource(void)
{
    /*if (m_videoDevice != nullptr)
    {
    	QCAP_DESTROY(m_videoDevice);
    	m_videoDevice = nullptr;
    }*/
}

int QcapMediaSource::init(const char* p_url, const char* p_user, const char* p_pwd, int p_streamID)
{
    CoInitialize(nullptr);
    char dvsName[32] = "MZ0380 PCI";
    int nRet = QCAP_CREATE(dvsName, 0, 0, &m_videoDevice, FALSE, FALSE);
    if (QCAP_RS_SUCCESSFUL != nRet)
    {
        log("media.log", "%s %d open:%s ret:%d\n", __FILE__, __LINE__, "QCAP_CREATE", nRet);
        return Srod::Error::SROD_ERR_NOT_READY;
    }
    memset(&m_frame, 0, sizeof(SrodFrame));
    //m_frame._head._dvsID[8];      //设备ID
    m_frame._head._channelID = 1;     //视频通道号
    m_frame._head._streamID = 0;      //流编号
    m_frame._head._streamType = STREAM_VIDEO;    //流类型，TeStreamType
    m_frame._head._encodingType = ENCODING_YV12;  //编码格式,TeEncoderType
    m_frame._head._sequenceId = 0;    //数据帧序号
    m_frame._head._frameType = FRAME_I;     //数据帧类型,TeFrameType
    m_frame._head._frameRate = 25;     //帧率
    m_frame._head._imageWidth = 1920;    //视频宽度
    m_frame._head._imageHeight = 1080;   //视频高度
    //m_frame._head._timestamp;     //数据采集时间戳，单位为毫秒
    //m_frame._head._frameLen;      //数据有效长度
    QCAP_REGISTER_SIGNAL_REMOVED_CALLBACK(m_videoDevice, &QcapMediaSource::callbackRemovesignal, this);
    nRet = QCAP_SET_VIDEO_DEFAULT_OUTPUT_FORMAT(m_videoDevice, QCAP_COLORSPACE_TYPE_YV12/*QCAP_COLORSPACE_TYEP_I420*/, 1920, 1080, false, 25);
    if (QCAP_RS_SUCCESSFUL != nRet)
    {
        log("media.log", "%s %d open:%s ret:%d\n", __FILE__, __LINE__, "QCAP_SET_VIDEO_DEFAULT_OUTPUT_FORMAT", nRet);
        return Srod::Error::SROD_ERR_NOT_READY;
    }
    nRet = QCAP_REGISTER_VIDEO_PREVIEW_CALLBACK(m_videoDevice, &QcapMediaSource::callbackVideoPreview, this);
    if (QCAP_RS_SUCCESSFUL != nRet)
    {
        log("media.log", "%s %d open:%s ret:%d\n", __FILE__, __LINE__, "QCAP_REGISTER_VIDEO_PREVIEW_CALLBACK", nRet);
        return Srod::Error::SROD_ERR_NOT_READY;
    }

    log("media.log", "%s %d open:%s Success\n", __FILE__, __LINE__, "init");
    return Srod::Error::SROD_ERR_SUCCESS;
}

void QcapMediaSource::uninit()
{
    if (m_videoDevice != nullptr)
    {
        QCAP_DESTROY(m_videoDevice);
        m_videoDevice = nullptr;
        CoUninitialize();
    }
}

int QcapMediaSource::openStream(CallbackFrame p_cbFrame, CallbackRemovesignal p_cbRemoveSignal, void* p_dwUser)
{
    if (m_streamlist.size() > 1)
        m_streamlist.pop_back();
    StreamInfo info;
    info.m_cbFrame = p_cbFrame;
    info.m_cbRemoveSignal = p_cbRemoveSignal;
    info.m_dwUser = p_dwUser;
    m_streamlist.push_back(info);
#if W_QCAP
    m_pf = fopen("test.yuv", "wb");
    m_nCnt = 10;
#endif
#if R_QCAP
    m_pf = nullptr;
    m_bRun = true;
    m_thread = std::make_shared<std::thread>(std::bind(&QcapMediaSource::run, this));
#endif
    if (!m_open)
        return Srod::Error::SROD_ERR_SUCCESS;

    int nRet = QCAP_RUN(m_videoDevice);
    if (QCAP_RS_SUCCESSFUL != nRet)
    {
        return Srod::Error::SROD_ERR_NOT_READY;
        log("media.log", "%s %d oper:%s fail\n", __FILE__, __LINE__, "QCAP_RUN");
    }
    m_open = false;
    m_thread = std::make_shared<std::thread>(&QcapMediaSource::doThread, this);
    m_thread->detach();
    //log("media.log", "%s %d oper:%s Success\n", __FILE__, __LINE__, "QCAP_RUN");
    return Srod::Error::SROD_ERR_SUCCESS;
}

int QcapMediaSource::closeStream(void* p_playHandle)
{
#if R_QCAP
    m_bRun = false;
#endif

    if (m_streamlist.size() > 0)
        m_streamlist.pop_back();
    if (m_streamlist.size() == 0)
    {
        flag = true;
        m_isFinish = true;
        QCAP_STOP(m_videoDevice);
        m_open = true;
        m_isStop = true;
    }


#if W_QCAP
    fclose(m_pf);
#endif
    return Srod::Error::SROD_ERR_SUCCESS;
}

bool QcapMediaSource::SetVideoMirrorSource(const int type)
{
    if (m_videoDevice == nullptr)
        return false;
    bool bHorizontalState, bVerticallyState;
    if (type == 0)
    {
        bHorizontalState = true;
        bVerticallyState = true;
        //244,竖直翻转，245，水平翻转
        int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_videoDevice, 244, 0x00000001);
        int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_videoDevice, 245, 0x00000001);
    }
    else if (type == 1)
    {
        bHorizontalState = false;
        bVerticallyState = true;
        int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_videoDevice, 244, 0x00000001);
        int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_videoDevice, 245, 0x00000000);
    }
    else if (type == 2)
    {
        bHorizontalState = true;
        bVerticallyState = false;
        int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_videoDevice, 244, 0x00000000);
        int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_videoDevice, 245, 0x00000001);
    }
    else if (type == 3)
    {
        bHorizontalState = false;
        bVerticallyState = false;
        int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_videoDevice, 244, 0x00000000);
        int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_videoDevice, 245, 0x00000000);
    }
    //int ret = QCAP_SET_VIDEO_MIRROR(m_videoDevice, bHorizontalState, bVerticallyState);
    //BOOL bHorizontalMirror, bVerticalMirror;
    //QCAP_GET_VIDEO_MIRROR(m_videoDevice, &bHorizontalMirror, &bVerticalMirror);

    //if (ret != QCAP_RS_SUCCESSFUL)
    //return false;
    return true;
}
//
//bool QcapMediaSource::GetVideoProperty(int& brightness, int& contrast, int& hue, int& saturation, int& sharpness)
//{
//    if (m_videoDevice == nullptr)
//        return false;
//    QCAP_GET_VIDEO_BRIGHTNESS(m_videoDevice, (ULONG*)&brightness);
//    QCAP_GET_VIDEO_CONTRAST(m_videoDevice, (ULONG*)&contrast);
//    QCAP_GET_VIDEO_HUE(m_videoDevice, (ULONG*)&hue);
//    QCAP_GET_VIDEO_SATURATION(m_videoDevice, (ULONG*)&saturation);
//    QCAP_GET_VIDEO_SHARPNESS(m_videoDevice, (ULONG*)&sharpness);
//    brightness /= 2.5;
//    contrast /= 2.5;
//    hue /= 2.5;
//    sharpness /= 2.5;
//    saturation /= 2.5;
//    return true;
//}
//
//bool QcapMediaSource::SetVideoProperty(const int brightness, const int contrast, const int hue, const int saturation, const int sharpness)
//{
//    if (m_videoDevice == nullptr)
//        return false;
//    QCAP_SET_VIDEO_BRIGHTNESS(m_videoDevice, brightness * 2.5);
//    QCAP_SET_VIDEO_CONTRAST(m_videoDevice, contrast * 2.5);
//    QCAP_SET_VIDEO_HUE(m_videoDevice, hue * 2.5);
//    QCAP_SET_VIDEO_SATURATION(m_videoDevice, saturation * 2.5);
//    QCAP_SET_VIDEO_SHARPNESS(m_videoDevice, sharpness * 2.5);
//    return true;
//}
//bool QcapMediaSource::SetVideoMirror(const int p_type)
//{
//    if (m_videoDevice == nullptr)
//        return false;
//    bool bHorizontalState, bVerticallyState;
//    if (p_type == 0)
//    {
//        bHorizontalState = true;
//        bVerticallyState = true;
//        //244.垂直翻转，245水平
//        //int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 244, 0x00000001);
//        //int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 245, 0x00000001);
//    }
//    else if (p_type == 1)
//    {
//        bHorizontalState = false;
//        bVerticallyState = true;
//        //int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 244, 0x00000001);
//        //int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 245, 0x00000000);
//    }
//    else if (p_type == 2)
//    {
//        bHorizontalState = true;
//        bVerticallyState = false;
//        //int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 244, 0x00000000);
//        //int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 245, 0x00000001);
//    }
//    else if (p_type == 3)
//    {
//        bHorizontalState = false;
//        bVerticallyState = false;
//        //int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 244, 0x00000000);
//        //int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 245, 0x00000000);
//    }
//    int ret = QCAP_SET_VIDEO_MIRROR(m_videoDevice, bHorizontalState, bVerticallyState);
//    //BOOL bHorizontalMirror, bVerticalMirror;
//    //QCAP_GET_VIDEO_MIRROR(m_pDvs, &bHorizontalMirror, &bVerticalMirror);
//
//    if (ret != QCAP_RS_SUCCESSFUL)
//        return false;
//    return true;
//}
//
//bool QcapMediaSource::InitSDK(long long p_wid)
//{
//    //CoInitialize(nullptr);
//    //char dvsName[32] = "MZ0380 PCI";
//    //int nRet = QCAP_CREATE(dvsName, 0, 0, &m_videoDevice, FALSE, FALSE);
//    //if (QCAP_RS_SUCCESSFUL != nRet)
//    //{
//    //	log("media.log", "%s %d open:%s ret:%d\n", __FILE__, __LINE__, "QCAP_CREATE", nRet);
//    //	return Srod::Error::SROD_ERR_NOT_READY;
//    //}
//    //memset(&m_frame, 0, sizeof(SrodFrame));
//    ////m_frame._head._dvsID[8];      //设备ID
//    //m_frame._head._channelID = 1;     //视频通道号
//    //m_frame._head._streamID = 0;      //流编号
//    //m_frame._head._streamType = STREAM_VIDEO;    //流类型，TeStreamType
//    //m_frame._head._encodingType = ENCODING_YV12;  //编码格式,TeEncoderType
//    //m_frame._head._sequenceId = 0;    //数据帧序号
//    //m_frame._head._frameType = FRAME_I;     //数据帧类型,TeFrameType
//    //m_frame._head._frameRate = 25;     //帧率
//    //m_frame._head._imageWidth = 1920;    //视频宽度
//    //m_frame._head._imageHeight = 1080;   //视频高度
//    ////m_frame._head._timestamp;     //数据采集时间戳，单位为毫秒
//    ////m_frame._head._frameLen;      //数据有效长度
//    //QCAP_REGISTER_SIGNAL_REMOVED_CALLBACK(m_videoDevice, &QcapMediaSource::callbackRemovesignal, this);
//    //nRet = QCAP_SET_VIDEO_DEFAULT_OUTPUT_FORMAT(m_videoDevice, QCAP_COLORSPACE_TYPE_YV12/*QCAP_COLORSPACE_TYEP_I420*/, 1920, 1080, false, 25);
//    //if (QCAP_RS_SUCCESSFUL != nRet)
//    //{
//    //	log("media.log", "%s %d open:%s ret:%d\n", __FILE__, __LINE__, "QCAP_SET_VIDEO_DEFAULT_OUTPUT_FORMAT", nRet);
//    //	return Srod::Error::SROD_ERR_NOT_READY;
//    //}
//    //nRet = QCAP_REGISTER_VIDEO_PREVIEW_CALLBACK(m_videoDevice, &QcapMediaSource::callbackVideoPreview, this);
//    //if (QCAP_RS_SUCCESSFUL != nRet)
//    //{
//    //	log("media.log", "%s %d open:%s ret:%d\n", __FILE__, __LINE__, "QCAP_REGISTER_VIDEO_PREVIEW_CALLBACK", nRet);
//    //	return Srod::Error::SROD_ERR_NOT_READY;
//    //}
//
//    //log("media.log", "%s %d open:%s Success\n", __FILE__, __LINE__, "init");
//
//
//
//    //return Srod::Error::SROD_ERR_SUCCESS;
//    /*char dvsName[32] = "MZ0380 PCI";
//    int nRet = QCAP_CREATE(dvsName, 0, (HWND)p_wid, &m_videoDevice);
//    if (nRet != QCAP_RS_SUCCESSFUL)
//    {
//    	m_videoDevice = nullptr;
//    	return false;
//    }
//    nRet = QCAP_SET_VIDEO_REGION_DISPLAY(m_videoDevice, 0, 0, 1920, 1080);
//    nRet = QCAP_SET_VIDEO_DEFAULT_OUTPUT_FORMAT(m_videoDevice, QCAP_COLORSPACE_TYEP_I420, 1920, 1080, false, 25);
//    */
//    return true;
//
//}
bool QcapMediaSource::StartVideoPreview()
{
    return false;
}
void QcapMediaSource::StopVideoPreview()
{
}
void QcapMediaSource::ClearAll()
{
}
QRETURN QCAP_EXPORT QcapMediaSource::callbackVideoPreview(PVOID pDevice /*IN*/, double dSampleTime /*IN*/, BYTE* pFrameBuffer /*IN*/, ULONG nFrameBufferLen /*IN*/, PVOID pUserData /*IN*/)
{
    if (nullptr == pUserData)
        return QCAP_RT_OK;

    QcapMediaSource* obj = (QcapMediaSource*)pUserData;
    //log("media.log", " *************** data len %d\n", nFrameBufferLen);
    obj->callbackVideoPreview(pDevice, dSampleTime, pFrameBuffer, nFrameBufferLen);
    return QCAP_RT_OK;
}

void QcapMediaSource::callbackVideoPreview(PVOID pDevice, double dSampleTime, BYTE* pFrameBuffer, ULONG nFrameBufferLen)
{

    if (0 >= nFrameBufferLen)
        return;
    std::unique_lock<std::mutex> lk(m_Mutex);
    cv.wait(lk, [&]()->bool {return flag; });
    //  char* ss = new char[nFrameBufferLen];
    // memcpy(ss, (char*)pFrameBuffer, nFrameBufferLen);
    // m_frame._frame = ss;

    // m_frame._frame = (char*)pFrameBuffer;
    m_frame._head._timestamp = round(dSampleTime * 1000);     //数据采集时间戳，单位为毫秒
    m_frame._head._frameLen = nFrameBufferLen;

    m_Buffer = std::shared_ptr<char>(new char[nFrameBufferLen]);
    // std::shared_ptr<char> ptr2(new char[nFrameBufferLen]);
    /*std::shared_ptr<char> ptr2(new char[nFrameBufferLen]);
     std::shared_ptr<char> ptr3 = std::shared_ptr<char>(new char[nFrameBufferLen]);
     m_Buffer = ptr2;*/
    memcpy(m_Buffer.get(), (char*)pFrameBuffer, nFrameBufferLen);

    m_frame._frame = (char*)m_Buffer.get();

    //  m_frame._frame = (char*)pFrameBuffer;

    m_dataqueue.push(m_frame);
    if (!m_isFinish)
    {
        flag = false;
        cv.notify_one();
    }

#if W_QCAP
    if (m_nCnt <= 0)
    {
        if (m_pf)
        {
            log("media.log", "%s %d oper:%s end\n", __FILE__, __LINE__, "callbackVideoPreview");
            fclose(m_pf);
            m_pf = nullptr;
        }
        return;
    }

    m_nCnt--;
    log("media.log", "%s %d oper:%s time:%f => %u len:%u frameLen:%u\n", __FILE__, __LINE__, "callbackVideoPreview", dSampleTime, m_frame._head._timestamp, nFrameBufferLen, m_frame._head._frameLen);
    fwrite(&m_frame._head, 1, sizeof(m_frame._head), m_pf);
    fwrite(pFrameBuffer, 1, nFrameBufferLen, m_pf);
#endif
    /* for (auto iter : m_streamlist)
     {
         if (iter.m_cbFrame == nullptr)
             continue;
         iter.m_cbFrame(&m_frame, iter.m_dwUser);
     }*/
    // delete[] ss;


}

QRETURN QCAP_EXPORT QcapMediaSource::callbackRemovesignal(PVOID pDevice, ULONG nVideoInput, ULONG nAudioInput, PVOID pUserData)
{
    if (nullptr == pUserData)
        return QCAP_RT_OK;
    QcapMediaSource* obj = (QcapMediaSource*)pUserData;
    obj->callbackRemoveSignal(pDevice, nVideoInput, nAudioInput);
    return QCAP_RT_OK;
}

void QcapMediaSource::callbackRemoveSignal(PVOID pDevice, ULONG nVideoInput, ULONG nAudioInput)
{
    for (auto iter : m_streamlist)
    {
        if (iter.m_cbRemoveSignal == nullptr)
            continue;
        iter.m_cbRemoveSignal(nVideoInput, nAudioInput, iter.m_dwUser);
    }

    /* if (m_cbRemoveSignal != nullptr)
         m_cbRemoveSignal(nVideoInput, nAudioInput, m_dwUser);*/
}

void QcapMediaSource::doThread()
{
    while (!m_isStop)
    {
        std::unique_lock<std::mutex> lk(m_Mutex);

        if (m_dataqueue.size() <= 0)
        {
            cv.wait(lk, [&]()->bool {return !flag; });
        }
        else
        {
            SrodFrame frame = m_dataqueue.front();
            m_dataqueue.pop();
            for (auto iter : m_streamlist)
            {
                if (iter.m_cbFrame == nullptr)
                    continue;
                iter.m_cbFrame(&frame, iter.m_dwUser);
            }
            flag = true;
            cv.notify_one();
        }
    }
}

#if R_QCAP
void QcapMediaSource::run()
{
    m_pf = nullptr;
    char* buff = nullptr;
    int buffSize = 0;
    while (m_bRun)
    {
        if (nullptr == m_pf)
        {
            m_pf = fopen("test.yuv", "rb");
            if (nullptr == m_pf)
                break;
        }

        int nLen = fread(&m_frame._head, 1, sizeof(m_frame._head), m_pf);
        if (nLen <= 0)
            break;
        if (0 >= m_frame._head._frameLen)
            continue;

        if (buffSize < m_frame._head._frameLen)
        {
            if (buffSize > 0)
                delete[] buff;
            buff = new char[m_frame._head._frameLen];
            buffSize = m_frame._head._frameLen;
        }
        fread(buff, 1, m_frame._head._frameLen, m_pf);
        m_frame._frame = buff;
        if (m_cbFrame)
            m_cbFrame(&m_frame, m_dwUser);
    }
    if (nullptr != m_pf)
        fclose(m_pf);
}

#endif
