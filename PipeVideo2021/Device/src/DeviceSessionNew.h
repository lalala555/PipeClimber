#pragma once
#include "DeviceSession.h"
#include <thread>

using Thread_Ptr = std::shared_ptr<std::thread>;
class DeviceSessionNew : public DeviceSession
{
public:
    DeviceSessionNew(CmdDevice p_DeviceType);
    ~DeviceSessionNew();

    virtual int OpenSession(CmdDevice p_Device, SrodDevice p_deviceInfo, lpDeviceCallback p_lpCallback, void* p_pUser);
    virtual int CloseSession();
    virtual int SendCmd(CmdStruct p_Cmd);
    virtual int RecvCmd(uint8_t* p_RecvData, int p_Len, int p_Timeout);
    virtual int SetConnectCB(lpDeviceConnectCallback p_lpCallback, void* p_pUser);
    virtual int ChangeSerial(int p_type, const char* p_cablecar, const uint p_baud);
    virtual void Disconnect();
    //usb摄像头
    virtual int SendT(std::string  cmd, int p_len);

private:
    int Serialize(CmdStruct p_ProtoCmd, uint8_t* p_Cmd, int& p_len, int& p_LenOut, int& p_TimeoutOut);
    int Deserialize(CmdStruct& p_ProtoCmd, uint8_t* p_Cmd, int p_len);
    void ThreadStart(int p_msec = 500);
    void ThreadStop();
    void ThreadFunc();
    void ThreadFunc1();

    void StartQueryTimer(int p_msec = 500);
    void StopQueryTimer();
    void QueryTimeout();

    //新协议
    int CheckRecvData(uint8_t* p_RecvData, int p_len);
    //旧改协议
    int CheckRecvData_Old(uint8_t* p_RecvData, int p_len);
    void CheckCmdList();


public:

private:
    Thread_Ptr			           m_Thread;
    // std::thread*			      m_Thread;
    // std::thread*			      m_Thread1;
    std::mutex				      m_Mutex;
    std::mutex				      m_Mutex1;
    CTimer					      m_QueryTimer;
    std::list<CmdStruct>	      m_CmdList;
    std::list<std::string>	      m_List;
    Connector*				      m_Connector;
    Connector*				      m_ConnectorUsb; //usb摄像头
    lpDeviceCallback		      m_cbFunc;
    void*					      m_pUser;
    uint8_t					      m_CurrentCmd[1024];
    int                           m_CurrentLen;
    CmdDevice		    	      m_OwnType;
    int						      m_DeviceType;
    bool                          m_ThreadStop;
    lpDeviceConnectCallback       m_ConnectCB;
    void*					      m_pConnectUser;
    bool                          m_IsReconnect;
};