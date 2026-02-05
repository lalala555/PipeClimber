#include "AnalogProperty.h"
#include <Windows.h>
#include "QCAP.H"
#include "PropertyFactory.h"

//VideoProperty* PropertyFactory::CreateObj()
//{
//    if (m_Obj == nullptr)
//        m_Obj = new AnalogProperty();
//    return m_Obj;
//}
//
//AnalogProperty::AnalogProperty()
//{
//    m_pDvs = nullptr;
//}
//
//AnalogProperty::~AnalogProperty()
//{
//
//}
//
//
//bool AnalogProperty::InitSDK(long long p_wid)
//{
//    char dvsName[32] = "MZ0380 PCI";
//    int nRet = QCAP_CREATE(dvsName, 0, (HWND)p_wid, &m_pDvs);
//    if (nRet != QCAP_RS_SUCCESSFUL)
//    {
//        m_pDvs = nullptr;
//        return false;
//    }
//    nRet = QCAP_SET_VIDEO_REGION_DISPLAY(m_pDvs, 0, 0, 1920, 1080);
//    nRet = QCAP_SET_VIDEO_DEFAULT_OUTPUT_FORMAT(m_pDvs, QCAP_COLORSPACE_TYEP_I420, 1920, 1080, false, 25);
//    return true;
//}
//
//bool AnalogProperty::GetVideoProperty(int& brightness, int& contrast, int& hue, int& saturation, int& sharpness)
//{
//    if (m_pDvs == nullptr)
//        return false;
//    QCAP_GET_VIDEO_BRIGHTNESS(m_pDvs, (ULONG*)&brightness);
//    QCAP_GET_VIDEO_CONTRAST(m_pDvs, (ULONG*)&contrast);
//    QCAP_GET_VIDEO_HUE(m_pDvs, (ULONG*)&hue);
//    QCAP_GET_VIDEO_SATURATION(m_pDvs, (ULONG*)&saturation);
//    QCAP_GET_VIDEO_SHARPNESS(m_pDvs, (ULONG*)&sharpness);
//    brightness /= 2.5;
//    contrast /= 2.5;
//    hue /= 2.5;
//    sharpness /= 2.5;
//    saturation /= 2.5;
//    return true;
//}
//
//bool AnalogProperty::SetVideoProperty(const int brightness, const int contrast, const int hue, const int saturation, const int sharpness)
//{
//    if (m_pDvs == nullptr)
//        return false;
//    QCAP_SET_VIDEO_BRIGHTNESS(m_pDvs, brightness * 2.5);
//    QCAP_SET_VIDEO_CONTRAST(m_pDvs, contrast * 2.5);
//    QCAP_SET_VIDEO_HUE(m_pDvs, hue * 2.5);
//    QCAP_SET_VIDEO_SATURATION(m_pDvs, saturation * 2.5);
//    QCAP_SET_VIDEO_SHARPNESS(m_pDvs, sharpness * 2.5);
//    return true;
//}
//
//bool AnalogProperty::StartVideoPreview()
//{
//    if (m_pDvs == nullptr)
//        return false;
//    QCAP_RUN(m_pDvs);
//    return true;
//}
//
//void AnalogProperty::StopVideoPreview()
//{
//    if (m_pDvs != nullptr)
//        QCAP_STOP(m_pDvs);
//}
//
//bool AnalogProperty::SetVideoMirror(const int p_type)
//{
//	if (m_pDvs == nullptr)
//		return false;
//	bool bHorizontalState, bVerticallyState;
//	if (p_type == 0)
//	{
//		bHorizontalState = true;
//		bVerticallyState = true;
//		//244.垂直翻转，245水平
//		int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 244, 0x00000001);
//		int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 245, 0x00000001);
//	}
//	else if (p_type == 1)
//	{
//		bHorizontalState = false;
//		bVerticallyState = true;
//		int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 244, 0x00000001);
//		int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 245, 0x00000000);
//	}
//	else if (p_type == 2)
//	{
//		bHorizontalState = true;
//		bVerticallyState = false;
//		int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 244, 0x00000000);
//		int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 245, 0x00000001);
//	}
//	else if (p_type == 3)
//	{
//		bHorizontalState = false;
//		bVerticallyState = false;
//		int ret1 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 244, 0x00000000);
//		int ret2 = QCAP_SET_DEVICE_CUSTOM_PROPERTY(m_pDvs, 245, 0x00000000);
//	}
//	//int ret = QCAP_SET_VIDEO_MIRROR(m_pDvs, bHorizontalState, bVerticallyState);
//	//BOOL bHorizontalMirror, bVerticalMirror;
//	//QCAP_GET_VIDEO_MIRROR(m_pDvs, &bHorizontalMirror, &bVerticalMirror);
//
//   // if (ret != QCAP_RS_SUCCESSFUL)
//	   // return false;
//	return true;
//}
//
//void AnalogProperty::ClearAll()
//{
//    if (m_pDvs != nullptr)
//    {
//        QCAP_STOP(m_pDvs);
//        QCAP_DESTROY(m_pDvs);
//        m_pDvs = nullptr;
//    }
//}
