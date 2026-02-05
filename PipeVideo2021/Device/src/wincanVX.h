#pragma once
#include <thread>
#include "SrodCallback.h"
#include "serial.h"
#include "../../common/socket/TcUnsSocket.h"

class WincanVX
{
public:
    WincanVX();
    static WincanVX* Instance();
    static WincanVX* GetInstance();
    static void ClearInstance();

    int InitWincanVX(lpWincanVXCallback p_func, void* p_user, std::string p_serial, int p_baud);
    void UninitWincanVX();
    int StartThread();
    void StopThread();
    int SetSerialPort(std::string p_serial, int p_baud);
    void WincanVXStatus(void* p_buf, int p_len);

private:
    void ThreadFunc();
    void ThreadFuncPosm();
    void Int2String(const int& p_int, std::string& p_string);
    void String2Int(int& p_int, const std::string& p_string);
    void Float2String(const float& p_float, std::string& p_string);
    void String2Float(float& p_float, const std::string& p_string);

    void BuildCmd(char* p_cmd, const std::string& p_str, int p_len);
    int ParseCmd(char* p_cmd, int len);
    int ParseCmdPosm(char* p_cmd, int len);

private:
    static WincanVX* m_Instance;
    std::thread* m_Thread;
    std::thread* m_ThreadPosm;
    lpWincanVXCallback m_func;
    void* m_User;
    char m_RecvDataBuf[24];
    serial::Serial* m_Serial;
    bool m_TheadStop;
    bool m_TheadStopPosm;
    TcInetAddr toAddr;
};