#include "MegaProperty.h"
#include "XPlay.h"
#include <iostream>
#include "MediaFactory.h"
#include "PropertyFactory.h"
#include "ARNET_SDK.h"

LONG m_lPlayHandle = -1;
void WINAPI RealDataCallBack(LONG lRealHandle, char* pBuffer, DWORD dwBufSize, ARNET_FRAME_INFO* pFrameInfo, void* pUser)
{
    if (m_lPlayHandle >= 0)
        X_VideoInputData(m_lPlayHandle, (BYTE*)pBuffer, dwBufSize);
}

VideoProperty* PropertyFactory::CreateObj()
{
    if (m_Obj == nullptr)
        m_Obj = new MegaProperty();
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
MegaProperty::MegaProperty()
{
    m_Handle = -1;
    m_PlayHandle = -1;
}

MegaProperty::~MegaProperty()
{
}

bool MegaProperty::InitSDK(long long p_wid)
{
    //1.sdk初始化
    ARNET_INIT_PARAM it;
    memset(&it, 0, sizeof(it));
    it.nAutoReConnectTime = 30000;
    ARNET_Init(&it);
    //2.登录
    ARNET_LOGIN_INFO stLoginInfo;
    ARNET_DEVICE_INFO stDevicenfo;

    memset(&stLoginInfo, 0, sizeof(ARNET_LOGIN_INFO));
    memset(&stDevicenfo, 0, sizeof(ARNET_DEVICE_INFO));
    stLoginInfo.wDevPort = 36666;
    strcpy_s(stLoginInfo.LoginName, "admin");
    strcpy_s(stLoginInfo.LoginPsw, "admin123");
    stLoginInfo.eMonTranMode = GS_MTM_TCP;
    strcpy_s(stLoginInfo.sDevIP, "192.168.16.251");
    m_lDevHandle = ARNET_Login(stLoginInfo, &stDevicenfo, NULL, NULL, NULL, NULL);
    if (m_lDevHandle >= 0)
    {
        //成功
        return true;
    }
    else
    {
        //失败
        return false;
    }
}

bool MegaProperty::GetVideoProperty(int& brightness, int& contrast, int& hue, int& saturation, int& sharpness)
{
    if (m_Handle < 0)
        return false;
    int ret = X_GetColor(m_Handle, 1, &brightness, &contrast, &saturation, &hue);

    return ret;
}

bool MegaProperty::SetVideoProperty(const int brightness, const int contrast, const int hue, const int saturation, const int sharpness)
{
    if (m_Handle < 0)
        return false;
    int ret = X_SetColor(m_Handle, 1, brightness, contrast, saturation, hue);
    return ret;
}

bool MegaProperty::StartVideoPreview()
{
    LONG m_lRealHandle = -1;
    enMonBlockType VideoFlow = MBT_VIDEO;
    m_lRealHandle = ARNET_StartRealPlay(m_lDevHandle, 0, VideoFlow, RealDataCallBack, this);
    // lDevHandle设备登录句柄
    // RealDataCallBack视频回调函数
    // VideoFlow主副码流类型
    //this是一个指针，实时流回调函数用户数据；有开发者自己来指定

    m_lPlayHandle = X_OpenStream(X_STREAM_REALTIME, X_Draw_Balanced);
    //X_Draw_Balanced;;X_Draw_RealTime //X_Draw_Fluent
    X_PlayEx(m_lPlayHandle, (HWND)m_WindowId);
    // this->GetSafeHwnd()表示需要将视频画面显示的窗口的句柄；开发者可根据自己的定义来指定；

    return true;
}

void MegaProperty::StopVideoPreview()
{
    if (m_lRealHandle >= 0)
    {
        ARNET_StopRealPlay(m_lRealHandle);
        m_lRealHandle = -1;
        X_VideoClose(m_lPlayHandle);
        m_lPlayHandle = -1;
    }
}

bool MegaProperty::SetVideoMirror(const int p_type)
{
    /*if (m_Handle < 0)
        return false;
    NET_DVR_CAMERAPARAMCFG effect;
    DWORD lpBytesReturned;
    if (NET_DVR_GetDVRConfig(m_Handle, NET_DVR_GET_CCDPARAMCFG, 1, &effect, sizeof(NET_DVR_CAMERAPARAMCFG), &lpBytesReturned))
    {
        effect.byMirror = p_type;
        return NET_DVR_SetDVRConfig(m_Handle, NET_DVR_SET_CCDPARAMCFG, 1, &effect, sizeof(NET_DVR_CAMERAPARAMCFG));
    }
    else
        return false;*/
    return 0;
}

void MegaProperty::ClearAll()
{
    /* StopVideoPreview();
     if (m_Handle >= 0)
     {
         NET_DVR_Logout(m_Handle);
         NET_DVR_Cleanup();
     }
     m_Handle = 0;*/
}