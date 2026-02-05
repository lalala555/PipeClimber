#include "SrodDeviceApi.h"
#include "Crawler.h"
#include "Joystick.h"
#include "wincanVX.h"


int SROD_Device_Init(int p_DeviceType)
{
    /*if (Crawler::Instance() == nullptr)
    	return Srod::Error::SROD_ERR_FAILED;
    else
    	return Srod::Error::SROD_ERR_SUCCESS;*/
    return Srod::Error::SROD_ERR_SUCCESS;
}

void SROD_Device_UnInit()
{

}

int SROD_Device_OpenDevice(void* p_DeviceInfo, int p_inLength, lpDeviceCallback p_lpCallback, void* p_pUser, int p_type)
{
    Srod::Device::DeviceInfo DeviceInfo;
    int nRet = PBSerializer<Srod::Device::DeviceInfo>::ParseFromArray(DeviceInfo, p_DeviceInfo, p_inLength);
    if (nRet != Srod::Error::SROD_ERR_SUCCESS)
        return nRet;
    Crawler* pCrawler = nullptr;
    if (DeviceInfo.device_type() == "Digital")
        pCrawler = Crawler::Instance(SROD_DEVICE_DIGITAL);
    else if (DeviceInfo.device_type() == "Analog")
        pCrawler = Crawler::Instance(SROD_DEVICE_ANALOG);
    else if (DeviceInfo.device_type() == "Analog_Old")
        pCrawler = Crawler::Instance(SROD_DEVICE_ANALOG_OLD);

    if (pCrawler == nullptr)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    nRet = pCrawler->OpenDevice(DeviceInfo, p_lpCallback, p_pUser, p_type);
    return nRet;
}

int SROD_Device_CloseDevice()
{
    if (Crawler::Instance() == nullptr)
        return Srod::Error::SROD_ERR_FAILED;
    Crawler::Instance()->CloseDevice();
    Crawler::ClearInstance();
    return Srod::Error::SROD_ERR_SUCCESS;
}
							  
int SROD_Device_CableCarCtrl(void* p_pInParam, int p_inLength)
{
    if (Crawler::Instance() == nullptr)
        return Srod::Error::SROD_ERR_FAILED;
    if (p_pInParam == nullptr || p_inLength <= 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    SrodCableCarCtrl cableCarCmd;
    int nRet = PBSerializer<SrodCableCarCtrl>::ParseFromArray(cableCarCmd, p_pInParam, p_inLength);
    if (nRet != 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    nRet = Crawler::Instance()->CableCarCtrl(cableCarCmd);
    return nRet;
}

int SROD_Device_CableCarAttribute(void* p_pInParam, int p_inLength)
{
    if (Crawler::Instance() == nullptr)
        return Srod::Error::SROD_ERR_FAILED;
    if (p_pInParam == nullptr || p_inLength <= 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    SrodCableCarAttr cableCarCmd;
    int nRet = PBSerializer<SrodCableCarAttr>::ParseFromArray(cableCarCmd, p_pInParam, p_inLength);
    if (nRet != 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    nRet = Crawler::Instance()->CableCarAttributeOperation(cableCarCmd);
    return nRet;
}

int SROD_Device_CarCtrl(void* p_pInParam, int p_inLength)
{
    if (Crawler::Instance() == nullptr)
        return Srod::Error::SROD_ERR_FAILED;
    if (p_pInParam == nullptr || p_inLength <= 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    SrodCarCtrl carCtrl;
    int nRet = PBSerializer<SrodCarCtrl>::ParseFromArray(carCtrl, p_pInParam, p_inLength);
    if (nRet != 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    nRet = Crawler::Instance()->CarCtrl(carCtrl);
    return nRet;
}

int SROD_Device_CarAttribute(void* p_pInParam, int p_inLength)
{
    if (Crawler::Instance() == nullptr)
        return Srod::Error::SROD_ERR_FAILED;
    if (p_pInParam == nullptr || p_inLength <= 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    SrodCarAttr carAttr;
    int nRet = PBSerializer<SrodCarAttr>::ParseFromArray(carAttr, p_pInParam, p_inLength);
    if (nRet != 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    nRet = Crawler::Instance()->CarAttributeOperation(carAttr);
    return nRet;
}

int SROD_Device_PtzCtrl(void* p_pInParam, int p_inLength)
{
    if (Crawler::Instance() == nullptr)
        return Srod::Error::SROD_ERR_FAILED;
    if (p_pInParam == nullptr || p_inLength <= 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    SrodPtzCtrl ptzCtrl;
    int nRet = PBSerializer<SrodPtzCtrl>::ParseFromArray(ptzCtrl, p_pInParam, p_inLength);
    if (nRet != 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    nRet = Crawler::Instance()->PtzCtrl(ptzCtrl);
    return nRet;
}

int SROD_Device_PtzAttribute(void* p_pInParam, int p_inLength)
{
    if (Crawler::Instance() == nullptr)
        return Srod::Error::SROD_ERR_FAILED;
    if (p_pInParam == nullptr || p_inLength <= 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    SrodPtzAttr ptzAttr;
    int nRet = PBSerializer<SrodPtzAttr>::ParseFromArray(ptzAttr, p_pInParam, p_inLength);
    if (nRet != 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    nRet = Crawler::Instance()->PtzAttributeOperation(ptzAttr);
    return nRet;
}

int SROD_Device_DeviceConnectCB(int p_type, lpDeviceConnectCallback p_lpCallback, void* p_pUser)
{
    if (Crawler::Instance() == nullptr)
        return Srod::Error::SROD_ERR_FAILED;
    return Crawler::Instance()->SetDeviceConnectCB(p_type, p_lpCallback, p_pUser);
}

SROD_C_API int SROD_Device_InitJoystick(int p_type, lpJoystickCallback p_func, void* p_user, const char* p_serial, int p_baud)
{
    if (Joystick::Instance() == nullptr)
        Joystick::Instance(p_type);
    return Joystick::Instance()->InitJoystick(p_func, p_user, p_serial, p_baud);
}

SROD_C_API void SROD_Device_UnInitJoystick()
{
    if (Joystick::Instance() == nullptr)
        return;
    else
    {
        Joystick::Instance()->UninitJoystick();
        Joystick::Instance()->ClearInstance();
    }
}

SROD_C_API int SROD_Device_StartJoystick()
{
    if (Joystick::Instance() == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    return Joystick::Instance()->StartSerial();
}

SROD_C_API void SROD_Device_StopJoystick()
{
    if (Joystick::Instance() == nullptr)
        return;
    Joystick::Instance()->StopSerial();
}

SROD_C_API int SROD_Device_SetJoystick(int p_type, const char* p_serial, int p_baud)
{
    if (Joystick::Instance() == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    return Joystick::Instance()->SetSerialPort(p_type, p_serial, p_baud);
}

SROD_C_API void SROD_Device_JoystickStatus(void* p_pInParam, int p_inLength)
{
    if (Joystick::Instance() == nullptr)
        return;
    Joystick::Instance()->SendJoystickStatus(p_pInParam, p_inLength);
}

SROD_C_API void SROD_Device_JoystickChannel(int p_channel)
{
    if (Joystick::Instance() == nullptr)
        return;
    Joystick::Instance()->JoystickChannel(p_channel);
}

SROD_C_API int SROD_Device_GetJoystickChannel()
{
    if (Joystick::Instance() == nullptr)
        return -1;
    return Joystick::Instance()->GetJoystickChannel();
}

SROD_C_API int SROD_Device_InitWincanVX(lpWincanVXCallback p_func, void* p_user, const char* p_serial, int p_baud)
{
    return WincanVX::Instance()->InitWincanVX(p_func, p_user, p_serial, p_baud);
}

SROD_C_API void SROD_Device_UnInitWincanVX()
{
    if (WincanVX::GetInstance() != nullptr)
        WincanVX::GetInstance()->UninitWincanVX();
}

SROD_C_API void SROD_Device_WincanVXStatus(void* p_buf, int p_len)
{
    if (WincanVX::GetInstance() != nullptr)
        WincanVX::GetInstance()->WincanVXStatus(p_buf, p_len);
}

SROD_C_API int SROD_Device_ChangeSerial(int p_type, const char* p_cablecar, int p_cablelen, const char* p_car, int p_carlen)
{
    if (Crawler::Instance() == nullptr)
        return Srod::Error::SROD_ERR_FAILED;
    return Crawler::Instance()->ChangeSerial(p_type, p_cablecar, p_cablelen, p_car, p_carlen);
}

SROD_C_API int SROD_Device_UsbPtzCtrl(int p_type, std::string cmd, int p_len)
{
    if (Crawler::Instance() == nullptr)
        return Srod::Error::SROD_ERR_FAILED;
    if (cmd == "" || p_len <= 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    if (p_type == 0)
        return  Crawler::Instance()->UsbCtrl(cmd, p_len);
    else
        return  Crawler::Instance()->UsbAttr(cmd, p_len);
}
