#include "pch.h"
#include "framework.h"
#include "RS485Tool.h"
#include "USRError.h"
#include "ThirdDeviceTestTool.h"
#include "BaseLogger.h"
#include "UnsOutputDebug.h"
#include "UnsSerializationTool.h"

/* Table of CRC values for high-order byte */
static const unsigned char table_crc_hi[] =
{
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
    0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
    0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
    0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
    0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40
};

/* Table of CRC values for low-order byte */
static const unsigned char table_crc_lo[] =
{
    0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06,
    0x07, 0xC7, 0x05, 0xC5, 0xC4, 0x04, 0xCC, 0x0C, 0x0D, 0xCD,
    0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09,
    0x08, 0xC8, 0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A,
    0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC, 0x14, 0xD4,
    0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3,
    0x11, 0xD1, 0xD0, 0x10, 0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3,
    0xF2, 0x32, 0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4,
    0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A,
    0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38, 0x28, 0xE8, 0xE9, 0x29,
    0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF, 0x2D, 0xED,
    0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26,
    0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0, 0xA0, 0x60,
    0x61, 0xA1, 0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67,
    0xA5, 0x65, 0x64, 0xA4, 0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F,
    0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68,
    0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA, 0xBE, 0x7E,
    0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C, 0xB4, 0x74, 0x75, 0xB5,
    0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71,
    0x70, 0xB0, 0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92,
    0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54, 0x9C, 0x5C,
    0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B,
    0x99, 0x59, 0x58, 0x98, 0x88, 0x48, 0x49, 0x89, 0x4B, 0x8B,
    0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
    0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42,
    0x43, 0x83, 0x41, 0x81, 0x80, 0x40
};

static ushort crc16(unsigned char* buffer, ushort buffer_length)
{
    unsigned char crc_hi = 0xFF; /* high CRC byte initialized */
    unsigned char crc_lo = 0xFF; /* low CRC byte initialized */
    unsigned int i; /* will index into CRC lookup */

    /* pass through message buffer */
    while (buffer_length--)
    {
        i = crc_hi ^ *buffer++; /* calculate the CRC  */
        crc_hi = crc_lo ^ table_crc_hi[i];
        crc_lo = table_crc_lo[i];
    }

    return (crc_hi << 8 | crc_lo);
}

RS485Tool::RS485Tool(void)
    : m_nAddr485(0)
    , m_bOpen(false)
    , m_nTimeout(500)
    , speed_(32)
{
    m_nPtzCtrlType = PTZ_CTRL_485;
}

RS485Tool::~RS485Tool(void)
{
}

int RS485Tool::OpenPtz(int ptzCtrlType, const char* dvsIP, int port, int addr485, const char* user, const char* pwd)
{
    m_nAddr485 = addr485;

    if (m_bOpen)
        return USR_SUCCESS;

    int nRet = m_socket.Open();
    if (USR_SUCCESS != nRet)
        return nRet;

    TcInetAddr modbusAddr;
    modbusAddr.SetIP(dvsIP);
    modbusAddr.SetPORT(port);

    nRet = m_socket.Connect(modbusAddr, 3000);
    if (USR_SUCCESS != nRet)
    {
        LogFileDebug("ptz.log", "connect %s:%d failed.\n", dvsIP, port);
        m_socket.Close();
        return nRet;
    }

    m_socketProxy.SetSocket(&m_socket);

    LogFileDebug("ptz.log", "connect %s:%d success\n", dvsIP, port);
    m_bOpen = true;
    return USR_SUCCESS;
}
void RS485Tool::ClosePtz()
{
    if (!m_bOpen)
        return;
    m_socket.Close();
    m_bOpen = false;
    LogFileDebug("ptz.log", "disconnect\n");
}

int RS485Tool::PtzStop()
{
    //停止 0xff 0x01 0x00 0x00 0x00 0x00 xx 无响应。基本控制帧的停止指令
    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x00;
    pelco_d_cmd_[4] = 0;
    pelco_d_cmd_[5] = 0x00;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);
    return m_socketProxy.SendData((const char*)pelco_d_cmd_, 7, m_nTimeout);
}

int RS485Tool::FocusNear()
{
    //聚焦-近 0xff 0x01 0x01 0x00 0x00 0x00 xx 无响应。
    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x01;
    pelco_d_cmd_[3] = 0x00;
    pelco_d_cmd_[4] = 0x00;
    pelco_d_cmd_[5] = 0x00;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);
    return m_socketProxy.SendData((const char*)pelco_d_cmd_, 7, m_nTimeout);
}
int RS485Tool::FocusFar()
{
    //聚焦-远 0xff 0x01 0x00 0x80 0x00 0x00 xx 无响应。
    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x80;
    pelco_d_cmd_[4] = 0x00;
    pelco_d_cmd_[5] = 0x00;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);
    return m_socketProxy.SendData((const char*)pelco_d_cmd_, 7, m_nTimeout);
}
int RS485Tool::FocusAuto()
{
    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x2b;
    pelco_d_cmd_[4] = 0x00;
    pelco_d_cmd_[5] = 0x00;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);
    return m_socketProxy.SendData((const char*)pelco_d_cmd_, 7, m_nTimeout);
}

int RS485Tool::ZoomIn()
{
    //变倍-放大 0xff 0x01 0x00 0x20 0x00 0x00 xx 无响应。
    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x20;
    pelco_d_cmd_[4] = 0x00;
    pelco_d_cmd_[5] = 0x00;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);
    return m_socketProxy.SendData((const char*)pelco_d_cmd_, 7, m_nTimeout);
}
int RS485Tool::ZoomOut()
{
    //变倍 - 缩小 0xff 0x01 0x00 0x40 0x00 0x00 xx 无响应。
    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x40;
    pelco_d_cmd_[4] = 0x00;
    pelco_d_cmd_[5] = 0x00;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);
    return m_socketProxy.SendData((const char*)pelco_d_cmd_, 7, m_nTimeout);
}

int RS485Tool::RS485SendAndRecv(const char* func)
{
    ClearSocket(); //清空 TCP 接收数据，防止 TCP 数据紊乱后，一直处理异常状态

    int nRet = m_socketProxy.SendData((const char*)pelco_d_cmd_, 7, m_nTimeout);
    if (USR_SUCCESS != nRet)
    {
        char szInfo[64] = { 0 };
        int nPos = sprintf(szInfo, "send:");
        for (int i = 0; i < 7; ++i)
            nPos += sprintf(szInfo + nPos, "%02x ", pelco_d_cmd_[i]);

        LogFileDebug("ptz.log", "%s SendData failed %s, %s\n", func, UnsStringError(nRet), szInfo);
        return nRet;
    }
    nRet = m_socketProxy.RecvData((char*)pelco_d_recv_, 10, 7, m_nTimeout);
    if (USR_SUCCESS != nRet)
    {
        char szInfo[64] = { 0 };
        int nPos = sprintf(szInfo, "send:");
        for (int i = 0; i < 7; ++i)
            nPos += sprintf(szInfo + nPos, "%02x ", pelco_d_cmd_[i]);
        LogFileDebug("ptz.log", "%s RecvData failed %s, send:%s\n", func, UnsStringError(nRet), szInfo);
        return nRet;
    }
    if (pelco_d_recv_[6] != CheckSum(pelco_d_recv_ + 1, 5))
    {
        char szInfo[64] = { 0 };
        int nPos = sprintf(szInfo, "send:");
        for (int i = 0; i < 7; ++i)
            nPos += sprintf(szInfo + nPos, "%02x ", pelco_d_cmd_[i]);

        nPos += sprintf(szInfo + nPos, "recv:");
        for (int i = 0; i < 7; ++i)
            nPos += sprintf(szInfo + nPos, "%02x ", pelco_d_recv_[i]);

        LogFileDebug("ptz.log", "%s RecvData failed %s, send:%s\n", func, UnsStringError(nRet), szInfo);
        return USR_ERR_COMMAND_NOT_EXPECTED;
    }
    return USR_SUCCESS;
}

int RS485Tool::PtzTurnLeft()
{
    //水平向左 0xff 0x01 0x00 0x04 Speed 0x00 xx 无响应。
    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x04;
    pelco_d_cmd_[4] = speed_;
    pelco_d_cmd_[5] = 0x00;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);
    return m_socketProxy.SendData((const char*)pelco_d_cmd_, 7, m_nTimeout);
}
int RS485Tool::PtzTurnRight()
{
    //水平向右 0xff 0x01 0x00 0x02 Speed 0x00 xx 无响应。
    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x02;
    pelco_d_cmd_[4] = speed_;
    pelco_d_cmd_[5] = 0x00;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);
    return m_socketProxy.SendData((const char*)pelco_d_cmd_, 7, m_nTimeout);
}
int RS485Tool::PtzTurnUp()
{
    //垂直向上 0xff 0x01 0x00 0x08 0x00 Speed xx 无响应。
    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x08;
    pelco_d_cmd_[4] = 0x00;
    pelco_d_cmd_[5] = speed_;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);
    return m_socketProxy.SendData((const char*)pelco_d_cmd_, 7, m_nTimeout);
}
int RS485Tool::PtzTurnDown()
{
    //垂直向下 0xff 0x01 0x00 0x10 0x00 Speed xx 无响应。
    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x10;
    pelco_d_cmd_[4] = 0x00;
    pelco_d_cmd_[5] = speed_;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);
    return m_socketProxy.SendData((const char*)pelco_d_cmd_, 7, m_nTimeout);
}
int RS485Tool::PtzReset()
{
    SetHorizontal(90);
    SetVertical(30);
    FocusAuto();
    return USR_SUCCESS;
}

int RS485Tool::SetPtzPos(int horizontal, int vertical, int zoom)
{
    SetZoom(zoom);
    SetHorizontal(horizontal);
    SetVertical(vertical);
    return USR_SUCCESS;
}
int RS485Tool::GetPtzPos(int& horizontal, int& vertical, int& zoom)
{
    GetZoom(zoom);
    GetHorizontal(horizontal);
    GetVertical(vertical);

    return USR_SUCCESS;
}

int RS485Tool::SetZoom(int zoom)
{
    ushort zoom_int = zoom / 30.0 * 65535;

    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x4f;
    pelco_d_cmd_[4] = zoom_int >> 8;
    pelco_d_cmd_[5] = zoom_int;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);
    return m_socketProxy.SendData((const char*)pelco_d_cmd_, 7, m_nTimeout);
}
int RS485Tool::GetZoom(int& zoom)
{
    //变倍倍数查询 0xff 0x01 0x00 0x55 0x00 0x00 xx 见表格 6
    //变倍倍数查询响应 0xff 0x01 0x00 0x5d ZoomH ZoomL xx 单位 0.001
    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x55;
    pelco_d_cmd_[4] = 0x00;
    pelco_d_cmd_[5] = 0x00;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);

    int nRet = RS485SendAndRecv(__FUNCTION__);
    if (USR_SUCCESS != nRet)
        return nRet;

    zoom = ((pelco_d_recv_[4] << 8) + pelco_d_recv_[5]) * 30.0 / 65535;
    return USR_SUCCESS;
}

int RS485Tool::SetHorizontal(int horizontal)
{
    //水平位置设置 0xff 0x01 0x00 0x4b PanH PanL xx General 单位 0.01 度
    //if (angle < 0.0 || angle > 360.0)
    //	throw InvalidValueException("angle : " + std::to_string(angle));

    ushort angle_int = horizontal * 100;

    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x4b;
    pelco_d_cmd_[4] = angle_int >> 8;
    pelco_d_cmd_[5] = angle_int;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);
    return m_socketProxy.SendData((const char*)pelco_d_cmd_, 7);
}
int RS485Tool::GetHorizontal(int& horizontal)
{
    //水平位置查询 0xff 0x01 0x00 0x51 0x00 0x00 xx 见表格 6
    //水平位置查询响应 0xff 0x01 0x00 0x59 PanH PanL xx 单位 0.01 度
    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x51;
    pelco_d_cmd_[4] = 0x00;
    pelco_d_cmd_[5] = 0x00;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);

    int nRet = RS485SendAndRecv(__FUNCTION__);
    if (USR_SUCCESS != nRet)
        return nRet;

    horizontal = ((pelco_d_recv_[4] << 8) + pelco_d_recv_[5]) / 100.0;
    return USR_SUCCESS;
}

int RS485Tool::SetVertical(int vertical)
{
    //垂直位置设置 0xff 0x01 0x00 0x4d TiltH TiltL xx General 单位 0.01 度
    //	if (angle < -15.0 || angle > 90.0)
    //		throw InvalidValueException("angle : " + std::to_string(angle));
    ushort angle_int = vertical * 100 + 9000;

    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x4d;
    pelco_d_cmd_[4] = angle_int >> 8;
    pelco_d_cmd_[5] = angle_int;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);
    return m_socketProxy.SendData((const char*)pelco_d_cmd_, 7);
}
int RS485Tool::GetVertical(int& vertical)
{
    //垂直位置查询 0xff 0x01 0x00 0x53 0x00 0x00 xx 见表格 6
    //垂直位置查询响应 0xff 0x01 0x00 0x5b TiltH TiltL xx 单位 0.01 度
    pelco_d_cmd_[0] = 0xff;
    pelco_d_cmd_[1] = 0x01;
    pelco_d_cmd_[2] = 0x00;
    pelco_d_cmd_[3] = 0x53;
    pelco_d_cmd_[4] = 0x00;
    pelco_d_cmd_[5] = 0x00;
    pelco_d_cmd_[6] = CheckSum(pelco_d_cmd_ + 1, 5);

    int nRet = RS485SendAndRecv(__FUNCTION__);
    if (USR_SUCCESS != nRet)
        return nRet;

    vertical = ((pelco_d_recv_[4] << 8) + pelco_d_recv_[5]) / 100.0 - 90;
    return USR_SUCCESS;
}

int RS485Tool::PtzRunBrush()
{
    return -1;
}
int RS485Tool::PtzStopBrush()
{
    return -1;
}
int RS485Tool::PtzOpenLight()
{
    return -1;
}
int RS485Tool::PtzCloseLight()
{
    return -1;
}


int RS485Tool::PtzGotoPreset(unsigned int presetID)
{
    return -1;
}

uchar RS485Tool::CheckSum(uchar* data, int len)
{
    uchar sum, i;

    for (sum = 0, i = 0; i < len; i++)
        sum += data[i];
    return sum;
}

void RS485Tool::ClearSocket()
{
    //{{防止485产生误码
    char szErrCodeBuff[100] = { 0 };
    int nErrCodeLen = 0;
    int nCount = 0;
    do
    {
        nErrCodeLen = 0;
        nErrCodeLen = m_socket.RecvTcp(szErrCodeBuff, 100, 1);
        if (0 >= nErrCodeLen)
            break;

        for (int i = 0; i < nErrCodeLen; ++i)
        {
            uchar ch = szErrCodeBuff[i];
            unsOutputDebug("%02x ", ch);
        }

        if (nCount++ > 3)
            break;
    }
    while (1);
}
