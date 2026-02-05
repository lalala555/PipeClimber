#pragma once
#include "Connector.h"
#include "../../common/socket/TcUnsSocket.h"
#include <thread>
//#pragma comment(lib, "WS2_32")

class TcpIpConnector : public Connector
{
public:
    TcpIpConnector(const int p_nIPProtocol = ENM_IP_V4, const int p_nNetProtocol = ENM_USE_TCP);

    virtual int Open();
    virtual int Open(std::string p_serialorip, uint p_baudorport);
    virtual int Open(CmdDevice p_Device, SrodDevice p_deviceInfo);
    virtual int Close();
    virtual int Send(uint8_t* p_CmdIn, int p_len);
    virtual int Recv(uint8_t* p_CmdOut, int p_Len, int p_TimeoutMsc);
    virtual int Reconnect(int p_TimeoutMsc);
    virtual int SetSerial(std::string p_serialorip);
    virtual void Disconnect();

private:
    void RecvThread();
    void StartRecv();
    void StopRecv();
    void ReconnectFunc();

private:
    TcUnsSocket     m_Socket;
    char            m_RecvData[1024];
    CmdDevice       m_OwnType;
    std::mutex      m_Mutex;
    std::string     m_IP;
    int             m_nPort;

    std::thread*    m_Thread;
    std::thread*    m_ReconnectThread;
};