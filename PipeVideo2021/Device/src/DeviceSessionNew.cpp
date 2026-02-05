#include "pch.h"
#include "DeviceSessionNew.h"
#include "DigitalProtocolParser.h"
#include "AnalogProtocolParser.h"
#include "TcpIpConnector.h"
#include "SerialConnector.h"
#include "ProtocolParser.h"
#include <iostream>
#include <chrono>
#include "SrodCallBackType.pb.h"
#include "logger.h"
//#include <stdio.h>
//#include <time.h>

using namespace std;
using namespace std::chrono;

int CALLBACK RecvCallback(char* p_RecvData, int p_len, void* p_user)
{
    return 0;
}

DeviceSessionNew::DeviceSessionNew(CmdDevice p_DeviceType)
    : m_Connector(nullptr)
    , m_cbFunc(nullptr)
    , m_pUser(nullptr)
    , m_CurrentLen(0)
    , m_DeviceType(0)
    , m_Thread(nullptr)
    , m_ConnectCB(nullptr)
    , m_pConnectUser(nullptr)
    , m_ConnectorUsb(nullptr)
    , m_IsReconnect(false)
{
    memset(m_CurrentCmd, 0, 1024);
    m_OwnType = p_DeviceType;
}

DeviceSessionNew::~DeviceSessionNew()
{
}

int DeviceSessionNew::OpenSession(CmdDevice p_Device, SrodDevice p_deviceInfo, lpDeviceCallback p_lpCallback, void* p_pUser)
{
    int timeout = 500;
    if (p_deviceInfo.device_type() == "Digital")
    {
        m_Connector = new TcpIpConnector(1, 1);
        m_DeviceType = SROD_DEVICE_DIGITAL;
        ProtocolParser::Instance(SROD_DEVICE_DIGITAL);

       /* if (p_Device == CmdDevice::DEVICE_CMD_PTZ && p_deviceInfo.ptz_type() == "SD1050F")
        {
            m_ConnectorUsb = new TcpIpConnector(1, 1);
            int nRet = m_ConnectorUsb->Open("192.168.16.251", 9999);
            if (nRet != Srod::Error::SROD_ERR_SUCCESS)
                return nRet;
            m_ConnectorUsb->SetRecvCallback(RecvCallback, this);
        }*/
    }
    else if (p_deviceInfo.device_type() == "Analog")
    {
        m_Connector = new SerialConnector();
        m_DeviceType = SROD_DEVICE_ANALOG;
        ProtocolParser::Instance(SROD_DEVICE_ANALOG);
        if (p_Device == CmdDevice::DEVICE_CMD_CAR)
            timeout = 1000;
    }

    m_cbFunc = p_lpCallback;
    m_pUser = p_pUser;
    int nRet = m_Connector->Open(p_Device, p_deviceInfo);
    if (nRet != Srod::Error::SROD_ERR_SUCCESS)
        return nRet;
    m_Connector->SetRecvCallback(RecvCallback, this);
    ThreadStart(timeout);
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DeviceSessionNew::CloseSession()
{
    ThreadStop();
    if (m_Connector != nullptr)
    {
        m_Connector->Close();
        delete m_Connector;
        m_Connector = nullptr;
    }
    if (m_ConnectorUsb != nullptr)
    {
        m_ConnectorUsb->Close();
        delete m_ConnectorUsb;
        m_ConnectorUsb = nullptr;
    }

    //ProtocolParser::Instance()->ClearProtocolParser();
    //m_Mutex.lock();
    //m_CmdList.clear();
    //memset(m_CurrentCmd, 0, 1024);
    //m_CurrentLen = 0;
    //m_Mutex.unlock();
    return 0;
}

int DeviceSessionNew::SendCmd(CmdStruct p_Cmd)
{
    m_Mutex.lock();
    CheckCmdList();
    m_CmdList.push_back(p_Cmd);
    m_Mutex.unlock();
    return 0;
}

int DeviceSessionNew::Serialize(CmdStruct p_ProtoCmd, uint8_t* p_Cmd, int& p_len, int& p_LenOut, int& p_TimeoutOut)
{
    if (ProtocolParser::Instance() == nullptr)
        return Srod::Error::SROD_ERR_HANDLE_FAILED;
    int nRet = ProtocolParser::Instance()->Serialize(p_ProtoCmd, p_Cmd, p_len, p_LenOut, p_TimeoutOut);
    return nRet;
}

int DeviceSessionNew::Deserialize(CmdStruct& p_ProtoCmd, uint8_t* p_Cmd, int p_len)
{
    if (ProtocolParser::Instance() == nullptr)
        return Srod::Error::SROD_ERR_HANDLE_FAILED;
    int nRet = ProtocolParser::Instance()->Parse(p_ProtoCmd, p_Cmd, p_len);
    return nRet;
}

void DeviceSessionNew::ThreadStart(int p_msec)
{
    // m_Thread = new std::thread(&DeviceSessionNew::ThreadFunc, this);
    m_ThreadStop = false;
    m_Thread = std::make_shared<std::thread>(std::bind(&DeviceSessionNew::ThreadFunc, this));

    m_Thread->detach();
    /* m_Thread1 = new std::thread(&DeviceSessionNew::ThreadFunc1, this);
     m_Thread1->detach();*/
    //if (m_OwnType == CmdDevice::DEVICE_CMD_PTZ)

    StartQueryTimer(p_msec);
}

void DeviceSessionNew::ThreadStop()
{
    StopQueryTimer();
    m_Mutex.lock();
    m_CmdList.clear();
    m_Mutex.unlock();

    if (m_Thread == nullptr)
        return;
    m_ThreadStop = true;

    /* int time = 400;
     if (m_IsReconnect)
         time = 3000;
     std::this_thread::sleep_for(std::chrono::milliseconds(time));
     delete m_Thread;
     m_Thread = nullptr;*/
}

void DeviceSessionNew::ThreadFunc()
{
    while (!m_ThreadStop)
    {
        if (m_CmdList.size() > 0)
        {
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
                int nResendTimes = 2;
                memset(m_CurrentCmd, 0, 1024);
                memcpy(m_CurrentCmd, srcCmd, cmdLen);
                m_CurrentLen = cmdLen;
RESEND:
                int nRet = m_Connector->Send(m_CurrentCmd, m_CurrentLen);
                /*   log("./device.log", " ****************** tcp send %d - len: %d - ", nRet, m_CurrentLen);
                   for (int i = 0; i < m_CurrentLen; i++)
                       log("./device.log", "%02x - ", m_CurrentCmd[i]);
                   log("./device.log", " - type: %d \n", m_OwnType);
                   log("./device.log", " time:%s\n", __TIME__);*/

                if (nRet < 0)
                {
                    log("./device.log", " ****************** data send failed %s\n", m_CurrentCmd);
                    m_IsReconnect = true;
                    if (m_ConnectCB != nullptr)
                        m_ConnectCB(-1, nRet, m_pConnectUser);
                    m_Connector->Close();
                    m_Connector->Open();
                    int ret = m_Connector->Reconnect(3000);
                    while (0 != ret)
                    {
                        if (m_ThreadStop)
                            return;
                        ret = m_Connector->Reconnect(3000);
                        if (m_ConnectCB != nullptr)
                            m_ConnectCB(ret, nRet, m_pConnectUser);
                    }
                    m_Mutex.lock();
                    m_CmdList.clear();
                    m_Mutex.unlock();
                    if (m_ConnectCB != nullptr)
                        m_ConnectCB(0, nRet, m_pConnectUser);
                    continue;

                    /* log("./device.log", " ****************** tcp send %d - len: %d - ", nRet, m_CurrentLen);
                     for (int i = 0; i < m_CurrentLen; i++)
                         log("./device.log", "%02x", m_CurrentCmd[i]);
                     log("./device.log", " - type: %d \n", m_OwnType);
                     log("./device.log", " time:%s\n", __TIME__);*/
                }
                //打印命令调试
                // if (m_OwnType == CmdDevice::DEVICE_CMD_CAR && firstCmd.cmdType == CmdType::DEVICE_CMD_CTRL)

                /* time_t t;
                 t = time(NULL);
                 tm tt;
                 localtime_s(&tt, &t);*/
                /* log("./device.log", " ****************** tcp send %d - len: %d - ", nRet, m_CurrentLen);
                 for (int i = 0; i < m_CurrentLen; i++)
                  log("./device.log", " %x", m_CurrentCmd[i]);
                 log("./device.log", " - sendd type: %d cmdtype: %d cmd: %d", m_OwnType, firstCmd.cmdType, firstCmd.currentCmd);
                 log("./device.log", " time:%s\n",  __TIME__);*/
                //}
                m_IsReconnect = false;
                memset(srcCmd, 0, 128);
                if (m_DeviceType == SROD_DEVICE_DIGITAL)
                    RecvLen = 128;
                if (RecvLen == 0)
                    continue;
                //auto begin = high_resolution_clock::now();
                nRet = RecvCmd(srcCmd, RecvLen, Timeout);
                //auto end = high_resolution_clock::now();
                //duration<double, std::milli> diff = end - begin;
                //log("./device.log", " ****************** tcp diff %f - ret: %d\n", diff.count(), ret);
                if (nRet > 0)
                {
                    int ret = Srod::Error::SROD_ERR_SUCCESS;
                    if (m_DeviceType == SROD_DEVICE_DIGITAL)
                        ret = CheckRecvData(srcCmd, nRet);
                    else if (m_DeviceType == SROD_DEVICE_ANALOG)
                        ret = CheckRecvData_Old(srcCmd, nRet);
                    if (ret != Srod::Error::SROD_ERR_SUCCESS && nResendTimes > 0)
                    {
                        nResendTimes--;
                        goto RESEND;
                    }
                    if (m_ConnectCB != nullptr)
                        m_ConnectCB(0, nRet, m_pConnectUser);
                }
                else if (nRet <= 0 && nResendTimes > 0)
                {
                    if (Timeout == 300)
                    {
                        log("./device.log", " ****************** tcp recv %d - len: %d - ", nRet, m_CurrentLen);
                        for (int i = 0; i < m_CurrentLen; i++)
                            log("./device.log", " %x", m_CurrentCmd[i]);
                        log("./device.log", " - type: %d cmd: %d\n", m_OwnType, firstCmd.currentCmd);
                        nResendTimes--;
                        goto RESEND;
                    }
                    if (Timeout == 100)
                    {
                        if (m_ConnectCB != nullptr)
                            m_ConnectCB(-1, nRet, m_pConnectUser);
                    }
                }
            }
            continue;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    return;

}

void DeviceSessionNew::ThreadFunc1()
{
    // while (true)
    // {
    // if (m_List.size() > 0)
    //  {
    //uint8_t srcCmd[128] = { 0 };
    //int cmdLen = 0;
    //int Timeout = 0;
    //int RecvLen = 0;
    //m_Mutex1.lock();
    //std::string cmd = m_List.front();
    //m_List.pop_front();


    //uint8_t p_cmd[18] = { 0 };
    //// memset(p_cmd, 0, 18);
    //cmd.erase(std::remove_if(cmd.begin(), cmd.end(), [](char c)
    //{
    //    return (c == ' ');
    //}), cmd.end());

    //for (int i = 0; i < 18; ++i)
    //{
    //    char sz[1] = { 0 };

    //    std::string tmp = cmd.substr(2 * i, 2);
    //    int m = 0;
    //    //sprintf(sz, "%02x ", tmp.c_str());
    //    //p_cmd[i] = (uint8_t)sz;
    //    //str += sz;
    //    for (int j = 0; j < 2; j++)
    //    {
    //        if (tmp[j] >= '0' && tmp[j] <= '9')
    //            m = m * 16 + tmp[j] - '0';
    //        else
    //            m = m * 16 + tmp[j] - 'a' + 10;
    //    }
    //    p_cmd[i] = m;
    //}



    //        int nRet = m_ConnectorUsb->Send(p_cmd, 18);
    //        /* log("./device.log", " ****************** serial recv %d - len: %d - ", 18);
    //         for (int i = 0; i < 18; i++)
    //        	 log("./device.log", " %x", p_cmd[i]);
    //         log("./device.log", " - type: %d lalala\n", m_OwnType);*/
    //        if (nRet < 0)
    //        {
    //            m_ConnectorUsb = new TcpIpConnector(1, 1);
    //            m_ConnectorUsb->Open("192.168.16.251", 9999);
    //            int nRet = m_ConnectorUsb->Send((uint8_t*)cmd.c_str(), 18);
    //            if (nRet < 0)
    //            {
    //                m_ConnectorUsb = new TcpIpConnector(1, 1);
    //                m_ConnectorUsb->Open("192.168.16.251", 9999);
    //                int nRet = m_ConnectorUsb->Send((uint8_t*)cmd.c_str(), 18);
    //                return nRet;
    //            }
    //        }
    //        memset(srcCmd, 0, 128);
    //        RecvLen = 128;
    //        auto begin = high_resolution_clock::now();
    //        nRet = RecvCmd(srcCmd, RecvLen, 300);
    //        if (nRet > 0)
    //        {
    //            if (srcCmd[14] == 0x1c)
    //                continue;
    //            if (srcCmd[14] == 0x01)
    //            {
    //                自动聚焦开启状态
    //            }
    //        }
    //        m_Mutex1.unlock();
    //        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    //        return 0;
    //    }
    //}

}

void DeviceSessionNew::StartQueryTimer(int p_msec)
{
    m_QueryTimer.Start(p_msec, std::bind(&DeviceSessionNew::QueryTimeout, this));
}

void DeviceSessionNew::StopQueryTimer()
{
    m_QueryTimer.Stop();
}

void DeviceSessionNew::QueryTimeout()
{
    //if (m_OwnType == CmdDevice::DEVICE_CMD_CAR)
    //{
    //	//查询辅光灯
    //	SrodCarAttr p_CarAttr;
    //	p_CarAttr.set_op(Srod::Device::OP_GET);
    //	p_CarAttr.set_type(Srod::Device::CAR_ATTR_ASSIST_LIGHT);
    //	CmdStruct carAttr;
    //	carAttr.cmdDevice = CmdDevice::DEVICE_CMD_CAR;
    //	carAttr.cmdType = CmdType::DEVICE_CMD_ATTRIBUTE;
    //	carAttr.currentCmd = p_CarAttr.type();
    //	carAttr.carAttr = p_CarAttr;
    //	m_CmdList.push_back(carAttr);

    //}
    CmdStruct QueryCmd;
    QueryCmd.cmdDevice = m_OwnType;
    QueryCmd.cmdType = CmdType::DEVICE_CMD_STATUS;
    m_Mutex.lock();
    CheckCmdList();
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
    m_CmdList.push_back(QueryCmd);
    if (m_DeviceType == SROD_DEVICE_ANALOG && m_OwnType == CmdDevice::DEVICE_CMD_CAR)
    {
        QueryCmd.cmdDevice = CmdDevice::DEVICE_CMD_PTZ;
        m_CmdList.push_back(QueryCmd);
    }
    m_Mutex.unlock();
}

int DeviceSessionNew::CheckRecvData(uint8_t* p_RecvData, int p_len)
{
    int nHeadPos = 0;
    int nTailPos = 0;
    /*if (m_OwnType == CmdDevice::DEVICE_CMD_CAR)
    {
       log("./device.log", " ****************** tcp recv %d - len: %d - ", p_len);
       for (int i = 0; i < p_len; i++)
    	   log("./device.log", "-%x-", p_RecvData[i]);
       log("./device.log", " - type: %d \n", m_OwnType);
    }*/
    for (int i = 0; i < p_len - 1; i++)
    {
        if (p_RecvData[i] == (uint8_t)0xAA && p_RecvData[i + 1] == (uint8_t)0xAA)
        {
            nHeadPos = i;
            for (int j = i + 2; j < p_len; j++)
            {
                if (p_RecvData[j] == (uint8_t)0xAA)
                {
                    nTailPos = j;
                    break;
                }
                else
                    continue;
            }
        }
    }

    if (nTailPos - nHeadPos <= 10)
        return 1;
    //新增收到命令为2c0502时，将命令回调出去
    if (m_OwnType == CmdDevice::DEVICE_CMD_CABLECAR)
    {
        //应答命令为设置命令 直接退出 2c0502时，回调，给小车发收线命令
        if (p_RecvData[nHeadPos + 7] == (uint8_t)0x2c && p_RecvData[nHeadPos + 8] == (uint8_t)0x05 && p_RecvData[nHeadPos + 9] == (uint8_t)0x02)
        {
            if (p_RecvData[nHeadPos + 7] == (uint8_t)0x2c && p_RecvData[nHeadPos + 8] == (uint8_t)0x05 && p_RecvData[nHeadPos + 9] == (uint8_t)0x02)
            {
                //log("./device.log", " ****************** tcp recv %d - len: %d - ", p_len);
                //for (int i = 0; i < p_len; i++)
                //	log("./device.log", "-%x-", p_RecvData[i]);
                //log("./device.log", " - type: %d \n", m_OwnType);
                int type = 1024;
                m_cbFunc(m_pUser, type, 0, nullptr, 0, nullptr, nullptr);
                return 0;
            }
        }
    }
    /*log("./device.log", " ****************** tcp recv %d - len: %d - ", p_len);
    for (int i = 0; i < p_len; i++)
    	log("./device.log", "-%x-", p_RecvData[i]);
    log("./device.log", " - type: %d \n", m_OwnType); */
    if (m_CurrentCmd[2] == (uint8_t)p_RecvData[nHeadPos + 2]
            && m_CurrentCmd[3] == (uint8_t)p_RecvData[nHeadPos + 3]
            && m_CurrentCmd[7] == (uint8_t)p_RecvData[nHeadPos + 7]
            && m_CurrentCmd[8] == (uint8_t)p_RecvData[nHeadPos + 8])
    {
        if (p_RecvData[nHeadPos + 4] == (uint8_t)0x42 && m_CurrentCmd[4] == (uint8_t)0x02)
        {
            // 应答命令为设置命令 直接退出
            //printf(" 0x42 cmd : %x %x \n", p_RecvData[nHeadPos + 7], m_CurrentCmd[8]);
            return Srod::Error::SROD_ERR_SUCCESS;
        }
        else if (p_RecvData[nHeadPos + 4] == (uint8_t)0x41 && m_CurrentCmd[4] == (uint8_t)0x01)
        {
            CmdStruct tempCmd;
            int nRet = Deserialize(tempCmd, (uint8_t*)(p_RecvData + nHeadPos), nTailPos - nHeadPos + 1);
            if (nRet == Srod::Error::SROD_ERR_SUCCESS)
            {
                char buf[1024] = { 0 };
                int size = 0;
                Srod::CallBackType::SROD_CB_TYPE type;
                if (p_RecvData[nHeadPos + 3] == (uint8_t)0x01)
                {
                    if (p_RecvData[nHeadPos + 7] == (uint8_t)0x2B)
                    {
                        size = tempCmd.cableCarStatus.ByteSizeLong();
                        tempCmd.cableCarStatus.SerializeToArray(buf, 1024);
                        type = Srod::CallBackType::SROD_CB_TYPE::CB_CABLE_CAR_STATUS;
                    }
                    else if (p_RecvData[nHeadPos + 7] == (uint8_t)0x2A)
                    {
                        size = tempCmd.cableCarAttr.ByteSizeLong();
                        tempCmd.cableCarAttr.SerializeToArray(buf, 1024);
                        type = Srod::CallBackType::SROD_CB_TYPE::CB_CABLE_CAR_ATTRIBUTE;
                    }
                    else if (p_RecvData[nHeadPos + 7] == (uint8_t)0x2C)
                    {
                        size = tempCmd.cableCarAttr.ByteSizeLong();
                        tempCmd.cableCarAttr.SerializeToArray(buf, 1024);
                        type = Srod::CallBackType::SROD_CB_TYPE::CB_CABLE_CAR_ATTRIBUTE;
                    }
                }
                else if (p_RecvData[nHeadPos + 3] == (uint8_t)0x02)
                {
                    if (p_RecvData[nHeadPos + 7] == (uint8_t)0x3B)
                    {
                        size = tempCmd.carStatus.ByteSizeLong();
                        tempCmd.carStatus.SerializeToArray(buf, 1024);
                        type = Srod::CallBackType::SROD_CB_TYPE::CB_CAR_STATUS;
                    }
                    else if (p_RecvData[nHeadPos + 7] == (uint8_t)0x3A)
                    {
                        size = tempCmd.carAttr.ByteSizeLong();
                        tempCmd.carAttr.SerializeToArray(buf, 1024);
                        type = Srod::CallBackType::SROD_CB_TYPE::CB_CAR_ATTRIBUTE;
                    }
                }
                else if (p_RecvData[nHeadPos + 3] == (uint8_t)0x03)
                {
                    if (p_RecvData[nHeadPos + 7] == (uint8_t)0x4B)
                    {
                        size = tempCmd.ptzStatus.ByteSizeLong();
                        tempCmd.ptzStatus.SerializeToArray(buf, 1024);
                        type = Srod::CallBackType::SROD_CB_TYPE::CB_PTZ_STATUS;
                    }
                    else if (p_RecvData[nHeadPos + 7] == (uint8_t)0x4A)
                    {
                        size = tempCmd.ptzAttr.ByteSizeLong();
                        tempCmd.ptzAttr.SerializeToArray(buf, 1024);
                        type = Srod::CallBackType::SROD_CB_TYPE::CB_PTZ_ATTRIBUTE;
                    }
                }
                if (size > 0)
                {
                    m_cbFunc(m_pUser, type, 0, buf, size, nullptr, nullptr);
                    return Srod::Error::SROD_ERR_SUCCESS;
                }
                else
                {
                    printf("[DEVICE] handle resp failed! %d \n", m_OwnType);
                    return -1;
                }
            }
        }
        if (p_len - nTailPos > 11)
            return CheckRecvData(p_RecvData + nTailPos + 1, p_len - nTailPos - 1);
        else
            return -2;
    }
    else if (p_RecvData[nHeadPos + 7] == (uint8_t)0x5B)
    {
        if (p_RecvData[nHeadPos + 4] == (uint8_t)0x41 && m_CurrentCmd[4] == (uint8_t)0x01 && p_RecvData[nHeadPos + 7] == (uint8_t)0x5B && p_RecvData[nHeadPos + 8] == (uint8_t)0x01)
        {
            CmdStruct tempCmd;
            int nRet = Deserialize(tempCmd, (uint8_t*)(p_RecvData + nHeadPos), nTailPos - nHeadPos + 1);
            if (nRet == Srod::Error::SROD_ERR_SUCCESS)
            {
                Srod::CallBackType::SROD_CB_TYPE type;
                char buf[1024] = { 0 };
                int size = 0;
                size = tempCmd.carAttr.ByteSizeLong();
                tempCmd.carAttr.SerializeToArray(buf, 1024);
                type = Srod::CallBackType::SROD_CB_TYPE::CB_CAR_ATTRIBUTE;
                if (size > 0)
                {
                    m_cbFunc(m_pUser, type, 0, buf, size, nullptr, nullptr);
                    return Srod::Error::SROD_ERR_SUCCESS;
                }
                else
                {
                    printf("[DEVICE] handle resp failed! %d \n", m_OwnType);
                    return -1;
                }
            }
        }
    }
    else
    {
        if (p_len - nTailPos > 11)
            return CheckRecvData(p_RecvData + nTailPos + 1, p_len - nTailPos - 1);
        else
            return -2;
    }
    return Srod::Error::SROD_ERR_SUCCESS;
}

int DeviceSessionNew::CheckRecvData_Old(uint8_t* p_RecvData, int p_len)
{
    if (p_len <= 0)
        return Srod::Error::SROD_ERR_FAILED;
    if (strstr((char*)p_RecvData, "OK") != NULL)
    {
        //std::cout << "recv OK !" << std::endl;
        return Srod::Error::SROD_ERR_SUCCESS;
    }
    /*if (m_OwnType == CmdDevice::DEVICE_CMD_CAR)
    {
    	log("./serial.log", " ****************** serial recv %d - len: %d - ", p_len);
    	for (int i = 0; i < p_len; i++)
    		log("./serial.log", " %x", p_RecvData[i]);
    	log("./serial.log", " - type: %d \n", m_OwnType);
    }*/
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

void DeviceSessionNew::CheckCmdList()
{
    if (m_CmdList.size() > 15)
    {
        m_CmdList.clear();
        printf("[DEVICE] There are too many orders for the %d \n", m_OwnType);
    }
}

int DeviceSessionNew::RecvCmd(uint8_t* p_RecvData, int p_Len, int p_Timeout)
{
#if 0
    int nRet = -1;
    if (m_DeviceType == SROD_DEVICE_DIGITAL)
        nRet = CheckRecvData(p_RecvData, p_len);
    else if (m_DeviceType == SROD_DEVICE_ANALOG)
        nRet = CheckRecvData_Old(p_RecvData, p_len);
    if (nRet == Srod::Error::SROD_ERR_SUCCESS)
    {
        m_Mutex.lock();
        memset(m_CurrentCmd, 0, 1024);
        m_CurrentLen = 0;
        m_Stop = false;
        m_RetryTimer.Stop();
        m_Mutex.unlock();
    }
#endif
    return m_Connector->Recv(p_RecvData, p_Len, p_Timeout);
}

int DeviceSessionNew::SetConnectCB(lpDeviceConnectCallback p_lpCallback, void* p_pUser)
{
    m_ConnectCB = p_lpCallback;
    m_pConnectUser = p_pUser;
    return 0;
}

int DeviceSessionNew::ChangeSerial(int p_type, const char* p_cablecar, const uint p_baud)
{
    if (m_Connector != nullptr && m_DeviceType == SROD_DEVICE_ANALOG)
        return m_Connector->SetSerial(std::string(p_cablecar));
    return 0;
}

void DeviceSessionNew::Disconnect()
{
    if (m_Connector != nullptr && m_DeviceType == SROD_DEVICE_ANALOG)
        m_Connector->Disconnect();
}


int DeviceSessionNew::SendT(std::string cmd, int p_len)
{
    int nResendTimes = 2;
    if (m_ConnectorUsb != nullptr)
    {
        m_Mutex1.lock();
        uint8_t srcCmd[18] = { 0 };
        int cmdLen = 0;
        int Timeout = 0;
        int RecvLen = 0;

        uint8_t p_cmd[18] = { 0 };
        //去掉空格
        cmd.erase(std::remove_if(cmd.begin(), cmd.end(), [](char c)
        {
            return (c == ' ');
        }), cmd.end());

        //std::string转为uint8_t*
        for (int i = 0; i < 18; ++i)
        {
            char sz[1] = { 0 };
            std::string tmp = cmd.substr(2 * i, 2);
            int m = 0;

            for (int j = 0; j < 2; j++)
            {
                if (tmp[j] >= '0' && tmp[j] <= '9')
                    m = m * 16 + tmp[j] - '0';
                else
                    m = m * 16 + tmp[j] - 'a' + 10;
            }
            p_cmd[i] = m;
        }

RESEND:
        int nRet = m_ConnectorUsb->Send(p_cmd, 18);
        /* log("./device.log", " ****************** serial recv %d - len: %d - ", 18);
         for (int i = 0; i < 18; i++)
        	 log("./device.log", " %x", p_cmd[i]);
         log("./device.log", " - type: %d lalala\n", m_OwnType);*/
        if (nRet < 0)
        {
            //if (m_ConnectCB != nullptr)
            // m_ConnectCB(-1, nRet, m_pConnectUser);
            m_ConnectorUsb->Close();
            m_ConnectorUsb->Open("192.168.16.251", 9999);
            // int ret = m_ConnectorUsb->Reconnect(3000);
            /*while (ret != 0)
                ret = m_ConnectorUsb->Reconnect(3000);*/

            if (nResendTimes >= 0 )
            {
                nResendTimes--;
                goto RESEND;
            }

        }
        // if (m_ConnectCB != nullptr)
        // m_ConnectCB(0, nRet, m_pConnectUser);
        memset(srcCmd, 0, 18);
        RecvLen = 18;
        nRet = m_ConnectorUsb->Recv(srcCmd, RecvLen, 300);
        /* log("./device.log", " ****************** serial recv %d - len: %d - ", 18);
         for (int i = 0; i < 18; i++)
        	 log("./device.log", " %x", srcCmd[i]);
         log("./device.log", " - type: %d dididilalala\n", m_OwnType);
         if (nRet > 0)*/
        if (nRet < 0)
        {
            m_ConnectorUsb->Close();
            m_ConnectorUsb->Open("192.168.16.251", 9999);
            // int ret = m_ConnectorUsb->Reconnect(3000);
            /*while (ret != 0)
            	ret = m_ConnectorUsb->Reconnect(3000);*/

            if (nResendTimes >= 0)
            {
                nResendTimes--;
                goto RESEND;
            }
            //if (srcCmd[6] == 0x1c)
            //{
            //    //此时表示是控制命令，不需要解析返回命令
            //    m_Mutex1.unlock();
            //    std::this_thread::sleep_for(std::chrono::milliseconds(100));
            //    //return 0;
            //    return 0;
            //}
            //int aaa = 0;
            //if (srcCmd[14] == 0x01)
            //{
            //    m_Mutex1.unlock();
            //    int bbb = 0;
            //    //自动聚焦开启状态
            //    return 1;
            //}
        }
        m_Mutex1.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        //return 0;
        return 0;
    }
}
