#include "pch.h"
#include "DigitalCrawler.h"
#include "DeviceSessionNew.h"

DigitalCrawler::DigitalCrawler()
{
    m_CableCarSession = new DeviceSessionNew(CmdDevice::DEVICE_CMD_CABLECAR);
    m_CarSession = new DeviceSessionNew(CmdDevice::DEVICE_CMD_CAR);
    m_PtzSession = new DeviceSessionNew(CmdDevice::DEVICE_CMD_PTZ);
}

DigitalCrawler::~DigitalCrawler()
{

}

int DigitalCrawler::OpenDevice(SrodDevice p_deviceInfo, lpDeviceCallback p_lpCallback, void* p_pUser, int p_type)
{
    bool cablecar, car, ptz;
    if (p_type == 0)
    {
        cablecar = true;
        car = true;
        ptz = true;
    }
    else if (p_type == 1)
    {
        cablecar = true;
        car = false;
        ptz = false;
    }
    else if (p_type == 2)
    {
        cablecar = false;
        car = true;
        ptz = false;
    }
    else if (p_type == 3)
    {
        cablecar = false;
        car = false;
        ptz = true;
    }
    unsigned int nRet = 0x07;
    if (m_CableCarSession != nullptr && cablecar)
    {
        if (m_CableCarSession->OpenSession(CmdDevice::DEVICE_CMD_CABLECAR, p_deviceInfo, p_lpCallback, p_pUser) == 0)
            nRet &= 0x06;
        else
            m_CableCarSession->CloseSession();
    }
    if (m_CarSession != nullptr && car)
    {
        if (m_CarSession->OpenSession(CmdDevice::DEVICE_CMD_CAR, p_deviceInfo, p_lpCallback, p_pUser) == 0)
            nRet &= 0x05;
        else
            m_CarSession->CloseSession();
    }
    if (m_PtzSession != nullptr && ptz)
    {
        if (m_PtzSession->OpenSession(CmdDevice::DEVICE_CMD_PTZ, p_deviceInfo, p_lpCallback, p_pUser) == 0)
            nRet &= 0x03;
        else
            m_PtzSession->CloseSession();
    }
   // m_JoystickSession->OpenSession(CmdDevice::DEVICE_CMD_JOYSTICK, p_deviceInfo, p_lpCallback, p_pUser);
    return nRet;
}

int DigitalCrawler::CloseDevice()
{
    if (m_CableCarSession != nullptr)
    {
        m_CableCarSession->CloseSession();
        delete m_CableCarSession;
        m_CableCarSession = nullptr;
    }
    if (m_CarSession != nullptr)
    {
        m_CarSession->CloseSession();
        delete m_CarSession;
        m_CarSession = nullptr;
    }
    if (m_PtzSession != nullptr)
    {
        m_PtzSession->CloseSession();
        delete m_PtzSession;
        m_PtzSession = nullptr;
    }
    //m_JoystickSession->CloseSession();
    return 0;
}

int DigitalCrawler::SetDeviceConnectCB(int p_type, lpDeviceConnectCallback p_lpCallback, void* p_pUser)
{
    if (p_type == 0)
    {
        if (m_CableCarSession == nullptr)
            return Srod::Error::SROD_ERR_NOT_OPENED;
        return m_CableCarSession->SetConnectCB(p_lpCallback, p_pUser);
    }
    else if (p_type == 1)
    {
        if (m_CarSession == nullptr)
            return Srod::Error::SROD_ERR_NOT_OPENED;
        return m_CarSession->SetConnectCB(p_lpCallback, p_pUser);
    }
    else if (p_type == 2)
    {
        if (m_PtzSession == nullptr)
            return Srod::Error::SROD_ERR_NOT_OPENED;
        return m_PtzSession->SetConnectCB(p_lpCallback, p_pUser);
    }
    return 0;
}

int DigitalCrawler::CableCarCtrl(SrodCableCarCtrl p_CableCarCtrl)
{
    if (m_CableCarSession == nullptr)
        return Srod::Error::SROD_ERR_NOT_OPENED;
    if (p_CableCarCtrl.type() == Srod::Device::CAR_CTRL_CAMERA_SWITCH)
        return 0;
    CmdStruct cableCarCmd;
    cableCarCmd.cmdDevice = CmdDevice::DEVICE_CMD_CABLECAR;
    cableCarCmd.cmdType = CmdType::DEVICE_CMD_CTRL;
    cableCarCmd.currentCmd = p_CableCarCtrl.type();
    cableCarCmd.cableCarCtrl = p_CableCarCtrl;
    return m_CableCarSession->SendCmd(cableCarCmd);
}

int DigitalCrawler::CarCtrl(SrodCarCtrl p_CarCtrl)
{
    if (m_CarSession == nullptr)
        return Srod::Error::SROD_ERR_NOT_OPENED;
    CmdStruct carCtrl;
    carCtrl.cmdDevice = CmdDevice::DEVICE_CMD_CAR;
    carCtrl.cmdType = CmdType::DEVICE_CMD_CTRL;
    carCtrl.currentCmd = p_CarCtrl.type();
    carCtrl.carCtrl = p_CarCtrl;
    return m_CarSession->SendCmd(carCtrl);
}

int DigitalCrawler::PtzCtrl(SrodPtzCtrl p_PtzCtrl)
{
    if (m_PtzSession == nullptr)
        return Srod::Error::SROD_ERR_NOT_OPENED;
    CmdStruct ptzCtrl;
    ptzCtrl.cmdDevice = CmdDevice::DEVICE_CMD_PTZ;
    ptzCtrl.cmdType = CmdType::DEVICE_CMD_CTRL;
    ptzCtrl.currentCmd = p_PtzCtrl.type();
    ptzCtrl.ptzCtrl = p_PtzCtrl;
    return m_PtzSession->SendCmd(ptzCtrl);
}

int DigitalCrawler::CableCarAttributeOperation(SrodCableCarAttr p_CableCarAttr)
{
    if (m_CableCarSession == nullptr)
        return Srod::Error::SROD_ERR_NOT_OPENED;
    CmdStruct cableCarCmd;
    cableCarCmd.cmdDevice = CmdDevice::DEVICE_CMD_CABLECAR;
    cableCarCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
    cableCarCmd.currentCmd = p_CableCarAttr.type();
    cableCarCmd.cableCarAttr = p_CableCarAttr;
    return m_CableCarSession->SendCmd(cableCarCmd);
}

int DigitalCrawler::CarAttributeOperation(SrodCarAttr p_CarAttr)
{
    if (m_CarSession == nullptr)
        return Srod::Error::SROD_ERR_NOT_OPENED;
    CmdStruct carAttr;
    carAttr.cmdDevice = CmdDevice::DEVICE_CMD_CAR;
    carAttr.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
    carAttr.currentCmd = p_CarAttr.type();
    carAttr.carAttr = p_CarAttr;
    return m_CarSession->SendCmd(carAttr);
}

int DigitalCrawler::PtzAttributeOperation(SrodPtzAttr p_PtzAttr)
{
    if (m_PtzSession == nullptr)
        return Srod::Error::SROD_ERR_NOT_OPENED;
    CmdStruct ptzAttr;
    ptzAttr.cmdDevice = CmdDevice::DEVICE_CMD_PTZ;
    ptzAttr.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
    ptzAttr.currentCmd = p_PtzAttr.type();
    ptzAttr.ptzAttr = p_PtzAttr;
    return m_PtzSession->SendCmd(ptzAttr);
}

int DigitalCrawler::ChangeSerial(int p_type, const char* p_cablecar, int p_cablelen, const char* p_car, int p_len1)
{
    return 0;
}

void DigitalCrawler::showDigitalVer()
{
    printf(" ------- DigitalCrawler ver: 2.1\n");
}

int DigitalCrawler::UsbCtrl(std::string cmd, int p_len)
{
    if (m_PtzSession == nullptr)
        return Srod::Error::SROD_ERR_NOT_OPENED;
    return m_PtzSession->SendT(cmd, p_len);
}

int DigitalCrawler::UsbAttr(std::string cmd, int p_len)
{
    if (m_PtzSession == nullptr)
        return Srod::Error::SROD_ERR_NOT_OPENED;
    return m_PtzSession->SendT(cmd, p_len);
}
