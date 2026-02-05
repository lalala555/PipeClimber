#pragma once
#include "Crawler.h"

/* 模拟车通用串口只有2个， 小车和云台为同一串口， session只有线车和小车 */
class AnalogCrawler : public Crawler
{
public:
    AnalogCrawler(std::string p_SessionType = "new");
    virtual ~AnalogCrawler();

    virtual int OpenDevice(SrodDevice p_deviceInfo, lpDeviceCallback p_lpCallback, void* p_pUser, int p_type);
    virtual int CloseDevice();
    virtual int SetDeviceConnectCB(int p_type, lpDeviceConnectCallback p_lpCallback, void* p_pUser);
    virtual int CableCarCtrl(SrodCableCarCtrl p_CableCarCtrl);
    virtual int CarCtrl(SrodCarCtrl p_CarCtrl);
    virtual int PtzCtrl(SrodPtzCtrl p_PtzCtrl);
    virtual int CableCarAttributeOperation(SrodCableCarAttr p_CableCarAttr);
    virtual int CarAttributeOperation(SrodCarAttr p_CarAttr);
    virtual int PtzAttributeOperation(SrodPtzAttr p_PtzAttr);
    virtual int ChangeSerial(int p_type, const char* p_cablecar, int p_cablelen, const char* p_car, int p_len1);
    virtual int UsbCtrl(std::string cmd, int p_len);
    virtual int UsbAttr(std::string cmd, int p_len);

private:
    std::string m_DeviceModel;
    std::string m_SessionType;
};