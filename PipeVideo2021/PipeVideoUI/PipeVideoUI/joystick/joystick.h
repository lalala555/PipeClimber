#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <QObject>
#include "srod7133cdialog.h"
#include "joystickbase.h"
#include "SrodDeviceDefine.pb.h"
#include "hidapi.h"
#include <windows.h>


class Joystick : public QObject
{
    Q_OBJECT
public:
    Joystick(Srod::Device::JOYSTICK_TYPE p_type);
    void SetSerial(QString p_serial, int p_baud);
    int HandleRecv(int p_type, void* p_OutParam, int p_outLength);
    void SetPause(bool flag);

public slots:
    void SlotInitJoystick();
    void SlotUninitJoystick();
    void SlotStartJoystick();
    void SlotStopJoystick();
    void SlotJoystickStatus(Srod::Device::JoystickStatus p_JoystickStatus);
    void SlotChangePort(int p_type, QString p_serial, int p_baud);
    void SlotJoystickChannel(int p_type);

signals:
    void SigJoystickCmd(int p_type, QByteArray p_data);
    void SigInitJoystickRet(int p_type, int p_ret);
    void SigChangeJoystickRet(int p_type, int p_ret);

private:
    Srod::Device::JOYSTICK_TYPE m_JoystickType;
    QString m_SerialPort;
    int m_Baudrate;   
    bool m_Pause;
};

#endif // JOYSTICK_H
