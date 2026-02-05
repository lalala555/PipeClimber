#include "../../common/socket/TcUnsSocket.h"
#include "../../common/socket/TcUnsTime.h"
#pragma comment(lib, "Ws2_32.lib")
#include "wincanVX.h"
#include "DeviceBase.h"
//#include "logger.h"
#include <sstream>
#include <iostream>
#include <string.h>
#include <thread>


using namespace serial;

WincanVX* WincanVX::m_Instance = nullptr;
TcUnsSocket unsSock(ENM_IP_V4, ENM_USE_UDP);

WincanVX::WincanVX()
{
    m_TheadStop = true;
    m_TheadStopPosm = true;
    m_Serial = nullptr;
    m_Thread = nullptr;
    m_ThreadPosm = nullptr;
    m_func = nullptr;
    m_User = nullptr;
    memset(m_RecvDataBuf, 0, 24);
}

WincanVX* WincanVX::Instance()
{
    if (m_Instance == nullptr)
        m_Instance = new WincanVX();
    return m_Instance;
}

WincanVX* WincanVX::GetInstance()
{
    return m_Instance;
}

void WincanVX::ClearInstance()
{
    if (m_Instance == nullptr)
        return;
    m_Instance->UninitWincanVX();
    delete m_Instance;
    m_Instance = nullptr;
}

void WincanVX::ThreadFunc()
{
    while (!m_TheadStop)
    {
        int ret = m_Serial->read((uint8_t*)m_RecvDataBuf, 7);
        if (ret <= 0)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            continue;
        }
        ParseCmd(m_RecvDataBuf, ret);
    }
    return;
}

void WincanVX::ThreadFuncPosm()
{
    unsSock.Open();
    unsSock.Bind("0.0.0.0", 15342);
    unsSock.addMembership("224.0.0.187");

    TcInetAddr fromAddr;
    while (!m_TheadStopPosm)
    {
        char szTmp[128] = { 0 };
        int recvLen = unsSock.RecvUdp(szTmp, 128, fromAddr, 500);
        if (0 > recvLen)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            continue;
        }


        // printf("%s %d %s client recv '%s' len:%d from %s:%d\n", filename(__FILE__), __LINE__, __FUNCTION__, szTmp, recvLen, fromAddr.GetIP(), fromAddr.GetPORT());


        ParseCmdPosm(szTmp, recvLen);
    }
    return;
}

void WincanVX::Int2String(const int & p_int, std::string & p_string)
{
    p_string = std::to_string(p_int);
}

void WincanVX::String2Int(int & p_int, const std::string & p_string)
{
    std::istringstream isa_str(p_string);
    isa_str >> p_int;
}

void WincanVX::Float2String(const float & p_float, std::string & p_string)
{
    int decimal = p_float * 100;
    std::ostringstream isa_str;
    isa_str << decimal / 100.0;
    p_string = isa_str.str();
}

void WincanVX::String2Float(float & p_float, const std::string & p_string)
{
    std::istringstream isa_str(p_string);
    isa_str >> p_float;
}

void WincanVX::BuildCmd(char* p_cmd, const std::string& p_str, int p_len)
{
    if (p_str.length() > p_len)
        memcpy(p_cmd, p_str.c_str(), p_len);
    else
    {
        int len = p_len - p_str.length();
        memcpy(p_cmd, " ", len);
        memcpy(p_cmd + len, p_str.c_str(), p_str.length());
    }
}

int WincanVX::InitWincanVX(lpWincanVXCallback p_func, void* p_user, std::string p_serial, int p_baud)
{
    TcUnsSocket::InitWinsock();
    unsSock.Open();
    toAddr.SetIP("224.0.0.187");
    toAddr.SetPORT(15342);
    m_func = p_func;
    m_User = p_user;
    if (m_Serial == nullptr)
    {
        m_Serial = new Serial(p_serial, p_baud);
        if (!m_Serial->isOpen())
        {
            m_Serial->close();
            delete m_Serial;
            m_Serial = nullptr;
            return Srod::Error::SROD_ERR_NOT_OPENED;
        }
    }
    m_Serial->setTimeout(Timeout::max(), 30, 0, 0, 0);
    StartThread();

    return 0;
}

void WincanVX::UninitWincanVX()
{
    StopThread();
    m_func = nullptr;
    m_User = nullptr;
    if (m_Serial != nullptr)
    {
        delete m_Serial;
        m_Serial = nullptr;
    }
    TcUnsSocket::UninitWinsock();
}

int WincanVX::StartThread()
{
    m_TheadStop = false;
    if (m_Thread == nullptr)
    {
        m_Thread = new std::thread(&WincanVX::ThreadFunc, this);
        m_Thread->detach();
    }
    m_TheadStopPosm = false;
    if (m_ThreadPosm == nullptr)
    {
        m_ThreadPosm = new std::thread(&WincanVX::ThreadFuncPosm, this);
        m_ThreadPosm->detach();
    }
    return 0;
}

void WincanVX::StopThread()
{
    if (m_Serial != nullptr)
        m_Serial->close();
    m_TheadStop = true;
    m_TheadStopPosm = true;
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    if (m_Thread != nullptr)
    {
        delete m_Thread;
        m_Thread = nullptr;
    }
    if (m_ThreadPosm != nullptr)
    {
        delete m_ThreadPosm;
        m_ThreadPosm = nullptr;
    }
}

int WincanVX::SetSerialPort(std::string p_serial, int p_baud)
{
    if (m_Serial == nullptr)
        return Srod::Error::SROD_ERR_NOT_OPENED;
    m_Serial->close();
    m_Serial->setPort(p_serial);
    m_Serial->setBaudrate(p_baud);
    m_Serial->open();
    if (!m_Serial->isOpen())
    {
        m_Serial->close();
        delete m_Serial;
        m_Serial = nullptr;
        return Srod::Error::SROD_ERR_NOT_OPENED;
    }
    return 0;
}

void WincanVX::WincanVXStatus(void* p_buf, int p_len)
{
    if (m_Serial == nullptr)
        return;
    Srod::Device::WincanVXstatus wincan;
    int nRet = PBSerializer<Srod::Device::WincanVXstatus>::ParseFromArray(wincan, p_buf, p_len);
    if (nRet != 0)
        return;
    short temp;
    char buf[128] = { 0 };
    char* head = nullptr;
    memcpy(buf, "SINGA,", 6);
    head = buf + 6;
    std::string distance;
    Float2String(wincan.distance(), distance);
    memcpy(head, distance.c_str(), distance.length());
    head += distance.length();
    *head = ',';
    head++;
    std::string speed;
    Float2String(wincan.speed(), speed);
    memcpy(head, speed.c_str(), speed.length());
    head += speed.length();
    *head = ',';
    head++;
    std::string angleFR;
    Int2String(wincan.angle1(), angleFR);
    memcpy(head, angleFR.c_str(), angleFR.length());
    head += angleFR.length();
    *head = ',';
    head++;
    std::string angleLR;
    Int2String(wincan.angle2(), angleLR);
    memcpy(head, angleLR.c_str(), angleLR.length());
    head += angleLR.length();
    *head = ',';
    head++;
    std::string angle;
    Int2String(wincan.angle_camera(), angle);
    memcpy(head, angle.c_str(), angle.length());
    head += angle.length();
    *head = ',';
    head++;
    std::string height;
    Int2String(wincan.height(), height);
    memcpy(head, height.c_str(), height.length());
    head += height.length();
    *head = ',';

    m_Serial->write((uint8_t*)buf, strlen(buf));
    //memcpy(str, 0, 128);
    //memcpy(str, buf, strlen(buf));
    unsSock.SendUdp(buf, strlen(buf), toAddr);

}

int WincanVX::ParseCmd(char* p_cmd, int len)
{
    if (m_func == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;

    uint8_t SrcCrc = p_cmd[len - 1];
    if (SrcCrc != CalcCRC8((uint8_t*)p_cmd, len - 1))
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    if (p_cmd[0] != (char)0x82 || p_cmd[1] != (char)0xDA)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    Srod::Device::WincanCtrlParam wincan;
    char buf[64] = { 0 };
    if (p_cmd[2] == (char)0x01)
        wincan.set_type(Srod::Device::WINCAN_CMD_DISTANCE_CLEAR);
    else if (p_cmd[2] == (char)0x02)
    {
        std::string val;
        wincan.set_type(Srod::Device::WINCAN_CMD_DISTANCE_SET);
        float meter = (uint8_t)p_cmd[4];
        uint8_t decimal = p_cmd[5];
        meter += (float)decimal / 100.0;
        meter /= 3.28;
        if (p_cmd[3] == 1)
            meter = 0 - meter;
        Float2String(meter, val);
        wincan.add_params(val);
    }
    int size = wincan.ByteSizeLong();
    bool ret = wincan.SerializeToArray(buf, 64);
    m_func(buf, &size, m_User);
    return Srod::Error::SROD_ERR_SUCCESS;
}

int WincanVX::ParseCmdPosm(char* p_cmd, int len)
{
    if (m_func == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;

    char* p_distance = strstr(p_cmd, "distance,");
    if (p_distance == NULL)
        return Srod::Error::SROD_ERR_FAILED;
    p_distance = p_distance + 9;
    std::string distance(p_distance);
    float val = 0.0;
    String2Float(val, distance);
    float valnew = val / 3.28;
    Srod::Device::WincanCtrlParam wincan;
    char buf[64] = { 0 };
    if (fabs(valnew) < 1e-6)
        wincan.set_type(Srod::Device::WINCAN_CMD_DISTANCE_CLEAR);
    else
    {
        wincan.set_type(Srod::Device::WINCAN_CMD_DISTANCE_SET);
        std::string distancenew;
        Float2String(valnew, distancenew);
        wincan.add_params(distancenew);
    }
    int size = wincan.ByteSizeLong();
    bool ret = wincan.SerializeToArray(buf, 64);
    m_func(buf, &size, m_User);
    return Srod::Error::SROD_ERR_SUCCESS;
}

