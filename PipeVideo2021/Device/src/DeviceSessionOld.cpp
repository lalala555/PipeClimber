#include "pch.h"
#include "DeviceSessionOld.h"
#include "AnalogProtocolParser.h"
#include "SerialConnector.h"
#include "ProtocolParser.h"
#include <iostream>
#include <chrono>
#include "SrodCallBackType.pb.h"

int CALLBACK RecvCallbackOld(char* p_RecvData, int p_len, void* p_user)
{
    //DeviceSessionOld* pSession = (DeviceSessionOld*)p_user;
    return 0;//pSession->RecvCmd(p_RecvData, p_len);
}

DeviceSessionOld::DeviceSessionOld(CmdDevice p_DeviceType)
    : m_Connector(nullptr)
    , m_cbFunc(nullptr)
    , m_pUser(nullptr)
    , m_Thread(nullptr)
    , m_Stop(true)
    , m_CurrentLen(0)
    , m_RetryTimes(0)
    , m_DeviceType(0)
{
    memset(m_CurrentCmd, 0, 1024);
    m_OwnType = p_DeviceType;
}

DeviceSessionOld::~DeviceSessionOld()
{
}

int DeviceSessionOld::OpenSession(CmdDevice p_Device, SrodDevice p_deviceInfo, lpDeviceCallback p_lpCallback, void* p_pUser)
{
    m_Connector = new SerialConnector();
    m_DeviceType = SROD_DEVICE_ANALOG;
    ProtocolParser::Instance(SROD_DEVICE_ANALOG);

    m_cbFunc = p_lpCallback;
    m_pUser = p_pUser;
    int nRet = m_Connector->Open(p_Device, p_deviceInfo);
    m_Connector->SetRecvCallback(RecvCallbackOld, this);
    if (nRet != Srod::Error::SROD_ERR_SUCCESS)
        return nRet;

    ThreadStart();
    StartQueryTimer();
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DeviceSessionOld::CloseSession()
{
    if (m_Connector != nullptr)
    {
        m_Connector->Close();
        delete m_Connector;
        m_Connector = nullptr;
    }
    StopQueryTimer();
    m_RetryTimer.Stop();
    ThreadStop();
    m_Mutex.lock();
    m_CmdList.clear();
    memset(m_CurrentCmd, 0, 1024);
    m_CurrentLen = 0;
    m_Mutex.unlock();
    return 0;
}

int DeviceSessionOld::SendCmd(CmdStruct p_Cmd)
{
    m_Mutex.lock();
    CheckCmdList();
    m_CmdList.push_back(p_Cmd);
    m_Mutex.unlock();
    return 0;
}

int DeviceSessionOld::Serialize(CmdStruct p_ProtoCmd, uint8_t* p_Cmd, int& p_len, int& p_LenOut, int& p_TimeoutOut)
{
    int nRet = ProtocolParser::Instance()->Serialize(p_ProtoCmd, p_Cmd, p_len, p_LenOut, p_TimeoutOut);
    return nRet;
}

int DeviceSessionOld::Deserialize(CmdStruct& p_ProtoCmd, uint8_t* p_Cmd, int p_len)
{
    int nRet = ProtocolParser::Instance()->Parse(p_ProtoCmd, p_Cmd, p_len);
    return nRet;
}

void DeviceSessionOld::ThreadStart()
{
    m_Stop = false;
    m_Thread = new std::thread(&DeviceSessionOld::ThreadFunc, this);
    m_Thread->detach();
}

void DeviceSessionOld::ThreadStop()
{
    if (m_Thread == nullptr)
        return;
    m_Stop = true;
    delete m_Thread;
    m_Thread = nullptr;
}

void DeviceSessionOld::ThreadFunc()
{
    while (!m_Stop)
    {
        if (m_CmdList.size() <= 0)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(30));
            continue;
        }
        uint8_t srcCmd[128] = { 0 };
        int cmdLen = 0;
        int Timeout = 0;
        int RecvLen = 0;
        m_Mutex.lock();
        CmdStruct firstCmd = m_CmdList.front();
        m_CmdList.pop_front();
        m_Mutex.unlock();
        Serialize(firstCmd, srcCmd, cmdLen, RecvLen, Timeout);
        if (cmdLen > 0 && srcCmd != nullptr)
        {
            memset(m_CurrentCmd, 0, 1024);
            memcpy(m_CurrentCmd, srcCmd, cmdLen);
            m_CurrentLen = cmdLen;
            int nRet = m_Connector->Send(m_CurrentCmd, m_CurrentLen);
            memset(srcCmd, 0, 128);
            if (RecvLen > 2)
            {
                nRet = RecvCmd(srcCmd, RecvLen, 100);
                if (nRet > 0)
                    int ret = CheckRecvData(srcCmd, nRet);
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(30));

    }
    //  std::this_thread::sleep_for(std::chrono::milliseconds(30));
}

void DeviceSessionOld::RetryTimeout()
{
    if (m_RetryTimes <= 0)
        return;
    m_Mutex.lock();
    m_RetryTimes--;
    m_Stop = false;
    memset(m_CurrentCmd, 0, 1024);
    m_CurrentLen = 0;
    m_Mutex.unlock();
}

void DeviceSessionOld::StartQueryTimer(int p_msec)
{
    m_QueryTimer.Start(p_msec, std::bind(&DeviceSessionOld::QueryTimeout, this));
}

void DeviceSessionOld::StopQueryTimer()
{
    m_QueryTimer.Stop();
}

void DeviceSessionOld::QueryTimeout()
{
    CmdStruct QueryCmd;
    QueryCmd.cmdDevice = m_OwnType;
    QueryCmd.cmdType = CmdType::DEVICE_CMD_STATUS;
    m_Mutex.lock();
    if (m_CmdList.size() >= 1)
    {
        auto iter = std::prev(m_CmdList.end());
        if (iter->cmdType == CmdType::DEVICE_CMD_STATUS)
        {
            //std::cout << " too many query cmd ! size: " << m_CmdList.size() << std::endl;
            m_Mutex.unlock();
            return;
        }
    }
    /*if (m_Stop == true && m_CurrentLen > 0)
    {
      uint8_t cmdH = m_CurrentCmd[7];
      uint8_t cmdL = m_CurrentCmd[8];
      if (cmdL == (uint8_t)0x50 &&
        (cmdH == (uint8_t)0x2B || cmdH == (uint8_t)0x3B || cmdH == (uint8_t)0x4B))
        m_Stop = false;
    }*/
    CheckCmdList();
    m_CmdList.push_back(QueryCmd);
    m_Mutex.unlock();
}

int DeviceSessionOld::CheckRecvData(uint8_t* p_RecvData, int p_len)
{
    printf("CheckRecvData_Old! len: %d ", p_len);
    for (int i = 0; i < p_len; i++)
        printf("%x", *(p_RecvData + i));
    printf("\n");
    CmdStruct tempCmd;
    char buf[1024] = { 0 };
    int size = 0;
    int nRet = Deserialize(tempCmd, p_RecvData, p_len);
    if (nRet == Srod::Error::SROD_ERR_SUCCESS)
        return nRet;
    else if (nRet < 0)
        return nRet;
    Srod::CallBackType::SROD_CB_TYPE type = (Srod::CallBackType::SROD_CB_TYPE)nRet;

    switch (type)
    {
    case Srod::CallBackType::CB_CABLE_CAR_ATTRIBUTE:
        size = tempCmd.cableCarAttr.ByteSizeLong();
        tempCmd.cableCarAttr.SerializeToArray(buf, 1024);
        tempCmd.cmdDevice = CmdDevice::DEVICE_CMD_CABLECAR;
        break;
    case Srod::CallBackType::CB_CABLE_CAR_STATUS:
        size = tempCmd.cableCarStatus.ByteSizeLong();
        tempCmd.cableCarStatus.SerializeToArray(buf, 1024);
        tempCmd.cmdDevice = CmdDevice::DEVICE_CMD_CABLECAR;
        break;
    case Srod::CallBackType::CB_CABLE_CAR_CTRL:
        size = tempCmd.cableCarCtrl.ByteSizeLong();
        tempCmd.cableCarCtrl.SerializeToArray(buf, 1024);
        tempCmd.cmdDevice = CmdDevice::DEVICE_CMD_CABLECAR;
        break;
    case Srod::CallBackType::CB_CAR_ATTRIBUTE:
        size = tempCmd.carAttr.ByteSizeLong();
        tempCmd.carAttr.SerializeToArray(buf, 1024);
        tempCmd.cmdDevice = CmdDevice::DEVICE_CMD_CAR;
        break;
    case Srod::CallBackType::CB_CAR_STATUS:
        size = tempCmd.carStatus.ByteSizeLong();
        tempCmd.carStatus.SerializeToArray(buf, 1024);
        tempCmd.cmdDevice = CmdDevice::DEVICE_CMD_CAR;
        break;
    case Srod::CallBackType::CB_CAR_CTRL:
        size = tempCmd.carCtrl.ByteSizeLong();
        tempCmd.carCtrl.SerializeToArray(buf, 1024);
        tempCmd.cmdDevice = CmdDevice::DEVICE_CMD_CAR;
        break;
    case Srod::CallBackType::CB_PTZ_ATTRIBUTE:
        size = tempCmd.ptzAttr.ByteSizeLong();
        tempCmd.ptzAttr.SerializeToArray(buf, 1024);
        tempCmd.cmdDevice = CmdDevice::DEVICE_CMD_PTZ;
        break;
    case Srod::CallBackType::CB_PTZ_STATUS:
        size = tempCmd.ptzStatus.ByteSizeLong();
        tempCmd.ptzStatus.SerializeToArray(buf, 1024);
        tempCmd.cmdDevice = CmdDevice::DEVICE_CMD_PTZ;
        break;
    case Srod::CallBackType::CB_PTZ_CTRL:
        size = tempCmd.ptzCtrl.ByteSizeLong();
        tempCmd.ptzCtrl.SerializeToArray(buf, 1024);
        tempCmd.cmdDevice = CmdDevice::DEVICE_CMD_PTZ;
        break;
    default:
        return Srod::Error::SROD_ERR_NOT_FOUND;
    }
    m_cbFunc(m_pUser, type, 0, buf, size, nullptr, nullptr);
    return Srod::Error::SROD_ERR_SUCCESS;
}

void DeviceSessionOld::CheckCmdList()
{
    if (m_CmdList.size() > 15)
    {
        m_CmdList.clear();
        printf("[DEVICE] There are too many orders for the %d \n", m_OwnType);
    }
}

int DeviceSessionOld::WaitTime(CmdStruct p_Cmd)
{
    int needWait = 30;
    if (p_Cmd.cmdType == CmdType::DEVICE_CMD_CTRL)
        needWait = 30;
    else if (p_Cmd.cmdType == CmdType::DEVICE_CMD_STATUS)
        needWait = 100;
    else if (p_Cmd.cmdType == CmdType::DEVICE_CMD_ATTRIBUTE)
    {
        Srod::Device::OPERATION_TYPE Otype = Srod::Device::OP_GET;
        if (p_Cmd.cmdDevice == CmdDevice::DEVICE_CMD_CABLECAR)
            Otype = p_Cmd.cableCarAttr.op();
        else if (p_Cmd.cmdDevice == CmdDevice::DEVICE_CMD_CAR)
            Otype = p_Cmd.carAttr.op();
        else if (p_Cmd.cmdDevice == CmdDevice::DEVICE_CMD_PTZ)
            Otype = p_Cmd.ptzAttr.op();
        if (Otype == Srod::Device::OP_GET)
            needWait = 100;
        else if (Otype == Srod::Device::OP_SET)
            needWait = 30;
    }
    return needWait;
}

int DeviceSessionOld::RecvCmd(uint8_t* p_RecvData, int p_Len, int p_Timeout)
{
    return m_Connector->Recv(p_RecvData, p_Len, p_Timeout);
}

int DeviceSessionOld::SetConnectCB(lpDeviceConnectCallback p_lpCallback, void* p_pUser)
{
    return 0;
}

int DeviceSessionOld::ChangeSerial(int p_type, const char* p_cablecar, const uint p_baud)
{
    return 0;
}

void DeviceSessionOld::Disconnect()
{
}

int DeviceSessionOld::SendT(std::string cmd, int p_len)
{
    return 0;
}
