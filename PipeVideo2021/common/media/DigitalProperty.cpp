#include "DigitalProperty.h"
#include "HCNetSDK.h"
#include <iostream>
#include "MediaFactory.h"
#include "PropertyFactory.h"


VideoProperty* PropertyFactory::CreateObj()
{
    if (m_Obj == nullptr)
        m_Obj = new DigitalProperty();
    return m_Obj;
}

void __stdcall callBack_LoginResult(long lUserID, DWORD dwResult, LPNET_DVR_DEVICEINFO_V30 lpDeviceInfo, void* pUser)
{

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
DigitalProperty::DigitalProperty()
{
    m_Handle = -1;
    m_PlayHandle = -1;
}

DigitalProperty::~DigitalProperty()
{
}

bool DigitalProperty::InitSDK(long long p_wid)
{
    m_WindowId = p_wid;
    NET_DVR_USER_LOGIN_INFO struLoginInfo;
    NET_DVR_DEVICEINFO_V40 struDeviceInfoV40;
    struLoginInfo.bUseAsynLogin = 0;
    struLoginInfo.cbLoginResult = callBack_LoginResult;
    struLoginInfo.pUser = &struDeviceInfoV40;//NULL;
    struLoginInfo.wPort = 8000;
    strcpy(struLoginInfo.sDeviceAddress, "192.168.16.251");
    strcpy(struLoginInfo.sUserName, "admin");
    strcpy(struLoginInfo.sPassword, "admin123");
    struLoginInfo.byHttps = 0;          //0-不适用tls，1-使用tls 2-自适应
    struLoginInfo.byLoginMode = 0;      //自适应方式
    struLoginInfo.byUseTransport = 0;   //是否启用能力集透传，0--不启用透传，默认，1--启用透传
    struLoginInfo.byProxyType = 0;      //0:不使用代理，1：使用标准代理，2：使用EHome代理
    struLoginInfo.byUseUTCTime = 1;     //0-不进行转换，默认,1-接口上输入输出全部使用UTC时间,SDK完成UTC时间与设备时区的转换,2-接口上输入输出全部使用平台本地时间，SDK完成平台本地时间与设备时区的转换
    struLoginInfo.iProxyID = 0;         //代理服务器序号，添加代理服务器信息时，相对应的服务器数组下表值
    struLoginInfo.byVerifyMode = 0;     //认证方式，0-不认证，1-双向认证，2-单向认证；认证仅在使用TLS的时候生效;

    bool bRet = NET_DVR_Init();
    NET_DVR_SetConnectTime(2000, 1);
    NET_DVR_SetReconnect(10000, true);

    m_Handle = NET_DVR_Login_V40(&struLoginInfo, &struDeviceInfoV40);
    if (m_Handle < 0)
    {
        NET_DVR_Cleanup();
        m_Handle = -1;
        return false;
    }
    return true;
}

bool DigitalProperty::GetVideoProperty(int& brightness, int& contrast, int& hue, int& saturation, int& sharpness)
{
    if (m_Handle < 0)
        return false;
    NET_DVR_CAMERAPARAMCFG_EX effect;
    DWORD lpBytesReturned;
    bool bRet = NET_DVR_GetDVRConfig(m_Handle, NET_DVR_GET_CCDPARAMCFG_EX, 1, &effect, sizeof(NET_DVR_CAMERAPARAMCFG_EX), &lpBytesReturned);
    if (bRet)
    {
        brightness = effect.struVideoEffect.byBrightnessLevel;
        contrast = effect.struVideoEffect.byContrastLevel;
        hue = effect.struVideoEffect.byHueLevel;
        saturation = effect.struVideoEffect.bySharpnessLevel;
        sharpness = effect.struVideoEffect.bySaturationLevel;
    }
    return bRet;
}

bool DigitalProperty::SetVideoProperty(const int brightness, const int contrast, const int hue, const int saturation, const int sharpness)
{
    if (m_Handle < 0)
        return false;
    NET_DVR_CAMERAPARAMCFG_EX effect;
    DWORD lpBytesReturned;
    if (NET_DVR_GetDVRConfig(m_Handle, NET_DVR_GET_CCDPARAMCFG_EX, 1, &effect, sizeof(NET_DVR_CAMERAPARAMCFG_EX), &lpBytesReturned))
    {
        effect.struVideoEffect.byBrightnessLevel = brightness;
        effect.struVideoEffect.byContrastLevel = contrast;
        effect.struVideoEffect.byHueLevel = hue;
        effect.struVideoEffect.bySharpnessLevel = saturation;
        effect.struVideoEffect.bySaturationLevel = sharpness;
        return NET_DVR_SetDVRConfig(m_Handle, NET_DVR_SET_CCDPARAMCFG_EX, 1, &effect, sizeof(NET_DVR_CAMERAPARAMCFG_EX));
    }
    else
        return false;
}

bool DigitalProperty::StartVideoPreview()
{
    if (m_Handle < 0)
        return false;
    NET_DVR_PREVIEWINFO struPlayInfo;
    struPlayInfo.hPlayWnd = (HWND)m_WindowId;                      //需要 SDK 解码时句柄设为有效值，仅取流不解码时可设为空
    struPlayInfo.lChannel = 1;                                //预览通道号
    struPlayInfo.dwStreamType = 0;                            //0-主码流， 1-子码流， 2-码流 3， 3-码流 4，以此类推
    struPlayInfo.dwLinkMode = 0;                              //0- TCP 方式， 1- UDP 方式， 2- 多播方式， 3- RTP 方式， 4-RTP/RTSP， 5-RSTP/HTTP
    struPlayInfo.bBlocked = 1;                                //0- 非阻塞取流， 1- 阻塞取流

    m_PlayHandle = NET_DVR_RealPlay_V40(m_Handle, &struPlayInfo, NULL, NULL);
    if (m_PlayHandle < 0)
    {
        int dwReturned = NET_DVR_GetLastError();
        std::cout << " ***NET_DVR_RealPlay_V40 result" << m_PlayHandle << "last error " << dwReturned << std::endl;
        return false;
    }
    return true;
}

void DigitalProperty::StopVideoPreview()
{
    if (m_PlayHandle >= 0)
        NET_DVR_StopRealPlay(m_PlayHandle);
}

bool DigitalProperty::SetVideoMirror(const int p_type)
{
    if (m_Handle < 0)
        return false;
    NET_DVR_CAMERAPARAMCFG effect;
    DWORD lpBytesReturned;
    if (NET_DVR_GetDVRConfig(m_Handle, NET_DVR_GET_CCDPARAMCFG, 1, &effect, sizeof(NET_DVR_CAMERAPARAMCFG), &lpBytesReturned))
    {
        effect.byMirror = p_type;
        return NET_DVR_SetDVRConfig(m_Handle, NET_DVR_SET_CCDPARAMCFG, 1, &effect, sizeof(NET_DVR_CAMERAPARAMCFG));
    }
    else
        return false;
}

void DigitalProperty::ClearAll()
{
    StopVideoPreview();
    if (m_Handle >= 0)
    {
        NET_DVR_Logout(m_Handle);
        NET_DVR_Cleanup();
    }
    m_Handle = 0;
}