#ifndef CJOYSTICK_H
#define CJOYSTICK_H

#include <QtWidgets>
#include "hidapi.h"
#include "QSerialPortInfo"
#include "QSerialPort"
#include <windows.h>
#include "cjoystickio.h"

class CJoystick : public QWidget
{
    Q_OBJECT
public:
    explicit CJoystick(int joystickType = 1,int userRole=1, QWidget *parent=0 );
    ~CJoystick();
    void start(uint16_t value1, uint32_t value2);
    QStringList findDevs(void);
    void testStart(int vid, int pid);    // 设置者角色时可用。
    void testStop(void);     // 设置者角色时可用。
    void closeDvs();

protected:
    bool nativeEvent(const QByteArray &eventType, void *message, long *result);

public slots:
    void slotComConnected();

private:
    bool RegisterHidDeviceNotify();
    bool isRightVidAndPid(void *p);
    void Wireless_joystick_init(int userRole);

signals:
    void sig_open_dev(int vid, int pid);
    void sig_close_dev();
    void sig_connected();
    void sig_disconnected();
    void sig_key(QString key, int val1, int val2, int val3);
    void sig_srod133c_key(QString key, int val1, int val2, int val3);
    void sig_sros133c_keyTest(QString key, int val1, int val2, int val3);
    void sig_status_display_slot(srod_display_status_t state);


private:
    int m_joystickType; // 1://北通无线游戏手柄  4://133c手柄  3://SROD自制手柄

    /******北通无线游戏手柄*******/
    uint16_t dev_vid;
    uint16_t dev_pid;
    hid_device_info *info;
    hid_device *dev;
    HDEVNOTIFY  hDevNotify;

    CJoystickIO* io;
    QThread *ioThread;
    /*************************/

    int role;    // 使用角色，0：使用者；1：设置者。默认为设置者角色。当作为使用者时才使用硬件检测，设置者则不需要。
};

#endif // CJOYSTICK_H
