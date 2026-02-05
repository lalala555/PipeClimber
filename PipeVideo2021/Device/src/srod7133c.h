#pragma once
#include "JoystickBase.h"

class Srod7133C : public JoystickBase
{
public:
    Srod7133C();

    virtual int InitJoystick(lpJoystickCallback p_func, void* p_user, std::string p_serial, int p_baud);
    virtual void UninitJoystick();
    virtual void SetJoystickType(Srod::Device::JOYSTICK_TYPE p_type);
    virtual int StartThread();
    virtual void StopThread();
    virtual int SetSerialPort(int p_type, std::string p_serial, int p_baud);
    virtual void JoystickStatus(void* p_buf, int p_len);
    virtual void JoystickChannel(int p_channel);
    virtual int GetJoystickChannel();

private:
    std::thread*			          m_Thread;
};