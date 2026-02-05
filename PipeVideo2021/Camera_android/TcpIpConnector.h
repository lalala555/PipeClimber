#pragma once
#include "../common/socket/TcUnsSocket.h"
//#include "TcUnsSocket.h"
#include <thread>
#include <mutex>
//#include <unistd.h>
#include <iostream>
#pragma comment(lib, "WS2_32")
#if (defined _WIN32 || defined _WIN64)
    #define CALLBACK __stdcall
    #define STDCALL __stdcall
#else
    #define CALLBACK
    #define STDCALL
#endif
typedef int(CALLBACK* lpRecvCallback)(
    char* p_RecvData,
    int p_Len,
    void* p_User
);

typedef unsigned int uint;



class TcpIpConnector
{
public:
    TcpIpConnector(const int p_nIPProtocol = ENM_IP_V4, const int p_nNetProtocol = ENM_USE_TCP);

    int Open();
    int Open(const char* p_ip, const int p_port);
    int Close();
    int Send(uint8_t* p_CmdIn, int p_len);
    int Recv(uint8_t* p_CmdOut, int p_Len, int p_TimeoutMsc);
    int Reconnect(int p_TimeoutMsc);
    void Disconnect();
    void SetRecvCallback(lpRecvCallback p_cbFunc, void* p_user);

private:
    void RecvThread();
    void StartRecv();
    void StopRecv();
    void ReconnectFunc();

private:
    TcUnsSocket     m_Socket;
    char            m_RecvData[1024];
    std::mutex      m_Mutex;
    std::string     m_IP;
    int             m_nPort;

    std::thread*    m_Thread;
    std::thread*    m_ReconnectThread;

    lpRecvCallback m_RecvCallback;
    void* m_User;
};