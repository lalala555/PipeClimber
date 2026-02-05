#include "Joystick.h"
#include "srod7133c.h"
#include "windows.h"


Joystick* Joystick::m_Instance = nullptr;


//int CALLBACK RecvFunc(char* p_RecvData, int p_Len, void* p_User)
//{
//  Joystick* JoystickObj = (Joystick*)p_User;
//  JoystickObj->HandleRecv(p_RecvData, p_Len);
//  return 0;
//}


Joystick::Joystick(int p_type) :
    m_Joysitck(nullptr)
{
    m_JoystickType = (Srod::Device::JOYSTICK_TYPE)p_type;
}

Joystick* Joystick::Instance(int p_type)
{
    if (m_Instance == nullptr)
        m_Instance = new Joystick(p_type);
    return m_Instance;
}

Joystick* Joystick::Instance()
{
    return m_Instance;
}

void Joystick::ClearInstance()
{
    if (m_Instance != nullptr)
        delete m_Instance;
    m_Instance = nullptr;
}

int Joystick::InitJoystick(lpJoystickCallback p_func, void* p_user, std::string p_serial, int p_baud)
{
    if (m_JoystickType == Srod::Device::JOYTICK_TYPE_7133C ||
            m_JoystickType == Srod::Device::JOYTICK_TYPE_CTRLBOX)
        m_Joysitck = new Srod7133C();
    m_Joysitck->SetJoystickType(m_JoystickType);
    m_Joysitck->InitJoystick(p_func, p_user, p_serial, p_baud);
    return Srod::Error::SROD_ERR_SUCCESS;
}

void Joystick::UninitJoystick()
{
    if (m_Joysitck != nullptr)
    {
        m_Joysitck->UninitJoystick();
        delete m_Joysitck;
        m_Joysitck = nullptr;
    }
}

int Joystick::StartSerial()
{
    if (m_Joysitck == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    return m_Joysitck->StartThread();
}

void Joystick::StopSerial()
{
    if (m_Joysitck != nullptr)
        m_Joysitck->StopThread();
}

int Joystick::SetSerialPort(int p_type, std::string p_serial, int p_baud)
{
    if (m_Joysitck == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    return m_Joysitck->SetSerialPort(p_type, p_serial, p_baud);
}

void Joystick::SendJoystickStatus(void* p_buf, int p_len)
{
    if (m_Joysitck == nullptr)
        return ;
    m_Joysitck->JoystickStatus(p_buf, p_len);
}

void Joystick::JoystickChannel(int p_channel)
{
    m_Joysitck->JoystickChannel(p_channel);
}

int Joystick::GetJoystickChannel()
{
    return m_Joysitck->GetJoystickChannel();
}

//void Joystick::HandleRecv(char* p_buf, int p_len)
//{
//    char log[64] = { 0 };
//    sprintf(log, "************* %d HandleRecv len \n", p_len);
//    OutputDebugString(log);
//    if (m_Joysitck != nullptr)
//        m_Joysitck->AddData(p_buf, p_len);
//}
