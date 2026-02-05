#pragma once
#include <List>
#include <thread>
#include "Connector.h"
#include "../../common/asyn/Timer.h"


class DeviceSession
{
public:
    DeviceSession();
    ~DeviceSession();

    virtual int OpenSession(CmdDevice p_Device, SrodDevice p_deviceInfo, lpDeviceCallback p_lpCallback, void* p_pUser) = 0;
    virtual int CloseSession() = 0;
    virtual int SendCmd(CmdStruct p_Cmd) = 0;
    virtual int RecvCmd(uint8_t* p_RecvData, int p_len, int p_Timeout) = 0;
    virtual int SetConnectCB(lpDeviceConnectCallback p_lpCallback, void* p_pUser) = 0;
    virtual int ChangeSerial(int p_type, const char* p_cablecar, const uint p_baud) = 0;
    virtual void Disconnect() = 0;
    virtual int SendT(std::string cmd, int p_len) = 0;
};