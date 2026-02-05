#pragma once
#include "DeviceSession.h"


class DeviceSessionOld : public DeviceSession
{
public:
    DeviceSessionOld(CmdDevice p_DeviceType);
    ~DeviceSessionOld();

    virtual int OpenSession(CmdDevice p_Device, SrodDevice p_deviceInfo, lpDeviceCallback p_lpCallback, void* p_pUser);
    virtual int CloseSession();
    virtual int SendCmd(CmdStruct p_Cmd);
    virtual int RecvCmd(uint8_t* p_RecvData, int p_len, int p_Timeout);
    virtual int SetConnectCB(lpDeviceConnectCallback p_lpCallback, void* p_pUser);
    virtual int ChangeSerial(int p_type, const char* p_cablecar, const uint p_baud);
    virtual void Disconnect();
    virtual int SendT(std::string cmd, int p_len);

private:
    int Serialize(CmdStruct p_ProtoCmd, uint8_t* p_Cmd, int& p_len, int& p_LenOut, int& p_TimeoutOut);
    int Deserialize(CmdStruct& p_ProtoCmd, uint8_t* p_Cmd, int p_len);
    void ThreadStart();
    void ThreadStop();
    void ThreadFunc();
    void RetryTimeout();

    void StartQueryTimer(int p_msec = 500);
    void StopQueryTimer();
    void QueryTimeout();

    int CheckRecvData(uint8_t* p_RecvData, int p_len);
    void CheckCmdList();
    int WaitTime(CmdStruct p_Cmd);


public:

private:
    std::thread*			      m_Thread;
    bool                    m_Stop;
    std::mutex              m_Mutex;
    CTimer					        m_QueryTimer;
    CTimer					        m_RetryTimer;
    int                     m_RetryTimes;
    std::list<CmdStruct>	  m_CmdList;
    Connector*				      m_Connector;
    lpDeviceCallback		    m_cbFunc;
    void*					          m_pUser;

    uint8_t					        m_CurrentCmd[1024];
    int                     m_CurrentLen;

    CmdDevice		    	      m_OwnType;
    int						          m_DeviceType;
};