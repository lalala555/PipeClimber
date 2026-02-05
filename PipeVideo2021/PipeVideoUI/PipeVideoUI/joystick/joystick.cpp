#include "joystick.h"
#include "SrodPipeVideoApi.h"
#include "PBSerializer.h"
#include <QDebug>


int CALLBACK JoystickCallback(int type, void* pOutParam, int* outLength, void* pUser)
{
    if(pUser == nullptr)
        return -1;
    Joystick* obj = (Joystick*)pUser;
    return obj->HandleRecv(type, pOutParam, *outLength);
}


Joystick::Joystick(Srod::Device::JOYSTICK_TYPE p_type)
{
    m_JoystickType = p_type;
    m_Pause = false;
}

void Joystick::SetSerial(QString p_serial, int p_baud)
{
    m_SerialPort = p_serial;
    m_Baudrate = p_baud;
}

void Joystick::SlotInitJoystick()
{
    if(m_SerialPort.length() > 3 && m_Baudrate != 0)
    {
        int ret = SROD_PV_InitJoystick((int)m_JoystickType, JoystickCallback, this, m_SerialPort.toStdString().c_str(), m_Baudrate);
        emit SigInitJoystickRet((int)m_JoystickType, ret);
    }
}

void Joystick::SlotUninitJoystick()
{
    SROD_PV_UnInitJoystick();
}

void Joystick::SlotStartJoystick()
{
    SROD_PV_StartJoystick();
}

void Joystick::SlotStopJoystick()
{
    SROD_PV_StopJoystick();
}

void Joystick::SlotJoystickStatus(Srod::Device::JoystickStatus p_JoystickStatus)
{
    char buf[256] = {0};
    int len = p_JoystickStatus.ByteSizeLong();
    p_JoystickStatus.SerializeToArray(buf, len);
    SROD_PV_JoystickStatus(buf, len);
}

void Joystick::SlotChangePort(int p_type, QString p_serial, int p_baud)
{
    m_SerialPort = p_serial;
    m_Baudrate = p_baud;
    m_JoystickType = (Srod::Device::JOYSTICK_TYPE)p_type;
    int ret = SROD_PV_SetJoystick(p_type, m_SerialPort.toStdString().c_str(), m_Baudrate);
    emit SigChangeJoystickRet((int)m_JoystickType, ret);
}

void Joystick::SlotJoystickChannel(int p_type)
{
    SROD_PV_JoystickChannel(p_type);
}

int Joystick::HandleRecv(int p_type, void *p_OutParam, int p_outLength)
{
    if(m_Pause)
        return -1;
    Srod::Device::JoystickCtrlParam joyData;
    PBSerializer<Srod::Device::JoystickCtrlParam>::ParseFromArray(joyData, p_OutParam, p_outLength);
    QByteArray cmd;
    for(int i = 0; i < joyData.params_size(); i++)
        cmd.append(joyData.params(i));
    emit SigJoystickCmd((int)joyData.type(), cmd);
    return 0;
}

void Joystick::SetPause(bool flag)
{
    m_Pause = flag;
}
