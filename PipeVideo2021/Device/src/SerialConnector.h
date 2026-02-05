#pragma once
#include "Connector.h"
#include "serial.h"

#define RECV_LEN 64

class SerialConnector : public Connector
{
public:
    SerialConnector();
    ~SerialConnector();

    virtual int Open();
    virtual int Open(std::string p_serialorip, uint p_baudorport);
    virtual int Open(CmdDevice p_Device, SrodDevice p_DeviceInfo);
    virtual int Close();
    virtual int Send(uint8_t* p_CmdIn, int p_Len);
    virtual int Recv(uint8_t* p_CmdOut, int p_Len, int p_TimeoutMsc);
    virtual int Reconnect(int p_TimeoutMsc);
    virtual int SetSerial(std::string p_serialorip);
    virtual void Disconnect();

private:
    void RecvThread();
    void StartRecv();
    void StopRecv();

private:
    serial::Serial*			m_Serial;
    CmdDevice				m_OwnType;
    uint8_t					m_RecvData[RECV_LEN];
    std::thread*			m_Thread;
    std::mutex              m_Mutex;
    bool m_ThreadStop;
};