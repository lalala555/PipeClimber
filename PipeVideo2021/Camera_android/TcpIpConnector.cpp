#include "TcpIpConnector.h"
//#include "SrodError.pb.h"
//#include "../../common/proto/SrodError.pb.h"
#include "UsbCameraSdk.h"

void log(const char* p_format, ...)
{
    /*char szBuff[1024] = { 0 };
    va_list arg;
    va_start(arg, p_format);
    int nLen = 0;
    #ifdef WIN32
    nLen = vsprintf_s(szBuff, p_format, arg);
    #else
    nLen = vsprintf(szBuff, p_format, arg);
    #endif
    va_end(arg);

    if (nLen <= 0)
        return;

    FILE* pf;
    #ifdef WIN32
    fopen_s(&pf, "UsbCamera.log", "ab+");
    #else
    fopen("UsbCamera.log", "ab+");
    #endif
    if (nullptr == pf)
        return;

    fwrite(szBuff, 1, nLen, pf);
    fclose(pf);*/

}

TcpIpConnector::TcpIpConnector(const int p_nIPProtocol, const int p_nNetProtocol) : m_Socket(p_nIPProtocol, p_nNetProtocol)
{
    TcUnsSocket::InitWinsock();
    m_Thread = nullptr;
}

int TcpIpConnector::Open()
{
    int nRet = m_Socket.Open();
    if (nRet != 0)
    {
        printf("%s %d socket open failed! \n", __FUNCTION__, __LINE__);
        return nRet;
    }
    return nRet;
}

int TcpIpConnector::Open(const char* p_ip, const int p_port)
{
    int nRet = m_Socket.Open();
    if (nRet != 0)
    {
        log(" socket open failed!");
        printf("%s %d socket open failed! \n", __FUNCTION__, __LINE__);
        return nRet;
    }
    std::string ip = std::string(p_ip);
    m_IP = ip;
    m_nPort = p_port;
    int ret = 0;
    // m_OwnType = p_Device;

    nRet = m_Socket.Connect(m_IP.c_str(), m_nPort, 50);
    if (nRet != 0)
    {
        log("socket Connect failed!");
        printf("%s %d socket Connect failed!  IP: %s Port: %d\n", __FUNCTION__, __LINE__, m_IP.c_str(), m_nPort);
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
        return -1;
    return m_Socket.Connect(m_IP.c_str(), m_nPort, p_TimeoutMsc);
}

void TcpIpConnector::Disconnect()
{
}

void TcpIpConnector::SetRecvCallback(lpRecvCallback p_cbFunc, void* p_user)
{
    m_RecvCallback = p_cbFunc;
    m_User = p_user;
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
