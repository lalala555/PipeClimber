#pragma once
#include "JoystickBase.h"

class Joystick
{
public:
    Joystick(int p_type);
    static Joystick* Instance(int p_type);
    static Joystick* Instance();
    static void ClearInstance();

    int InitJoystick(lpJoystickCallback p_func, void* p_user, std::string p_serial, int p_baud);
    void UninitJoystick();
    int StartSerial();
    void StopSerial();
    int SetSerialPort(int p_type, std::string p_serial, int p_baud);
    void SendJoystickStatus(void* p_buf, int p_len);
    void JoystickChannel(int p_channel);
    int GetJoystickChannel();
    //void HandleRecv(char* p_buf, int p_len);

private:
    static Joystick* m_Instance;
    Srod::Device::JOYSTICK_TYPE m_JoystickType;
    JoystickBase* m_Joysitck;
};

