#ifndef CJOYSTICKIO_H
#define CJOYSTICKIO_H

#include <QtWidgets>
#include "hidapi.h"
#include "QSerialPortInfo"
#include "QSerialPort"



typedef struct{

    int8_t pressure_sign;       // 小车气压
    int8_t pressure_h;          // 小车气压
    int8_t pressure_l;          // 小车气压
    int8_t pitch_sign;          // 前后倾角
    int8_t pitch_h;             // 前后倾角
    int8_t pitch_l;             // 前后倾角
    int8_t roll_sign;           // 左右倾角
    int8_t roll_h;              // 左右倾角
    int8_t roll_l;              // 左右倾角
    int8_t cameraHangle_sign;   // 机头水平倾角符号
    int8_t cameraHangle;        // 机头水平倾角
    int8_t cameraVangle_sign;   // 机头垂直倾角符号
    int8_t cameraVangle;        // 机头垂直倾角
    int8_t temp_sign;           // 小车温度
    int8_t temp_h;              // 小车温度
    int8_t temp_l;              // 小车温度
    int8_t battery_sign;        // 电池电压
    int8_t battery_h;           // 电池电压
    int8_t battery_l;           // 电池电压
    int8_t height_sign;         // 平台高度
    int8_t height_h;            // 平台高度
    int8_t height_l;            // 平台高度
    int8_t distance_sign;       // 小车计米
    int8_t distance_h;          // 小车计米
    int8_t distance_l;          // 小车计米
    int8_t speed_sign;          // 小车速度
    int8_t speed_h;             // 小车速度
    int8_t speed_l;             // 小车速度
    int8_t turnslider;          // 转向档位
    int8_t grerslider;          // 小车档位
    int8_t mainlightslider;     // 主光档位
    int8_t sublightslider;      // 辅光档位
    int8_t backlight;
    int8_t switchStatus;        // 录像状态（0-1 bit） 00关 01开 10暂停录像, 除雾状态（2 bit） 0关 1开  激光状态（3 bit 0关 1开）
}srod_display_status_t;

#define MAX_CMD_LENGTH 100

enum ENUM_JOYSTICK_TYPE
{
    ENUM_UNKNOWN_JOYSTICK =0,
    ENUM_WIRELESS_JOYSTICK,       //北通蓝牙游戏手柄
    ENUM_BLUETOOTH_JOYSTICK,      //北通无线游戏手柄
    ENUM_SROD_JOYSTICK,           //SROD自制手柄
    ENUM_SROD133C_JOYSTICK        //133c手柄
};


// 增加：2019.01.16
#define JOYSTICK_WIRELESS_USED 1
#define JOYSTICK_BLUETOOTH_USED 0

// 增加：2019.01.16
#if (JOYSTICK_BLUETOOTH_USED && JOYSTICK_WIRELESS_USED)
#error "Can only choose either bluetooth or wireless."
#endif

#if JOYSTICK_BLUETOOTH_USED
typedef struct{
    uint16_t fmH;         // frame header, byte0 and byte1
    uchar guide;          // guide key 0:up 2:right 4:down 6:left
    union {
        uchar byte;
        struct {
            uchar a:1;        // key a
            uchar b:1;        // key b
            uchar rev1b3:1;   // revers1 of byte3
            uchar x:1;        // key x
            uchar y:1;        // key y
            uchar rev2b3:1;   // revers2 of byte3
            uchar lb:1;       // key lb
            uchar rb:1;       // key rb
        }bit;
    }b3;
    union {
        uchar byte;
        struct {
            uchar lt:1;       // key lt
            uchar rt:1;       // key rt
            uchar back:1;     // key back
            uchar start:1;    // key start
            uchar betop:1;    // key betop
            uchar lsc:1;      // left center
            uchar rsc:1;      // right center
            uchar rev1b4:1;
        }bit;
    }b4;
    uchar lsx;            // left stick x axis
    uchar lsy;            // left stick y axis
    uchar rsx;            // right stick x axis
    uchar rsy;            // right stick y axis
    uchar lts;            // lt stick
    uchar rts;            // rt stick
}joysitck_value_t, *p_joystick_value_t;
#endif

// 增加：2019.01.16
#if JOYSTICK_WIRELESS_USED
typedef struct{
    uchar b0;             // byte0=0x00, when byte1==0xff,byte0 also equal to 0xff
    uchar lsx;            // left stick x axis
    uchar b2;             // byte2=0xff, when byte3==0x00,byte2 also equal to 0x00
    uchar lsy;            // left stick y axis
    uchar b4;             // byte4=0x00, when byte5==0xff,byte4 also equal to 0xff
    uchar rsx;            // right stick x axis
    uchar b6;             // byte6=0xff, when byte7==0x00,byte6 also equal to 0x00
    uchar rsy;            // right stick y axis
    uchar b8;             // byte8=0x00
    uchar lrt;            // lt+rt stick
    union {
        uchar byte;
        struct {
            uchar a:1;        // key a
            uchar b:1;        // key b
            uchar x:1;        // key x
            uchar y:1;        // key y
            uchar lb:1;       // key lb
            uchar rb:1;       // key rb
            uchar back:1;     // key back
            uchar start:1;    // key start
        }bit;
    }b10;
    uchar guide;          // guide key 0x04:up 0x0c:right 0x14:down 0x1c:left,导航键
    uchar b12;
    uchar b13;
}joysitck_value_t, *p_joystick_value_t;
#endif

typedef struct
{
    struct {
        uint16_t cmdfocus; //远焦 0x00 0x80 近焦 0x01 0x00  停止：0x00 0x00
        uint16_t cmdzoom;  //放大 0x00 0x20 缩小 0x00 0x40  停止：0x00 0x00
    }joystickCamera;
    struct {
        uint16_t up_down;          //云台上旋：0x00 0x08  云台下旋：0x00 0x10 停止：0x00 0x00
        uint16_t left_right;       //云台左旋：0x00 0x04  云台右旋：0x00 0x02 停止：0x00 0x00
        uint16_t reset;            //云台复位  0x00：0x07 停止：0x00 0x00
        uint16_t defog;            //除雾：0：关  1：开
        uint16_t lightgrade;       //灯光等级，0-100（0x00-0x64）
    }joystickPtz;
    struct {
        uint16_t out_in;            // 收放线用      0：停止 1：收线 2：放线
        uint16_t linkage;           // 联动分离用：   0：分离 1：联动
    }joystickcable;
    struct {
        uint16_t forward_back;       //小车前进后退，9档前进（0-127），9档后退（129-255）
        uint16_t directionSpeed;     //方向档位，0-255
        uint16_t direction;          //方向：0：停止 1：左转 2：右转
        uint16_t raise_fall;         //平台升降：0：停止 1：上升 2：下降
        uint16_t lightgrade;         //辅光灯等级，  0-100（0x00-0x64）
        uint16_t backlightgrade;     //后视灯光等级， 0-100（0x00-0x64）
    }joystickWheel;

}srodjoystick_value_t, *p_srodjoystick_value_t;


typedef struct{
    uint8_t sync;
    uint8_t address;
                         //  bit7        bit6        bit5            bit4            bit3        bit2        bit1       bit0
    uint8_t cmdh;        //  sence   reserved,0  reserved,0  auto/manual scan   camera on/off  iris close  iris open  focus near
    uint8_t cmdl;        // focus far  zoom wide   zoom tele        down              up         left        right      always 0
    uint8_t datah;
    uint8_t datal;
    uint8_t checksum;
}pelco_d;

typedef struct
{
    uint8_t keynum;
    uint8_t val1;
    uint8_t val2;
    uint8_t val3;
}KeyCmd;

class CJoystickIO : public QObject
{
    Q_OBJECT
public:
    explicit CJoystickIO(int joystickType = 1,QObject *parent = 0);
    ~CJoystickIO();

private:
    /******北通无线游戏手柄*******/
    void Wireless_joystick_init();
    void openWirelessJoystick(int vid, int pid);
    void closeWirelessJoystick();

public slots:
    void open(int vid, int pid);
    void close();

private slots:
    /******北通无线游戏手柄*******/
    void usbReadTimer_timeout();

signals:
    void sig_connected();
    void sig_disconnected();
    void sig_key(QString key, int val1, int val2, int val3);

private:
    QByteArray m_SerialBuf;

    /******北通无线游戏手柄*******/
    QTimer *usbReadTimer;
    bool devPlugin;
    hid_device_info *info;
    hid_device *dev;

    uchar recvData[100];
    joysitck_value_t oriData;
    QStringList keys;
    int m_joystickType;

    // 增加：2019.01.16
#if JOYSTICK_WIRELESS_USED
    QBitArray guideBitArray;    // 无线版用于记录导航键状态，方便控制；
                                // 0：上；1：下；2：左；3：右；4：左中；5：右中；
    QBitArray lrtBitArray;      // 无线版用于记录LT,RT键状态，方便控制；
                                // 0：LT；1：RT；
#endif

};
#endif
