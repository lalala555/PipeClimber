#pragma once
#include "DeviceBase.h"

typedef int (__stdcall* lpRecvCallback)(
    char* p_RecvData,
    int p_Len,
    void* p_User
);

typedef unsigned int uint;

class Connector
{
public:
    Connector();

    virtual int Open() = 0;
    virtual int Open(std::string p_serialorip, uint p_baudorport) = 0;
    virtual int Open(CmdDevice p_Device, SrodDevice p_DeviceInfo) = 0;
    virtual int Close() = 0;
    virtual int Send(uint8_t* p_Cmd, int p_Len) = 0;
    virtual int Recv(uint8_t* p_Cmd, int p_Len, int p_TimeoutMsc) = 0;
    virtual int Reconnect(int p_TimeoutMsc) = 0;
    virtual int SetSerial(std::string p_serialorip) = 0;
    virtual void Disconnect() = 0;
    void SetRecvCallback(lpRecvCallback p_cbFunc, void* p_user);

protected:
    lpRecvCallback m_RecvCallback;
    void* m_User;
};