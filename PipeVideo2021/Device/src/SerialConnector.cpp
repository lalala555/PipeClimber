#include "SerialConnector.h"

using namespace serial;

SerialConnector::SerialConnector() :
    m_Serial(nullptr)
    , m_ThreadStop(false)
{
}

SerialConnector::~SerialConnector()
{
    m_Serial = nullptr;
}

int SerialConnector::Open()
{
    return 0;
}

int SerialConnector::Open(std::string p_serialorip, uint p_baudorport)
{
    if (m_Serial != nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;

    if (p_baudorport == 0 || p_serialorip.length() < 3)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    m_Serial = new Serial(p_serialorip, p_baudorport);
    if (!m_Serial->isOpen())
    {
        delete m_Serial;
        m_Serial = nullptr;
        return Srod::Error::SROD_ERR_NOT_OPENED;
    }

    m_Serial->setTimeout(Timeout::max(), 30, 0, 0, 0);
    //StartRecv();
    return Srod::Error::SROD_ERR_SUCCESS;
}

int SerialConnector::Open(CmdDevice p_Device, SrodDevice p_deviceInfo)
{
    if (m_Serial != nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;;
    std::string SerialPort;
    unsigned long nBaudrate = 0;
    switch (p_Device)
    {
    case CmdDevice::DEVICE_CMD_CABLECAR:
        m_OwnType = CmdDevice::DEVICE_CMD_CABLECAR;
        SerialPort = p_deviceInfo.cable_car_com();
        nBaudrate = p_deviceInfo.cable_car_baudrate();
        break;
    case CmdDevice::DEVICE_CMD_CAR:
    case CmdDevice::DEVICE_CMD_PTZ:
        m_OwnType = CmdDevice::DEVICE_CMD_CAR;
        SerialPort = p_deviceInfo.car_com();
        nBaudrate = p_deviceInfo.car_baudrate();
        break;
    }
    if (nBaudrate == 0 || SerialPort.length() < 3)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    m_Serial = new Serial(SerialPort, nBaudrate);
    if (!m_Serial->isOpen())
    {
        delete m_Serial;
        m_Serial = nullptr;
        return Srod::Error::SROD_ERR_NOT_OPENED;
    }
    /*读到后超时、读超时、平均读超时、写超时、平均写超时*/
    m_Serial->setTimeout(Timeout::max(), 30, 0, 0, 0);
    //StartRecv();
    return Srod::Error::SROD_ERR_SUCCESS;
}

int SerialConnector::Close()
{
    if (m_Serial != nullptr)
    {
        m_Mutex.lock();
        if (m_Serial->isOpen())
            m_Serial->close();
        delete m_Serial;
        m_Serial = nullptr;
        m_Mutex.unlock();
    }
    m_Serial = nullptr;
    //StopRecv();
    return 0;
}

int SerialConnector::Send(uint8_t* p_Cmd, int p_len)
{
    if (m_Serial == nullptr || !m_Serial->isOpen())
        return 0 - Srod::Error::SROD_ERR_NOT_OPENED;
    m_Mutex.lock();
    int len = m_Serial->write(p_Cmd, p_len);
    m_Mutex.unlock();
    return len;
}

int SerialConnector::Recv(uint8_t* p_Cmd, int p_Len, int p_TimeoutMsc)
{
    if (m_Serial == nullptr || !m_Serial->isOpen())
        return 0 - Srod::Error::SROD_ERR_NOT_OPENED;
    if (!m_Serial->isOpen())
        return 0;
    int cnt = p_TimeoutMsc / 30;
    int times = 0;
    int totalLen = 0;
    while (totalLen < p_Len)
    {
        times++;
        m_Mutex.lock();
        totalLen += m_Serial->read(p_Cmd + totalLen, 128 - totalLen);
        m_Mutex.unlock();
        if (times > cnt)
            return -1;
    }
    return totalLen;
}

int SerialConnector::Reconnect(int p_TimeoutMsc)
{
    return 0;
}

int SerialConnector::SetSerial(std::string p_serialorip)
{
    if (m_Serial == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    m_Mutex.lock();
    m_Serial->setPort(p_serialorip);
    m_Serial->open();
    m_Mutex.unlock();
    return 0;
}

void SerialConnector::Disconnect()
{
    if (m_Serial != nullptr)
    {
        m_Mutex.lock();
        if (m_Serial->isOpen())
            m_Serial->close();
        m_Mutex.unlock();
    }
}

void SerialConnector::RecvThread()
{
    while (!m_ThreadStop)
    {
        m_Mutex.lock();
        memset(m_RecvData, 0, RECV_LEN);
        int nSize = m_Serial->read(m_RecvData, RECV_LEN);
        if (nSize <= 0)
        {
            m_Mutex.unlock();
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            continue;
        }
        if (m_RecvCallback != nullptr && m_User != nullptr)
            m_RecvCallback((char*)m_RecvData, nSize, m_User);
        m_Mutex.unlock();
    }
}

void SerialConnector::StartRecv()
{
    m_Thread = new std::thread(&SerialConnector::RecvThread, this);
    m_ThreadStop = false;
    m_Thread->detach();
}

void SerialConnector::StopRecv()
{
    m_ThreadStop = true;
    if (m_Thread != nullptr)
    {
        delete m_Thread;
        m_Thread = nullptr;
    }
}