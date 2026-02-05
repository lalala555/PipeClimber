/**
  *  增加按键方法：
  *  1、在文件CJoystick.cpp中构建函数CJoystickIO下对keys增加需要的按键表达式
  *  2、在文件CJoystick.cpp中usbReadTimer_timeout()增加对按键的信号处理
  *  3、在JoystickSettingDialog中增加相应键处理，相关的函数有
  *     构建函数：增加测试指示（如果需要测试）
  *     widget_settings：增加设置值项，返回给设置窗口保存使用。
  *     createMapKeys：增加映射关系表，返回给上层查询使用。
  *     widget_load：增加设置值项加载，用于打开设置窗口时加载选项使用。
  *     key_slot：增加测试功能（如果需要测试）。此函数为实际应用的基本框架，可拷贝至应用层使用。
  */
#include "cjoystick.h"
#include "hidapi.h"
#include <dbt.h>
#include <setupapi.h>
//#include "protocol.h"
#pragma comment( lib, "setupapi.lib" )
extern "C" {
    #include <hidsdi.h>
}
//#pragma comment( lib, "hid.a" )

#define CMD_TYPE_REQUEST  0
#define CMD_TYPE_RESPONSE 1

static QString decInt2HexStr(int dec);
static QByteArray QString2Hex(QString str) ;
static char ConvertHexChar(char ch) ;//将字符串转换为Hex格式
static QString formatInput(QString hexStr);//将输入格式化，补满四位：0XFFFF
static QString  formatstring(QString string);

//字符串转Hex(QByteArray)类型
static QByteArray QString2Hex(QString str)
{
    QByteArray senddata;
    int hexdata,lowhexdata;
    int hexdatalen = 0;
       int len = str.length();
    senddata.resize(len/2);
    char lstr,hstr;
    for(int i=0; i<len; )
    {
         //将第一个不为' '的字符赋给hstr;
        hstr=str[i].toLatin1();
        if(hstr == ' '){
            i++;
            continue;
        }
        i++;
        //当i >= len时，跳出循环
        if(i >= len)
           break;
        //当i < len时，将下一个字符赋值给lstr;
        lstr = str[i].toLatin1();
        //将hstr和lstr转换为0-15的对应数值
        hexdata = ConvertHexChar(hstr);
        lowhexdata = ConvertHexChar(lstr);
        if((hexdata == 16) || (lowhexdata == 16))
          break;
        else
         hexdata = hexdata * 16 + lowhexdata;
        i++;
        senddata[hexdatalen] = (char)hexdata;
        hexdatalen++;
    }
    senddata.resize(hexdatalen);
    return senddata;
}

//将单个字符串转换为hex
static char ConvertHexChar(char ch)
{
  if((ch >= '0') && (ch <= '9'))
      return ch-0x30;
 else if((ch >= 'A') && (ch <= 'F'))
   return ch-'A'+10;
 else if((ch >= 'a') && (ch <= 'f'))
   return ch-'a'+10;
  else return (-1);
}

//将输入格式化，补满四位：0XFFFF
static QString formatInput(QString hexStr)
{
    int strlen = hexStr.length();
    switch(strlen)
    {
        case 0:
            hexStr = "0000";
            break;
        case 1:
            hexStr = "000" + hexStr;
            hexStr = "0" + hexStr;
            break;
        case 2:
            hexStr = "00" + hexStr;
            break;
        case 3:
            hexStr = "0" + hexStr;
            break;
        case 4:
            hexStr = hexStr;
            break;
        default:
            break;
    }
    return hexStr;
}
//将输入格式化，遇到空格后面如果只有一位自动增加0：比如 12 34 56 7 8 9 ---->  12 34 56 07 08 09
static QString formatstring(QString string)
{
    for(int idx = 0 ;idx < string.length();idx++){
        if(string.at(idx)==" "){
            if(idx+2 <= string.length()){
                if((string.at(idx+1)!=" ")&&(string.at(idx+2)==" ")){
                    string.insert(idx+1,"0");
                }
            }else if(idx+1 <= string.length()&&string.at(idx+1)!=" "&&string.at(idx+1)!= QChar('\x0')){
                string.insert(idx+1,"0");
            }
        }

    }
    for(int idx = 0 ;idx < string.length();){
        if(string.at(idx)==" "){
            if(idx==0){
                string.remove(idx,1);
            }
            else if(idx % 2!=0){
                string.remove(idx,1);
                string.insert(idx-1,"0");
                idx++;
            }else{
                string.remove(idx,1);
            }
        }else{
            idx++;
        }
    }
    if(string.length()% 2!=0){
         string.insert(string.length()-1,"0");
    }
    return string;
}
//将十进制int转换为十六进制字符串
static QString decInt2HexStr(int dec)
{
    //保证数据在两帧范围内
    if(dec > 65535)
    {
        QMessageBox::information(NULL, "警告", "输入超出规定范围（input < 65535）");
        return "0";
    }
    QString hexStr;
    int temp = dec / 16;
    int left = dec % 16;
    if(temp > 0)
        hexStr += decInt2HexStr(temp);
    if(left < 10)
        hexStr += (left + '0');
    else
        hexStr += ('A' + left - 10);
    return hexStr;
}
/*------------------------------------------------------------------------------
 * 手柄控制类，用于检测热插拔，上电连接，数据信号发送等。
 * 用于测试时，上层只需要调用findDevs（查找设备）,testStart,testStop（已选中设备），即可。
 * 用于实际控制时，上层只需要调用start（其中目标VID,PID，可用于检测热插拔等）。若存在则启动，
 *    若不存在，后续热插拔会自动启动。
------------------------------------------------------------------------------*/
CJoystick::CJoystick(int joystickType, int userRole, QWidget *parent)
    :QWidget(parent)
{  
    io = nullptr;
    m_joystickType = joystickType;
    hDevNotify = nullptr;
    //无线游戏手柄
    Wireless_joystick_init(userRole);
    connect(io, SIGNAL(sig_key(QString,int,int,int)), this, SIGNAL(sig_key(QString,int,int,int)));

    connect(this, SIGNAL(sig_open_dev(int,int)), io, SLOT(open(int,int)));
    connect(this, SIGNAL(sig_close_dev()), io, SLOT(close()));

    connect(io, SIGNAL(sig_connected()), this, SIGNAL(sig_connected()));
    connect(io, SIGNAL(sig_disconnected()), this, SIGNAL(sig_disconnected()));
}



CJoystick::~CJoystick()
{
    emit sig_close_dev();

    if(io){
        io->deleteLater();
    }


    //无线游戏手柄
        ioThread->quit();
        ioThread->wait();
        delete ioThread;
        ioThread = nullptr;

    if(hDevNotify)
        UnregisterDeviceNotification(hDevNotify);
}

void CJoystick::Wireless_joystick_init(int userRole)
{
    role = userRole;
    info = NULL;
    dev = 0;
    dev_vid = 0;
    dev_pid = 0;

    RegisterHidDeviceNotify();

    ioThread = new QThread(this);
    io = new CJoystickIO(m_joystickType);
    io->moveToThread(ioThread);
    ioThread->start();

}
void CJoystick::start(uint16_t value1, uint32_t value2)
{   
    //无线游戏手柄
        if(value1==0 && value2==0)
            return;
        dev_vid = value1;
        dev_pid = value2;
        emit sig_open_dev(value1, value2);
}

/**
 * @brief CJoystick::findDevs 返回所有设备信息，格式为“设备串号&VID&PID”，上层解析可根据此格式
 * @return QStringList
 */
QStringList CJoystick::findDevs()
{
    //无线游戏手柄
        QStringList devs;
        QString dev;
        hid_device_info *info = hid_enumerate(0, 0);
        if(info)
        {
            while(info)
            {
                dev.clear();
                dev = QString::fromWCharArray(info->product_string) + QString("&");
                dev += QString("%1&").arg(info->vendor_id, 4, 16, QChar('0')).toUpper();
                dev += QString("%1").arg(info->product_id, 4, 16, QChar('0')).toUpper();
                devs << dev;
                info = info->next;
            }
        }
        hid_free_enumeration(info);
        return devs;
}

void CJoystick::testStart(int vid, int pid)
{
    if(role != 1){
        return;
    }
    emit sig_open_dev(vid, pid);
}

void CJoystick::testStop()
{
    if(role != 1){
        return;
    }
    emit sig_close_dev();
}

bool CJoystick::nativeEvent(const QByteArray &eventType, void *message, long *result)
{
    if(role == 1){
        return false;
    }
    MSG* msg= reinterpret_cast<MSG*>(message);
    int msgType = msg->message;
    if(msgType == WM_DEVICECHANGE){
        PDEV_BROADCAST_HDR lpdb = (PDEV_BROADCAST_HDR )msg->lParam;

        switch(msg->wParam){
            case DBT_DEVICEARRIVAL:    //设备插入
                if (lpdb->dbch_devicetype == DBT_DEVTYP_DEVICEINTERFACE) {
                   isRightVidAndPid(lpdb);
                }
                break;
            case DBT_DEVICEREMOVECOMPLETE:  //设备拔出
                if (lpdb->dbch_devicetype == DBT_DEVTYP_DEVICEINTERFACE) {
                    PDEV_BROADCAST_DEVICEINTERFACE pDevInf =(PDEV_BROADCAST_DEVICEINTERFACE)lpdb;
                    QString pname=QString::fromWCharArray(pDevInf->dbcc_name+4);
                    QRegularExpression re("HID#(?<guid>.{38})_VID&(?<vid>\\w{8})_PID&(?<pid>\\w{4})");
                    QRegularExpressionMatch match = re.match(pname);
                    if (match.hasMatch()) {
                        emit sig_close_dev();
                    }
                }
            break;
        }
    }
    return false;
}

bool CJoystick::RegisterHidDeviceNotify()
{
    DEV_BROADCAST_DEVICEINTERFACE NotificationFilter;
    GUID HidGuid;
    HidD_GetHidGuid(&HidGuid);
    ZeroMemory( &NotificationFilter, sizeof(NotificationFilter));
    NotificationFilter.dbcc_size = sizeof(DEV_BROADCAST_DEVICEINTERFACE);
    NotificationFilter.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
    NotificationFilter.dbcc_classguid = HidGuid;
    hDevNotify = RegisterDeviceNotification((HANDLE)this->winId(), &NotificationFilter, DEVICE_NOTIFY_WINDOW_HANDLE);
    if(!hDevNotify)
        return false;

    return true;
}

bool CJoystick::isRightVidAndPid(void *p)
{
    if(dev_vid==0 && dev_pid==0){
        return false;
    }
    PDEV_BROADCAST_DEVICEINTERFACE pDevInf =(PDEV_BROADCAST_DEVICEINTERFACE)p;
    QString pname=QString::fromWCharArray(pDevInf->dbcc_name+4);
    QRegularExpression re("HID#(?<guid>.{38})_VID&(?<vid>\\w{8})_PID&(?<pid>\\w{4})");
    QRegularExpressionMatch match = re.match(pname);
    if (match.hasMatch()) {
        bool ok;
        UINT16 vid = match.captured(2).right(4).toInt(&ok, 16);
        UINT16 pid = match.captured(3).right(4).toInt(&ok, 16);
        if(vid==dev_vid && pid==dev_pid){
            emit sig_open_dev(vid, pid);
        }
    }
    return true;
}


void CJoystick::slotComConnected()
{
    emit sig_connected();
}


void CJoystick::closeDvs()
{
    io->close();
}
