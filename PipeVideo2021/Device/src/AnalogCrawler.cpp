#include "pch.h"
#include "AnalogCrawler.h"
#include "DeviceSessionNew.h"
#include "DeviceSessionOld.h"


AnalogCrawler::AnalogCrawler(std::string p_SessionType) :
    m_DeviceModel("SD9100A")
{
    m_SessionType = p_SessionType;
    if (m_SessionType == "new")
    {
        m_CableCarSession = new DeviceSessionNew(CmdDevice::DEVICE_CMD_CABLECAR);
        m_CarSession = new DeviceSessionNew(CmdDevice::DEVICE_CMD_CAR);
    }
    else if (m_SessionType == "old")
    {
        m_CableCarSession = new DeviceSessionOld(CmdDevice::DEVICE_CMD_CABLECAR);
        m_CarSession = new DeviceSessionOld(CmdDevice::DEVICE_CMD_CAR);
    }
}

AnalogCrawler::~AnalogCrawler()
{

}

int AnalogCrawler::OpenDevice(SrodDevice p_deviceInfo, lpDeviceCallback p_lpCallback, void* p_pUser, int p_type)
{
    int nRet = 0;
    m_DeviceModel = p_deviceInfo.device_model();
    nRet = m_CableCarSession->OpenSession(CmdDevice::DEVICE_CMD_CABLECAR, p_deviceInfo, p_lpCallback, p_pUser);
    nRet |= m_CarSession->OpenSession(CmdDevice::DEVICE_CMD_CAR, p_deviceInfo, p_lpCallback, p_pUser);
    return nRet;
}

int AnalogCrawler::CloseDevice()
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
    return 0;
}

int AnalogCrawler::SetDeviceConnectCB(int p_type, lpDeviceConnectCallback p_lpCallback, void* p_pUser)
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
    return 0;
}

int AnalogCrawler::CableCarCtrl(SrodCableCarCtrl p_CableCarCtrl)
{
    CmdStruct cableCarCmd;
    cableCarCmd.cmdDevice = CmdDevice::DEVICE_CMD_CABLECAR;
    cableCarCmd.cmdType = CmdType::DEVICE_CMD_CTRL;
    cableCarCmd.currentCmd = p_CableCarCtrl.type();
    cableCarCmd.cableCarCtrl = p_CableCarCtrl;
    return m_CableCarSession->SendCmd(cableCarCmd);
}

//模拟端小车停止命令分为两条，前后停止和左右停止
//上位机发送小车停止命令后，session插入这两条命令
//1：前后停止 2：左右停止
int AnalogCrawler::CarCtrl(SrodCarCtrl p_CarCtrl)
{
    if (p_CarCtrl.type() >= 0 && p_CarCtrl.type() <= 4)
        return 0;
#if 0
    //if (m_DeviceModel != "S300FHD")
    if (p_CarCtrl.type() >= 0 && p_CarCtrl.type() <= 4)
    {
        CmdStruct cableCarCmd;
        SrodCableCarCtrl cableCarCtrl;
        Srod::Device::CABLE_CAR_CTRL currType;
        if (p_CarCtrl.type() == Srod::Device::CAR_CTRL_MOVE_STOP)
        {
            currType = Srod::Device::CABLE_CAR_CTRL_MOVE_STOP;

            cableCarCtrl.set_type(currType);
            cableCarCtrl.add_params(1);
            cableCarCmd.cmdDevice = CmdDevice::DEVICE_CMD_CABLECAR;
            cableCarCmd.cmdType = CmdType::DEVICE_CMD_CTRL;
            cableCarCmd.currentCmd = currType;
            cableCarCmd.cableCarCtrl = cableCarCtrl;
            m_CableCarSession->SendCmd(cableCarCmd);
            cableCarCmd.cableCarCtrl.set_params(0, 2);
            return m_CableCarSession->SendCmd(cableCarCmd);
        }
        else if (p_CarCtrl.type() == Srod::Device::CAR_CTRL_MOVE_FORWARD)
            currType = Srod::Device::CABLE_CAR_CTRL_MOVE_FORWARD;
        else if (p_CarCtrl.type() == Srod::Device::CAR_CTRL_MOVE_BACKWARD)
            currType = Srod::Device::CABLE_CAR_CTRL_MOVE_BACKWARD;
        else if (p_CarCtrl.type() == Srod::Device::CAR_CTRL_MOVE_LEFT)
            currType = Srod::Device::CABLE_CAR_CTRL_MOVE_LEFT;
        else if (p_CarCtrl.type() == Srod::Device::CAR_CTRL_MOVE_RIGHT)
            currType = Srod::Device::CABLE_CAR_CTRL_MOVE_RIGHT;

        cableCarCtrl.set_type(currType);
        cableCarCtrl.add_params(p_CarCtrl.params(0));
        cableCarCmd.cmdDevice = CmdDevice::DEVICE_CMD_CABLECAR;
        cableCarCmd.cmdType = CmdType::DEVICE_CMD_CTRL;
        cableCarCmd.currentCmd = currType;
        cableCarCmd.cableCarCtrl = cableCarCtrl;
        return m_CableCarSession->SendCmd(cableCarCmd);
    }
    else
#endif
    {
        CmdStruct carCtrl;
        carCtrl.cmdDevice = CmdDevice::DEVICE_CMD_CAR;
        carCtrl.cmdType = CmdType::DEVICE_CMD_CTRL;
        carCtrl.currentCmd = p_CarCtrl.type();
        carCtrl.carCtrl = p_CarCtrl;
        return m_CarSession->SendCmd(carCtrl);
    }
}

//模拟端云台停止命令分为两条，上下停止和左右停止
//上位机发送云台停止命令后，session插入这两条命令
//1：上下停止 2：左右停止
int AnalogCrawler::PtzCtrl(SrodPtzCtrl p_PtzCtrl)
{
    CmdStruct ptzCtrl;
    ptzCtrl.cmdDevice = CmdDevice::DEVICE_CMD_PTZ;
    ptzCtrl.cmdType = CmdType::DEVICE_CMD_CTRL;
    ptzCtrl.currentCmd = p_PtzCtrl.type();
    ptzCtrl.ptzCtrl = p_PtzCtrl;
    if (p_PtzCtrl.type() != Srod::Device::PTZ_CTRL_STOP)
        return m_CarSession->SendCmd(ptzCtrl);
    ptzCtrl.ptzCtrl.set_params(0, 1);
    m_CarSession->SendCmd(ptzCtrl);
    ptzCtrl.ptzCtrl.set_params(0, 2);
    return m_CarSession->SendCmd(ptzCtrl);
}

int AnalogCrawler::CableCarAttributeOperation(SrodCableCarAttr p_CableCarAttr)
{
    CmdStruct cableCarCmd;
    cableCarCmd.cmdDevice = CmdDevice::DEVICE_CMD_CABLECAR;
    cableCarCmd.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
    cableCarCmd.currentCmd = p_CableCarAttr.type();
    cableCarCmd.cableCarAttr = p_CableCarAttr;
    return m_CableCarSession->SendCmd(cableCarCmd);
}

int AnalogCrawler::CarAttributeOperation(SrodCarAttr p_CarAttr)
{
    CmdStruct carAttr;
    carAttr.cmdDevice = CmdDevice::DEVICE_CMD_CAR;
    carAttr.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
    carAttr.currentCmd = p_CarAttr.type();
    carAttr.carAttr = p_CarAttr;
    return m_CarSession->SendCmd(carAttr);
}

int AnalogCrawler::PtzAttributeOperation(SrodPtzAttr p_PtzAttr)
{
    CmdStruct ptzAttr;
    ptzAttr.cmdDevice = CmdDevice::DEVICE_CMD_PTZ;
    ptzAttr.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
    ptzAttr.currentCmd = p_PtzAttr.type();
    ptzAttr.ptzAttr = p_PtzAttr;
    return m_CarSession->SendCmd(ptzAttr);
}

int AnalogCrawler::ChangeSerial(int p_type, const char* p_cablecar, int p_cablelen, const char* p_car, int p_len1)
{
    m_CableCarSession->Disconnect();
    m_CarSession->Disconnect();
    int ret = m_CableCarSession->ChangeSerial(p_type, p_cablecar, 115200);
    ret += m_CarSession->ChangeSerial(p_type, p_car, 9600);
    return ret;
}

int AnalogCrawler::UsbCtrl(std::string cmd, int p_len)
{
    return 0;
}

int AnalogCrawler::UsbAttr(std::string cmd, int p_len)
{
    return 0;
}
