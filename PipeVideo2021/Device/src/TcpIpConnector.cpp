#include "TcpIpConnector.h"


TcpIpConnector::TcpIpConnector(const int p_nIPProtocol, const int p_nNetProtocol) : m_Socket(p_nIPProtocol, p_nNetProtocol)
{
    TcUnsSocket::InitWinsock();
    m_Thread = nullptr;
    m_OwnType = CmdDevice::DEVICE_CMD_UNKNOW;
}

int TcpIpConnector::Open()
{
    int nRet = m_Socket.Open();
    if (nRet != 0)
    {
        printf("%s %d socket open failed! \n", __FUNCTION__, __LINE__);
        return nRet;
    }
}

int TcpIpConnector::Open(std::string p_serialorip, uint p_baudorport)
{
    int nRet = m_Socket.Open();
    if (nRet != 0)
    {
        printf("%s %d socket open failed! \n", __FUNCTION__, __LINE__);
        return nRet;
    }
    int Ret = m_Socket.Connect(p_serialorip.c_str(), p_baudorport, 50);
    if (Ret != 0)
    {
        //printf("%s %d socket Connect failed!  IP: %s Port: %d\n", __FUNCTION__, __LINE__, m_IP.c_str(), m_nPort);
        m_Socket.Close();
        return Ret;
    }
    return Ret;
}

int TcpIpConnector::Open(CmdDevice p_Device, SrodDevice p_deviceInfo)
{
    int nRet = m_Socket.Open();
    if (nRet != 0)
    {
        printf("%s %d socket open failed! \n", __FUNCTION__, __LINE__);
        return nRet;
    }
    int ret = 0;
    m_OwnType = p_Device;
    switch (p_Device)
    {
    case CmdDevice::DEVICE_CMD_CABLECAR:
        m_IP = p_deviceInfo.cable_car_ip();
        m_nPort = p_deviceInfo.cable_car_port();
        ret = -1001;
        break;
    case CmdDevice::DEVICE_CMD_CAR:
        m_IP = p_deviceInfo.car_ip();
        m_nPort = p_deviceInfo.car_port();
        ret = -1002;
        break;
    case CmdDevice::DEVICE_CMD_PTZ:
        m_IP = p_deviceInfo.ptz_ip();
        m_nPort = p_deviceInfo.ptz_port();
        ret = -1003;
        break;
    }
    if (m_IP.length() <= 0 || m_nPort <= 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    nRet = m_Socket.Connect(m_IP.c_str(), m_nPort, 50);
    if (nRet != 0)
    {
        //printf("%s %d socket Connect failed!  IP: %s Port: %d\n", __FUNCTION__, __LINE__, m_IP.c_str(), m_nPort);
        m_Socket.Close();
        return ret;
    }
    return nRet;
}

int TcpIpConnector::Close()
{
    m_Mutex.lock();
    m_Socket.Close();
    m_Mutex.unlock();
    return 0;
}

int TcpIpConnector::Send(uint8_t* p_Cmd, int p_len)
{
    m_Mutex.lock();
    int nRet = m_Socket.SendTcp((char*)p_Cmd, p_len, 0);
    m_Mutex.unlock();
    return nRet;
}

int TcpIpConnector::Recv(uint8_t* p_CmdOut, int p_Len, int p_TimeoutMsc)
{
    int len = 0;
    m_Mutex.lock();
    len = m_Socket.RecvTcp((char*)p_CmdOut, p_Len, p_TimeoutMsc);
    m_Mutex.unlock();
    return len;
}

int TcpIpConnector::Reconnect(int p_TimeoutMsc)
{
    if (m_IP.length() <= 0 || m_nPort <= 0)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    return m_Socket.Connect(m_IP.c_str(), m_nPort, p_TimeoutMsc);
}

int TcpIpConnector::SetSerial(std::string p_serialorip)
{
    return 0;
}

void TcpIpConnector::Disconnect()
{
}

void TcpIpConnector::RecvThread()
{
    while (1)
    {
        memset(m_RecvData, 0, 1024);
        int nRet = m_Socket.RecvTcp(m_RecvData, 1023, 100);
        if (nRet == EAGAIN)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            continue;
        }

        if (nRet <= 0)
        {
            //printf("%s %d socket recv failed! ret: %d \n", __FUNCTION__, __LINE__, nRet);
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
            continue;
        }

        if (m_RecvCallback != nullptr && m_User != nullptr)
            m_RecvCallback((char*)m_RecvData, nRet, m_User);
    }
}

void TcpIpConnector::StartRecv()
{
    m_Thread = new std::thread(&TcpIpConnector::RecvThread, this);
    m_Thread->detach();
}

void TcpIpConnector::StopRecv()
{
    if (m_Thread != nullptr)
    {
        delete m_Thread;
        m_Thread = nullptr;
    }
}

void TcpIpConnector::ReconnectFunc()
{
}
