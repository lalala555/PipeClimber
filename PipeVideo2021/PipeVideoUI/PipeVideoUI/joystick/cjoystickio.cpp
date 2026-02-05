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
#include "cjoystickio.h"
#include "hidapi.h"
#include <dbt.h>
#include <setupapi.h>
#pragma comment( lib, "setupapi.lib" )
extern "C" {
#include <hidsdi.h>
}
#pragma comment( lib, "hidapi.lib" )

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
/*------------------------------------------------------------------------------*/
/*    手柄读写类，用于定时读写数据，需要将其放至子进程，否则会造成主进程阻塞。               */
/*------------------------------------------------------------------------------*/
CJoystickIO::CJoystickIO(int joystickType,QObject *parent)
    :QObject(parent),
      devPlugin(false)
{
    m_joystickType = joystickType;
    //无线游戏手柄
    Wireless_joystick_init();
}

CJoystickIO::~CJoystickIO()
{
    //无线游戏手柄
    closeWirelessJoystick();
    close();
}


void CJoystickIO::Wireless_joystick_init()
{
    usbReadTimer = nullptr;
    info = NULL;
    dev = 0;
    memset((char*)&oriData, 0, sizeof(oriData));

    keys << "rb"     // key rb               0
         << "lb"     // key lb               1
         << "rt"     // key rt               2
         << "lt"     // key lt                3
         << "ls"     // left-stick            4
         << "rs"     // right-stick            5
         << "lsc"    // key left-stick center   6
         << "rsc"    // key right-stick center   7
         << "bk"     // key back               8
         << "gu"     // key guide up          9
         << "gd"     // key guide down        10
         << "gl"     // key guide left        11
         << "gr"     // key guide right       12
         << "st"     // key start             13
         << "y"      // key y     14
         << "x"      // key x     15
         << "a"      // key a     16
         << "b";     // key b     17

    // 增加：2019.01.16
    guideBitArray.resize(8);
    guideBitArray.fill(false);
    lrtBitArray.resize(2);
    lrtBitArray.fill(false);
}

void CJoystickIO::openWirelessJoystick(int vid, int pid)
{
    // 启动前先关闭，确保设备不重用，并且可作为重启之用。
    close();

    usbReadTimer = new QTimer;
    connect(usbReadTimer, SIGNAL(timeout()), this, SLOT(usbReadTimer_timeout()));
    usbReadTimer->setInterval(25);//25

    devPlugin = false;

    info = hid_enumerate(vid, pid);
    if(info){
        dev = hid_open(info->vendor_id, info->product_id, 0);
        if(dev){
            hid_set_nonblocking(dev, 1);
            devPlugin = true;
            qDebug() << (QString("已接入设备：") + QString::fromWCharArray(info->product_string));
            usbReadTimer->start();
            emit sig_connected();
        }
    }else{
        dev = 0;
    }
}

void CJoystickIO::closeWirelessJoystick()
{
    if(usbReadTimer!=nullptr && usbReadTimer->isActive()){
        usbReadTimer->stop();
        delete usbReadTimer;
        usbReadTimer = nullptr;
    }
    if(info){
        hid_free_enumeration(info);
        info = NULL;
    }
    if(dev){
        hid_close(dev);
        hid_exit();
        dev = 0;
    }
    devPlugin = false;
}

void CJoystickIO::open(int value1, int value2)
{
#if 0
    QFile f(QString("joystick.txt"));
    f.open(QIODevice::ReadWrite);
    QTextStream text_stream(&f);
    text_stream << this->thread();
    f.flush();
    f.close();
#endif 
    openWirelessJoystick(value1,value2);

}

void CJoystickIO::close()
{
    closeWirelessJoystick();
}

#if JOYSTICK_BLUETOOTH_USED
// 蓝牙手柄处理
void CJoystickIO::usbReadTimer_timeout()
{
    int ret = hid_read_timeout(dev, recvData, 100, 1);

    // 若返回数据长度小于等于0，则无需发送信号。
    if(ret <= 0){
        // 若返回数据长度小于0时，表示有错误，读取错误做对应处理。
        if(ret == -1){
            wchar_t *err = (wchar_t*)hid_error(dev);
            if(QString::fromWCharArray(err).contains("设备没有连接。")){
                emit sig_disconnected();
                close();
            }
        }
        return;
    }

    p_joystick_value_t data = (p_joystick_value_t)recvData;
    if(data->fmH != 0x0003){
        return;
    }
    if(data->guide != oriData.guide){
        if(data->guide == 0x0f){
            switch(oriData.guide){
            case 0x00:
                emit sig_key(keys.at(9), 0, 0, 0);
                break;
            case 0x02:
                emit sig_key(keys.at(12), 0, 0, 0);
                break;
            case 0x04:
                emit sig_key(keys.at(10), 0, 0, 0);
                break;
            case 0x06:
                emit sig_key(keys.at(11), 0, 0, 0);
                break;
            }
        }
        if(oriData.guide == 0x0f){
            switch(data->guide){
            case 0x00:
                emit sig_key(keys.at(9), 1, 0, 0);
                break;
            case 0x02:
                emit sig_key(keys.at(12), 1, 0, 0);
                break;
            case 0x04:
                emit sig_key(keys.at(10), 1, 0, 0);
                break;
            case 0x06:
                emit sig_key(keys.at(11), 1, 0, 0);
                break;
            }
        }
    }
    if(data->b3.byte != oriData.b3.byte){
        if(data->b3.bit.a != oriData.b3.bit.a){
            if(data->b3.bit.a){
                emit sig_key(keys.at(16), 1, 0, 0);
            }else{
                emit sig_key(keys.at(16), 0, 0, 0);
            }
        }
        if(data->b3.bit.b != oriData.b3.bit.b){
            if(data->b3.bit.b){
                emit sig_key(keys.at(17), 1, 0, 0);
            }else{
                emit sig_key(keys.at(17), 0, 0, 0);
            }
        }
        if(data->b3.bit.x != oriData.b3.bit.x){
            if(data->b3.bit.x){
                emit sig_key(keys.at(15), 1, 0, 0);
            }else{
                emit sig_key(keys.at(15), 0, 0, 0);
            }
        }
        if(data->b3.bit.y != oriData.b3.bit.y){
            if(data->b3.bit.y){
                emit sig_key(keys.at(14), 1, 0, 0);
            }else{
                emit sig_key(keys.at(14), 0, 0, 0);
            }
        }
        if(data->b3.bit.lb != oriData.b3.bit.lb){
            if(data->b3.bit.lb){
                emit sig_key(keys.at(1), 1, 0, 0);
            }else{
                emit sig_key(keys.at(1), 0, 0, 0);
            }
        }
        if(data->b3.bit.rb != oriData.b3.bit.rb){
            if(data->b3.bit.rb){
                emit sig_key(keys.at(0), 1, 0, 0);
            }else{
                emit sig_key(keys.at(0), 0, 0, 0);
            }
        }
    }
    if(data->b4.byte != oriData.b4.byte){
        if(data->b4.bit.lt != oriData.b4.bit.lt){
            if(data->b4.bit.lt){
                emit sig_key(keys.at(3), 1, 0, 0);
            }else{
                emit sig_key(keys.at(3), 0, 0, 0);
            }
        }
        if(data->b4.bit.rt != oriData.b4.bit.rt){
            if(data->b4.bit.rt){
                emit sig_key(keys.at(2), 1, 0, 0);
            }else{
                emit sig_key(keys.at(2), 0, 0, 0);
            }
        }
        if(data->b4.bit.back != oriData.b4.bit.back){
            if(data->b4.bit.back){
                emit sig_key(keys.at(8), 1, 0, 0);
            }else{
                emit sig_key(keys.at(8), 0, 0, 0);
            }
        }
        if(data->b4.bit.start != oriData.b4.bit.start){
            if(data->b4.bit.start){
                emit sig_key(keys.at(13), 1, 0, 0);
            }else{
                emit sig_key(keys.at(13), 0, 0, 0);
            }
        }
        if(data->b4.bit.betop != oriData.b4.bit.betop){
            if(data->b4.bit.betop){
                //    emit sig_betop(true);
            }else{
                //    emit sig_betop(false);
            }
        }
        if(data->b4.bit.lsc != oriData.b4.bit.lsc){
            if(data->b4.bit.lsc){
                emit sig_key(keys.at(6), 1, 0, 0);
            }else{
                emit sig_key(keys.at(6), 0, 0, 0);
            }
        }
        if(data->b4.bit.rsc != oriData.b4.bit.rsc){
            if(data->b4.bit.rsc){
                emit sig_key(keys.at(7), 1, 0, 0);
            }else{
                emit sig_key(keys.at(7), 0, 0, 0);
            }
        }
    }
    if(data->lsx != oriData.lsx || data->lsy != oriData.lsy){
        emit sig_key(keys.at(4), data->lsx, data->lsy, 0);
    }
    if(data->rsx != oriData.rsx || data->rsy != oriData.rsy){
        emit sig_key(keys.at(5), data->rsx, data->rsy, 0);
    }
    oriData = *data;
}
#endif

// 增加：2019.01.16
#if JOYSTICK_WIRELESS_USED
// 无线手柄处理
void CJoystickIO::usbReadTimer_timeout()
{
    int ret = hid_read_timeout(dev, recvData, 100, 1);
    // 若返回数据长度小于等于0，则无需发送信号。
    if(ret <= 0){
        // 若返回数据长度小于0时，表示有错误，读取错误做对应处理。
        if(ret == -1){
            wchar_t *err = (wchar_t*)hid_error(dev);
            if(QString::fromWCharArray(err).contains("设备没有连接。")){
                emit sig_disconnected();
                close();
            }
        }
        return;
    }

    p_joystick_value_t data = (p_joystick_value_t)recvData;
    if(ret != 14){
        return;
    }

    if(data->lsx != oriData.lsx || data->lsy != oriData.lsy){
        emit sig_key(keys.at(4), data->lsx, data->lsy, 0);
    }
    if(data->rsx != oriData.rsx || data->rsy != oriData.rsy){
        emit sig_key(keys.at(5), data->rsx, data->rsy, 0);
    }

    if(data->lrt != oriData.lrt){
        if(data->lrt >= 0xe0){
            if(lrtBitArray.testBit(0) == false){
                emit sig_key(keys.at(3), 1, 0, 0);
                lrtBitArray.setBit(0);
            }
        }else if(data->lrt >= 0x80){
            if(lrtBitArray.testBit(0) == true){
                emit sig_key(keys.at(3), 0, 0, 0);
                lrtBitArray.clearBit(0);
            }
        }else if(data->lrt >= 0x10){
            if(lrtBitArray.testBit(1) == true){
                emit sig_key(keys.at(2), 0, 0, 0);
                lrtBitArray.clearBit(1);
            }
        }else{
            if(lrtBitArray.testBit(1) == false){
                emit sig_key(keys.at(2), 1, 0, 0);
                lrtBitArray.setBit(1);
            }
        }
    }

    if(data->b10.byte != oriData.b10.byte){
        if(data->b10.bit.a != oriData.b10.bit.a){
            if(data->b10.bit.a){
                emit sig_key(keys.at(16), 1, 0, 0);
            }else{
                emit sig_key(keys.at(16), 0, 0, 0);
            }
        }
        if(data->b10.bit.b != oriData.b10.bit.b){
            if(data->b10.bit.b){
                emit sig_key(keys.at(17), 1, 0, 0);
            }else{
                emit sig_key(keys.at(17), 0, 0, 0);
            }
        }
        if(data->b10.bit.x != oriData.b10.bit.x){
            if(data->b10.bit.x){
                emit sig_key(keys.at(15), 1, 0, 0);
            }else{
                emit sig_key(keys.at(15), 0, 0, 0);
            }
        }
        if(data->b10.bit.y != oriData.b10.bit.y){
            if(data->b10.bit.y){
                emit sig_key(keys.at(14), 1, 0, 0);
            }else{
                emit sig_key(keys.at(14), 0, 0, 0);
            }
        }
        if(data->b10.bit.lb != oriData.b10.bit.lb){
            if(data->b10.bit.lb){
                emit sig_key(keys.at(1), 1, 0, 0);
            }else{
                emit sig_key(keys.at(1), 0, 0, 0);
            }
        }
        if(data->b10.bit.rb != oriData.b10.bit.rb){
            if(data->b10.bit.rb){
                emit sig_key(keys.at(0), 1, 0, 0);
            }else{
                emit sig_key(keys.at(0), 0, 0, 0);
            }
        }
        if(data->b10.bit.back != oriData.b10.bit.back){
            if(data->b10.bit.back){
                emit sig_key(keys.at(8), 1, 0, 0);
            }else{
                emit sig_key(keys.at(8), 0, 0, 0);
            }
        }
        if(data->b10.bit.start != oriData.b10.bit.start){
            if(data->b10.bit.start){
                emit sig_key(keys.at(13), 1, 0, 0);
            }else{
                emit sig_key(keys.at(13), 0, 0, 0);
            }
        }
    }
    if(data->guide != oriData.guide)
    {
        joysitck_value_t filterOriData;
        //根据测试不同电脑的oriData.guide都不一样，需取oriData.guide后五位
        filterOriData.guide = ((oriData.guide)&0x1f);

        switch (filterOriData.guide)
        {
        case 0x01:
        case 0x02:
        case 0x04:
        case 0x0c:
        case 0x14:
        case 0x1c:
            if(guideBitArray.testBit(0)){
                emit sig_key(keys.at(9), 0, 0, 0);
                guideBitArray.clearBit(0);
            }
            if(guideBitArray.testBit(1)){
                emit sig_key(keys.at(10), 0, 0, 0);
                guideBitArray.clearBit(1);
            }
            if(guideBitArray.testBit(2)){
                emit sig_key(keys.at(11), 0, 0, 0);
                guideBitArray.clearBit(2);
            }
            if(guideBitArray.testBit(3)){
                emit sig_key(keys.at(12), 0, 0, 0);
                guideBitArray.clearBit(3);
            }
            if(guideBitArray.testBit(4)){
                emit sig_key(keys.at(6), 0, 0, 0);
                guideBitArray.clearBit(4);
            }
            if(guideBitArray.testBit(5)){
                emit sig_key(keys.at(7), 0, 0, 0);
                guideBitArray.clearBit(5);
            }
            break;
        default:
            break;
        }
        joysitck_value_t filterData;
        //根据测试不同电脑的data->guide都不一样，需取data->guide后五位
        filterData.guide = ((data->guide)&0x1f);
        //        qDebug()<<__FUNCTION__<<"filterData.guide="<<filterData.guide;

        switch(filterData.guide){
        case 0x01:
            emit sig_key(keys.at(6), 1, 0, 0);
            guideBitArray.setBit(4);
            break;
        case 0x02:
            emit sig_key(keys.at(7), 1, 0, 0);
            guideBitArray.setBit(5);
            break;
        case 0x04:
            emit sig_key(keys.at(9), 1, 0, 0);
            guideBitArray.setBit(0);
            break;
        case 0x0c:
            emit sig_key(keys.at(12), 1, 0, 0);
            guideBitArray.setBit(3);
            break;
        case 0x14:
            emit sig_key(keys.at(10), 1, 0, 0);
            guideBitArray.setBit(1);
            break;
        case 0x1c:
            emit sig_key(keys.at(11), 1, 0, 0);
            guideBitArray.setBit(2);
            break;
        default:
            // 在无线版应用时，按下会出现不单纯的上下左右键值，当释放时，无法完全释放所有被锁住的按键。
            // 故在此对不单纯的键值进行全释放操作。
            if(guideBitArray.testBit(0)){
                emit sig_key(keys.at(9), 0, 0, 0);
                guideBitArray.clearBit(0);
            }
            if(guideBitArray.testBit(1)){
                emit sig_key(keys.at(10), 0, 0, 0);
                guideBitArray.clearBit(1);
            }
            if(guideBitArray.testBit(2)){
                emit sig_key(keys.at(11), 0, 0, 0);
                guideBitArray.clearBit(2);
            }
            if(guideBitArray.testBit(3)){
                emit sig_key(keys.at(12), 0, 0, 0);
                guideBitArray.clearBit(3);
            }
            if(guideBitArray.testBit(4)){
                emit sig_key(keys.at(6), 0, 0, 0);
                guideBitArray.clearBit(4);
            }
            if(guideBitArray.testBit(5)){
                emit sig_key(keys.at(7), 0, 0, 0);
                guideBitArray.clearBit(5);
            }
            break;
        }
    }
    oriData = *data;
}
#endif
