#pragma once
#include "Connector.h"


#define BUFF_SIZE 512

class JoystickBase
{
public:
    JoystickBase();

    virtual int InitJoystick(lpJoystickCallback p_func, void* p_user, std::string p_serial, int p_baud) = 0;
    virtual void UninitJoystick() = 0;
    virtual void SetJoystickType(Srod::Device::JOYSTICK_TYPE p_type) = 0;
    virtual int StartThread() = 0;
    virtual void StopThread() = 0;
    virtual int SetSerialPort(int p_type, std::string p_serial, int p_baud) = 0;
    virtual void JoystickStatus(void* p_buf, int p_len) = 0;
    virtual void JoystickChannel(int p_channel) = 0;
    virtual int GetJoystickChannel() = 0;
};