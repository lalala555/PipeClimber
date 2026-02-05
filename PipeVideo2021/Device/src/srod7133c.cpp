#include "srod7133c.h"
#include "DigitalProtocol.h"
#include "SrodDeviceApi.h"
#include <chrono>
//#include "logger.h"
#include "serial.h"

using namespace std::chrono;
using namespace serial;

int ParseCmd(char* p_cmd, int len);
int SendRespond(char* p_cmd, int p_len);
int ParseCtrlBox(char* p_cmd, int p_len);

lpJoystickCallback m_func = nullptr;
void* m_User = nullptr;
char m_RecvDataBuf[BUFF_SIZE];
int m_BufLen = 0;

std::mutex m_mutex;
Serial* m_Serial = nullptr;
bool m_TheadStop;
Srod::Device::JOYSTICK_TYPE m_Type = Srod::Device::JOYTICK_TYPE_UNKNOW;

void ThreadFunc()
{
    while (!m_TheadStop)
    {
        if (m_BufLen > 1000)
        {
            memset(m_RecvDataBuf, 0, BUFF_SIZE);
            m_BufLen = 0;
        }
        //auto begin = high_resolution_clock::now();
        m_mutex.lock();
        int ret = m_Serial->read((uint8_t*)(m_RecvDataBuf + m_BufLen), BUFF_SIZE - m_BufLen);
        m_mutex.unlock();
        m_BufLen += ret;
        //auto end = high_resolution_clock::now();
        //duration<double, std::milli> diff = end - begin;
        //char log1[64] = { 0 };
        //sprintf(log1, "*************  ParseCmd len %d ** %f\n", ret, diff.count());
        //log("./joystick.log", " **************** www **************\n");
        if (ret <= 0)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            continue;
        }
        //ParseCmd(m_RecvDataBuf, m_BufLen);
        if (m_Type == Srod::Device::JOYTICK_TYPE_7133C)
            ParseCmd(m_RecvDataBuf, m_BufLen);
        else if (m_Type == Srod::Device::JOYTICK_TYPE_CTRLBOX)
            ParseCtrlBox(m_RecvDataBuf, m_BufLen);
    }
    return;
}

Srod7133C::Srod7133C()
{
    memset(m_RecvDataBuf, 0, BUFF_SIZE);
    m_BufLen = 0;
    m_TheadStop = true;
    m_Serial = nullptr;
    m_Thread = nullptr;
}

int Srod7133C::InitJoystick(lpJoystickCallback p_func, void* p_user, std::string p_serial, int p_baud)
{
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
    m_Serial->setTimeout(Timeout::max(), 50, 0, 0, 0);
    return 0;
}

void Srod7133C::UninitJoystick()
{
    StopThread();
    m_func = nullptr;
    m_User = nullptr;
    if (m_Serial != nullptr)
    {
        delete m_Serial;
        m_Serial = nullptr;
    }
}

void Srod7133C::SetJoystickType(Srod::Device::JOYSTICK_TYPE p_type)
{
    m_Type = p_type;
}

int Srod7133C::StartThread()
{
    m_TheadStop = false;
    if (m_Thread == nullptr)
    {
        m_Thread = new std::thread(ThreadFunc);
        m_Thread->detach();
    }
    return 0;
}

void Srod7133C::StopThread()
{
    if (m_Serial != nullptr)
        m_Serial->close();
    m_TheadStop = true;
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    if (m_Thread != nullptr)
    {
        delete m_Thread;
        m_Thread = nullptr;
    }
}

int Srod7133C::SetSerialPort(int p_type, std::string p_serial, int p_baud)
{
    if (m_Serial == nullptr)
        return Srod::Error::SROD_ERR_NOT_OPENED;
    m_Type = (Srod::Device::JOYSTICK_TYPE)p_type;
    m_mutex.lock();
    m_Serial->close();
    m_Serial->setPort(p_serial);
    m_Serial->setBaudrate(p_baud);
    m_Serial->open();
    if (!m_Serial->isOpen())
    {
        m_Serial->close();
        delete m_Serial;
        m_Serial = nullptr;
        m_mutex.unlock();
        return Srod::Error::SROD_ERR_NOT_OPENED;
    }
    m_mutex.unlock();
    return 0;
}

void Srod7133C::JoystickStatus(void* p_buf, int p_len)
{
    Srod::Device::JoystickStatus joystick;
    int nRet = PBSerializer<Srod::Device::JoystickStatus>::ParseFromArray(joystick, p_buf, p_len);
    if (nRet != 0)
        return ;
    short temp;
    char buf[64] = { 0 };
    buf[0] = (uint8_t)0xAA;
    buf[1] = (uint8_t)0xAA;
    buf[2] = (uint8_t)0xF1;
    buf[3] = (uint8_t)0x07;
    buf[4] = (uint8_t)0x02;
    buf[5] = (uint8_t)29;
    buf[6] = (uint8_t)28;
    buf[7] = (uint8_t)0x6B;
    buf[8] = (uint8_t)0x50;
    temp = joystick.car_anglev();
    buf[9] = (uint8_t)(2);
    buf[10] = (uint8_t)((temp >> 8) & 0xFF);
    buf[11] = (uint8_t)(temp & 0xFF);
    temp = joystick.car_angleh();
    buf[12] = (uint8_t)(2);
    buf[13] = (uint8_t)((temp >> 8) & 0xFF);
    buf[14] = (uint8_t)(temp & 0xFF);
    temp = joystick.car_pressure();
    buf[15] = (uint8_t)(2);
    buf[16] = (uint8_t)((temp >> 8) & 0xFF);
    buf[17] = (uint8_t)(temp & 0xFF);
    temp = joystick.car_height();
    buf[18] = (uint8_t)(2);
    buf[19] = (uint8_t)((temp >> 8) & 0xFF);
    buf[20] = (uint8_t)(temp & 0xFF);
    float fval = joystick.car_speed();
    temp = fval;
    buf[21] = (uint8_t)(3);
    buf[22] = (uint8_t)((temp >> 8) & 0xFF);
    buf[23] = (uint8_t)(temp & 0xFF);
    buf[24] = (uint8_t)(fval * 100 - temp * 100);
    fval = joystick.car_distance();
    temp = fval;
    buf[25] = (uint8_t)(3);
    buf[26] = (uint8_t)((temp >> 8) & 0xFF);
    buf[27] = (uint8_t)(temp & 0xFF);
    buf[28] = (uint8_t)(fval * 100 - temp * 100);
    buf[29] = (uint8_t)(joystick.mainlight());
    buf[30] = (uint8_t)(joystick.sublight());
    buf[31] = (uint8_t)(joystick.backlight());
    buf[32] = (uint8_t)(joystick.car_gear());
    buf[33] = (uint8_t)(joystick.turn_gear());
    temp = 0;
    temp |= joystick.defog();
    if (joystick.record() == 1)
        temp |= (char)0x02;
    if (joystick.laser() == 1)
        temp |= (char)0x08;
    buf[34] = (uint8_t)(temp);
    uint16_t crc = DigitalProtocol::crc16CcittFalse((uint8_t*)buf + 2, 33);
    uint8_t crc16H = (crc >> 8) & 255;
    uint8_t crc16L = crc & 255;
    buf[35] = crc16H;
    buf[36] = crc16L;
    int len = DigitalProtocol::EscapeSendCmd((uint8_t*)buf + 2, 35);
    buf[2 + len] = (uint8_t)0xAA;
    m_mutex.lock();
    if (m_Serial != nullptr && m_Serial->isOpen())
        m_Serial->write((uint8_t*)buf, len + 3);
    m_mutex.unlock();
}

void Srod7133C::JoystickChannel(int p_channel)
{
    if (m_Serial != nullptr && m_Serial->isOpen())
    {
        char buf[16] = { 0 };
        int Y = 0x95 + p_channel;
        buf[0] = (char)0x5A;
        buf[1] = (char)0x5A;
        buf[2] = (char)0;
        buf[3] = (char)0;
        buf[4] = (char)0x5A;
        buf[5] = (char)0x80;
        buf[6] = (char)0x05;
        buf[7] = (char)0x02;
        buf[8] = (char)p_channel;
        buf[9] = (char)0;
        buf[10] = (char)Y;
        buf[11] = (char)0x0D;
        buf[12] = (char)0x0A;
        m_mutex.lock();
        if (m_Serial != nullptr)
            m_Serial->write((uint8_t*)buf, 13);
        m_mutex.unlock();
    }
}

int Srod7133C::GetJoystickChannel()
{
    if (m_Serial != nullptr && m_Serial->isOpen())
    {
        char buf[13] = { 0 };
        buf[0] = (char)0x5A;
        buf[1] = (char)0x5A;
        buf[2] = (char)0;
        buf[3] = (char)0;
        buf[4] = (char)0x5A;
        buf[5] = (char)0x80;
        buf[6] = (char)0x06;
        buf[7] = (char)0x02;
        buf[8] = (char)0;
        buf[9] = (char)0;
        buf[10] = (char)0x96;
        buf[11] = (char)0x0D;
        buf[12] = (char)0x0A;

        m_mutex.lock();
        uint8_t buffer[13] = {0};
        int ret = 0;
        int value = 1;
        if (m_Serial != nullptr)
        {
            m_Serial->write((uint8_t*)buf, 13);
            ret = m_Serial->read(buffer, 13);
            value = (int)buffer[8];
        }

        m_mutex.unlock();
        if (ret > 0)
            return value;
    }
    return 0;
}

int ParseCmd(char* p_cmd, int len)
{
    int i = 0;
    while (p_cmd[i] != (char)0xAA && p_cmd[i + 1] != (char)0xAA)
    {
        if (i >= len - 1)
        {
            memset(p_cmd, 0, len);
            m_BufLen -= len;
            return Srod::Error::SROD_ERR_NOT_FOUND;
        }
        i++;
    }
    int head = i;
    if (head + 2 < len)
    {
        if (p_cmd[head + 2] == (char)0xAA)
            head++;
    }
    i = head + 2;
    while (p_cmd[i] != (char)0xAA)
    {
        if (i >= len)
        {
            char temp[BUFF_SIZE] = { 0 };
            memcpy(temp, p_cmd + head, len - head);
            memset(p_cmd, 0, len);
            memcpy(p_cmd, temp, len - head);
            m_BufLen = len - head;
            return Srod::Error::SROD_ERR_NOT_ENOUGH_BUF;
        }
        i++;
    }
    int tail = i;

    char cmd[64] = { 0 };
    int cmdLen = tail - head + 1;
    int laveLen = len - tail - 1;
    memcpy(cmd, p_cmd + head, cmdLen);

    if (tail + 1 >= len)
    {
        memset(p_cmd, 0, len);
        m_BufLen -= len;
    }
    else
    {
        char temp[BUFF_SIZE] = { 0 };
        memcpy(temp, p_cmd + tail + 1, laveLen);
        memset(p_cmd, 0, len);
        memcpy(p_cmd, temp, laveLen);
        m_BufLen = laveLen;
    }

    if (cmdLen < 11)
    {
        if (laveLen > 11)
            return ParseCmd(p_cmd, laveLen);
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    }

    DigitalProtocol::EscapeRecvCmd((uint8_t*)cmd + 2, cmdLen - 3);
    if (cmd[2] != (char)0xF3 || cmd[7] != (char)0x6C)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    uint16_t crc = DigitalProtocol::crc16CcittFalse((uint8_t*)cmd + 2, cmdLen - 5);
    char crc16H = (crc >> 8) & (char)255;
    char crc16L = crc & (char)255;
    if (cmd[cmdLen - 3] != crc16H || cmd[cmdLen - 2] != crc16L)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    bool needResp = true;
    char CmdType1 = cmd[7];
    char CmdType2 = cmd[8];
    Srod::Device::JoystickCtrlParam joystickValue;
    if (CmdType2 == (char)0x01)
    {
        switch ((uint8_t)cmd[9])
        {
        case 0:           //停止变倍
        case (char)0x01:  //变倍加
        case (char)0x02:  //变倍减
            {
                joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_ZOOM);
                joystickValue.add_params(cmd[9]);
                break;
            }
        case (char)0x03:  //停止聚焦
        case (char)0x04:  //自动聚焦
        case (char)0x05:  //手动聚焦
        case (char)0x06:  //聚焦加
        case (char)0x07:  //聚焦减
            {
                joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_FOUCS);
                joystickValue.add_params(cmd[9]);
                break;
            }
        default:
            needResp = false;
            break;
        }
    }
    else if (CmdType2 == (char)0x17)  //收放线
    {
        if ((uint8_t)cmd[9] >= 0 && (uint8_t)cmd[9] <= 0x02)
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_CABLE_TAKEUP);
            joystickValue.add_params(cmd[9]);
        }
        else
            needResp = false;
    }
    else if (CmdType2 == (char)0x14)  //自动收线 0：停止 1：自动
    {
        uint8_t val = (uint8_t)cmd[9];
        if (val == 0 || val == 1)
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_CABLE_AUTOTAKEUP);
            joystickValue.add_params(val);
        }
        else
            needResp = false;
    }
    else if (CmdType2 == (char)0x10)  // 小车移动
    {
        uint8_t nGear = (uint8_t)cmd[10];
        if (nGear > 10 || cmd[9] > 0x06)
            needResp = false;
        else
        {
            /*char buf[64] = { 0 };
            Srod::Device::CarCtrlParam car;
            car.set_type(Srod::Device::CAR_CTRL_MOVE_FORWARD);
            car.add_params(cmd[9]);
            car.add_params(nGear);
            int len = car.ByteSizeLong();
            car.SerializeToArray(buf, 64);
            SROD_Device_CableCarCtrl(buf, len);*/
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_CAR_MOVE);
            joystickValue.add_params(cmd[9]);
            joystickValue.add_params(nGear);
        }
    }
    else if (CmdType2 == (char)0x15)  //前进/后退加档减档
    {
        uint8_t nGear = (uint8_t)cmd[9];
        if (nGear > 10)
            needResp = false;
        else
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_CAR_GEAR);
            joystickValue.add_params(cmd[9]);
        }
    }
    else if (CmdType2 == (char)0x16)  //左/右加档减档
    {

    }
    else if (CmdType2 == (char)0x11)  //升降架
    {
        if (cmd[9] >= 0 && cmd[9] < 3)
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_CAR_LIFT);
            joystickValue.add_params(cmd[9]);
        }
        else
            needResp = false;
    }
    else if (CmdType2 == (char)0x12)  //前后视
    {
        if (cmd[9] >= 0 && cmd[9] <= 1)
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_SYSTEM_CAMEAR);
            joystickValue.add_params(cmd[9]);
        }
        else
            needResp = false;
    }
    else if (CmdType2 == (char)0x02)  //激光
    {
        uint8_t isOpen = (uint8_t)cmd[9];
        if (isOpen == 0 || isOpen == 1)
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_LASER);
            joystickValue.add_params(isOpen);
        }
        else
            needResp = false;
    }
    else if (CmdType2 == (char)0x03)  //除雾
    {
        uint8_t isOpen = (uint8_t)cmd[9];
        if (isOpen == 0 || isOpen == 1)
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_DEFOG);
            joystickValue.add_params(isOpen);
        }
        else
            needResp = false;
    }
    else if (CmdType2 == (char)0x04)  //镜头操作
    {
        joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_MOVE);
        joystickValue.add_params(cmd[9]);
        if (cmd[9] >= (char)0x40)
            needResp = false;
    }
    else if (CmdType2 == (char)0x05)  //主光调节
    {

        uint8_t nLight = (uint8_t)cmd[9];
        if (nLight >= 0 && nLight < 11)
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_MAINLIGHT);
            joystickValue.add_params(nLight);
        }
        else
            needResp = false;
    }
    else if (CmdType2 == (char)0x06) //辅光调节
    {
        uint8_t nLight = (uint8_t)cmd[9];
        if (nLight >= 0 && nLight < 11)
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_SUBLIGHT);
            joystickValue.add_params(nLight);
        }
        else
            needResp = false;
    }
    else if (CmdType2 == (char)0x07)  //俯仰档位
    {
        uint8_t ptzUp_Down = (uint8_t)cmd[9];
        if (ptzUp_Down > 0 && ptzUp_Down <= 3)
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_SETVSPEED);
            joystickValue.add_params(ptzUp_Down);
        }
        else
            needResp = false;
    }
    else if (CmdType2 == (char)0x08)  //旋转档位
    {
        uint8_t ptzLeft_Right = (uint8_t)cmd[9];
        if (ptzLeft_Right > 0 && ptzLeft_Right <= 3)
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_SETHSPEED);
            joystickValue.add_params(ptzLeft_Right);
        }
        else
            needResp = false;
    }
    else if (CmdType2 == (char)0x18)  //录像
    {
        if (cmd[9] >= 0 && cmd[9] <= 3)
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_SYSTEM_RECORD);
            joystickValue.add_params(cmd[9]);
        }
        else
            needResp = false;
    }
    else if (CmdType2 == (char)0x09)  //抓拍
    {
        joystickValue.set_type(Srod::Device::JOYSTICK_CMD_SYSTEM_SNAPSHOT);
        joystickValue.add_params(cmd[9]);
    }
    else if (CmdType1 == (char)0x6A && CmdType2 == (char)0x14)  //设置语言
    {
        int8_t languageType = cmd[9];
        if (languageType >= 0 && languageType < 10)
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_SYSTEM_LANGUAGE);
            joystickValue.add_params(cmd[9]);
        }
        else
            needResp = false;
    }
    else if (CmdType2 == (char)0x21)  //小车急停
    {
        int8_t languageType = cmd[9];
        if (languageType == 0 || languageType == 1)
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_CABLE_POWER);
            joystickValue.add_params(cmd[9]);
        }
        else
            needResp = false;
    }

    if (needResp)
    {
        if (m_func != nullptr)
        {
            char buf[1024] = { 0 };
            int size = joystickValue.ByteSizeLong();
            joystickValue.SerializeToArray(buf, 1024);
            m_func(Srod::Device::JOYTICK_TYPE_7133C, buf, &size, m_User);
        }
        SendRespond(cmd, cmdLen);
    }
    if (laveLen > 11)
        return ParseCmd(p_cmd, laveLen);
    else
        return needResp ? 0 : -1;
}

int SendRespond(char* p_cmd, int p_len)
{
    p_cmd[4] += (char)0x40;
    uint16_t crc = DigitalProtocol::crc16CcittFalse((uint8_t*)p_cmd + 2, p_len - 5);
    uint8_t crc16H = (crc >> 8) & 255;
    uint8_t crc16L = crc & 255;
    p_cmd[p_len - 3] = crc16H;
    p_cmd[p_len - 2] = crc16L;
    int len = DigitalProtocol::EscapeSendCmd((uint8_t*)p_cmd + 2, p_len - 3);
    m_mutex.lock();
    if (m_Serial != nullptr)
        m_Serial->write((uint8_t*)p_cmd, len + 3);
    m_mutex.unlock();
    return 0;
}

int ParseCtrlBox(char* p_cmd, int p_len)
{
    if (p_len <= 0)
        return -1;

    if (p_len == 1 && p_cmd[0] == (char)0)
    {
        m_BufLen -= 1;
        return 0;
    }
    if (p_len > 1 && p_len < 7)
        return -1;
    int i = 0;
    while (p_cmd[i] != (char)0x82)
    {
        if (i >= p_len - 1)
        {
            memset(p_cmd, 0, p_len);
            m_BufLen -= p_len;
            return Srod::Error::SROD_ERR_NOT_FOUND;
        }
        i++;
    }
    int head = i;
    if (p_len - head < 7)
        return -1;
    char crc = CalcCRC8((uint8_t*)p_cmd + head, 6);
    if (p_cmd[head + 6] != crc)
    {
        memset(p_cmd, 0, p_len);
        m_BufLen -= p_len;
        return -1;
    }

    Srod::Device::JoystickCtrlParam joystickValue;
    char cmdtype = p_cmd[head + 1];
    char cmd1 = p_cmd[head + 3];
    char cmd2 = p_cmd[head + 4];
    uint8_t val = p_cmd[head + 5];
    switch (cmd1)
    {
    case (char)0x2C:
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_SYSTEM_CAMEAR);
            joystickValue.add_params(val);
            break;
        }
    case (char)0x66:
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_MOVE);
            joystickValue.add_params(val);
            break;
        }
    case (char)0x2A:
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_CAR_LIFT);
            if (val == (uint8_t)0x01)
                joystickValue.add_params(2);
            else if (val == (uint8_t)0x02)
                joystickValue.add_params(1);
            else
                joystickValue.add_params(0);
            break;
        }
    case (char)0x2B:
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_CABLE_TAKEUP);
            joystickValue.add_params(val);
            break;
        }
    case (char)0x2D:
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_MAINLIGHT);
            if (cmd2 == 0)
                joystickValue.add_params(0xF0);
            else if (cmd2 == (char)0xFF)
                joystickValue.add_params(0xFF);
            break;
        }
    case (char)0x2E:
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_SUBLIGHT);
            if (cmd2 == 0)
                joystickValue.add_params(0xF0);
            else if (cmd2 == (char)0xFF)
                joystickValue.add_params(0XFF);
            break;
        }
    case (char)0x24:
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_FOUCS);
            if (val == 1)
                joystickValue.add_params(6);
            else if (val == 2)
                joystickValue.add_params(7);
            else
                joystickValue.add_params(3);
            break;
        }
    case (char)0x25:
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_ZOOM);
            joystickValue.add_params(val);
            break;
        }
    case (char)0x2F:
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_CAR_MOVE);
            if (cmd2 == (char)0x02 || cmd2 == (char)0x03)
                joystickValue.add_params(1);
            else if (cmd2 == (char)0 || cmd2 == (char)0x01)
            {
                if (val == (uint8_t)0xF4)
                {
                    joystickValue.add_params(0);
                    joystickValue.add_params(0);
                    break;
                }
                joystickValue.add_params(2);
            }
            else
                joystickValue.add_params(0);
            joystickValue.add_params(val / 14);
            break;
        }
    case (char)0x30:
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_CAR_MOVE);
            if (cmd2 == (char)0)
                joystickValue.add_params(3);
            else if (cmd2 == (char)0x02)
                joystickValue.add_params(4);
            else
                joystickValue.add_params(0);
            joystickValue.add_params(val / 26);
            break;
        }
    case (char)0x03:
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_MOVE);
            if (val == (uint8_t)0x01)
                joystickValue.add_params(32);
            else if (val == (uint8_t)0x02)
                joystickValue.add_params(16);
            else
                joystickValue.add_params(0);
            break;
        }
    case (char)0x04:
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_PTZ_MOVE);
            if (val == (uint8_t)0x01)
                joystickValue.add_params(8);
            else if (val == (uint8_t)0x02)
                joystickValue.add_params(4);
            else
                joystickValue.add_params(0);
            break;
        }
    case (char)0x038:
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_CAR_GEAR);
            joystickValue.add_params(val);
            break;
        }
    case (char)0x039:
        {
            joystickValue.set_type(Srod::Device::JOYSTICK_CMD_CAR_TURN);
            joystickValue.add_params(val / 14);
            break;
        }
    default:
        break;
    }
    if (m_func != nullptr && joystickValue.params_size() >= 1)
    {
        char buf[1024] = { 0 };
        int size = joystickValue.ByteSizeLong();
        joystickValue.SerializeToArray(buf, 1024);
        m_func(Srod::Device::JOYTICK_TYPE_7133C, buf, &size, m_User);
    }

    if (p_len - 7 >= 7)
        ParseCtrlBox(p_cmd + head + 7, p_len - 7);
    else
    {
        memset(m_RecvDataBuf, 0, BUFF_SIZE);
        m_BufLen = 0;
        return 0;
    }
}