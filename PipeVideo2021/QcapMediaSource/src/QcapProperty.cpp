#include "QcapProperty.h"
#include <string.h>
#include "SrodError.pb.h"
#include "MediaFactory.h"
#include "PropertyFactory.h"
#include "logger.h"

//int IMediaSource::m_sensitivitySec = 10;
//int IMediaSource::m_timeoutSec = 5;
//bool IMediaSource::m_autoReconnect = true;
//int IMediaSource::m_intervalSec = 5;
void* QcapProperty::m_videoDevice = nullptr;
VideoProperty* PropertyFactory::CreateObj()
{
    if (m_Obj == nullptr)
        m_Obj = new QcapProperty();
    return m_Obj;
}
void PropertyFactory::ClearInstance()
{
    if (m_Obj != nullptr)
    {
        delete m_Obj;
        m_Obj = nullptr;
    }
    if (m_Instance != nullptr)
    {
        delete m_Instance;
        m_Instance = nullptr;
    }
}


QcapProperty::QcapProperty(void)
{

    m_streamlist.clear();
    m_open = true;
}

QcapProperty::~QcapProperty(void)
{
    if (m_videoDevice != nullptr)
    {
        QCAP_DESTROY(m_videoDevice);
        m_videoDevice = nullptr;
    }
}

bool QcapProperty::GetVideoProperty(int& brightness, int& contrast, int& hue, int& saturation, int& sharpness)
{
    if (m_videoDevice == nullptr)
        return false;
    QCAP_GET_VIDEO_BRIGHTNESS(m_videoDevice, (ULONG*)&brightness);
    QCAP_GET_VIDEO_CONTRAST(m_videoDevice, (ULONG*)&contrast);
    QCAP_GET_VIDEO_HUE(m_videoDevice, (ULONG*)&hue);
    QCAP_GET_VIDEO_SATURATION(m_videoDevice, (ULONG*)&saturation);
    QCAP_GET_VIDEO_SHARPNESS(m_videoDevice, (ULONG*)&sharpness);
    brightness /= 2.5;
    contrast /= 2.5;
    hue /= 2.5;
    sharpness /= 2.5;
    saturation /= 2.5;
    return true;
}

bool QcapProperty::SetVideoProperty(const int brightness, const int contrast, const int hue, const int saturation, const int sharpness)
{
    if (m_videoDevice == nullptr)
        return false;
    QCAP_SET_VIDEO_BRIGHTNESS(m_videoDevice, brightness * 2.5);
    QCAP_SET_VIDEO_CONTRAST(m_videoDevice, contrast * 2.5);
    QCAP_SET_VIDEO_HUE(m_videoDevice, hue * 2.5);
    QCAP_SET_VIDEO_SATURATION(m_videoDevice, saturation * 2.5);
    QCAP_SET_VIDEO_SHARPNESS(m_videoDevice, sharpness * 2.5);
    return true;
}
bool QcapProperty::SetVideoMirror(const int p_type)
{
    if (m_videoDevice == nullptr)
        return false;
    bool bHorizontalState, bVerticallyState;
    if (p_type == 0)
    {
        bHorizontalState = true;
        bVerticallyState = true;
        //244.垂直翻转，245水平
        //int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 244, 0x00000001);
        //int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 245, 0x00000001);
    }
    else if (p_type == 1)
    {
        bHorizontalState = false;
        bVerticallyState = true;
        //int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 244, 0x00000001);
        //int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 245, 0x00000000);
    }
    else if (p_type == 2)
    {
        bHorizontalState = true;
        bVerticallyState = false;
        //int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 244, 0x00000000);
        //int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 245, 0x00000001);
    }
    else if (p_type == 3)
    {
        bHorizontalState = false;
        bVerticallyState = false;
        //int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 244, 0x00000000);
        //int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 245, 0x00000000);
    }
    int ret = QCAP_SET_VIDEO_MIRROR(m_videoDevice, bHorizontalState, bVerticallyState);
    //BOOL bHorizontalMirror, bVerticalMirror;
    //QCAP_GET_VIDEO_MIRROR(m_pDvs, &bHorizontalMirror, &bVerticalMirror);

    if (ret != QCAP_RS_SUCCESSFUL)
        return false;
    return true;
}
bool QcapProperty::InitSDK(long long p_wid)
{
    char dvsName[32] = "MZ0380 PCI";
    int nRet = QCAP_CREATE(dvsName, 0, (HWND)p_wid, &m_videoDevice);
    if (nRet != QCAP_RS_SUCCESSFUL)
    {
        m_videoDevice = nullptr;
        return false;
    }
    nRet = QCAP_SET_VIDEO_REGION_DISPLAY(m_videoDevice, 0, 0, 1920, 1080);
    nRet = QCAP_SET_VIDEO_DEFAULT_OUTPUT_FORMAT(m_videoDevice, QCAP_COLORSPACE_TYEP_I420, 1920, 1080, false, 25);
    return true;

}
bool QcapProperty::StartVideoPreview()
{
    if (m_videoDevice == nullptr)
        return false;
    QCAP_RUN(m_videoDevice);
    return true;
}
void QcapProperty::StopVideoPreview()
{
    if (m_videoDevice != nullptr)
        QCAP_STOP(m_videoDevice);
}
void QcapProperty::ClearAll()
{
    if (m_videoDevice != nullptr)
    {
        QCAP_STOP(m_videoDevice);
        QCAP_DESTROY(m_videoDevice);
        m_videoDevice = nullptr;
    }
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



#if R_QCAP
void QcapProperty::run()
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
