#pragma once
#include "DeviceSession.h"


class Crawler
{

public:
    Crawler();
    virtual ~Crawler();
    static Crawler* Instance();
    static Crawler* Instance(int p_DeviceMode);
    static void ClearInstance();

    virtual int OpenDevice(SrodDevice p_deviceInfo, lpDeviceCallback p_lpCallback, void* p_pUser, int p_type) = 0;
    virtual int CloseDevice() = 0;
    virtual int SetDeviceConnectCB(int p_type, lpDeviceConnectCallback p_lpCallback, void* p_pUser) = 0;
    virtual int CableCarCtrl(SrodCableCarCtrl p_CableCarCtrl) = 0;
    virtual int CarCtrl(SrodCarCtrl p_CarCtrl) = 0;
    virtual int PtzCtrl(SrodPtzCtrl p_PtzCtrl) = 0;
    virtual int CableCarAttributeOperation(SrodCableCarAttr p_CableCarAttr) = 0;
    virtual int CarAttributeOperation(SrodCarAttr p_CarAttr) = 0;
    virtual int PtzAttributeOperation(SrodPtzAttr p_PtzAttr) = 0;
    virtual int ChangeSerial(int p_type, const char* p_cablecar, int p_cablelen, const char* p_car, int p_len1) = 0;
    virtual int UsbCtrl(std::string cmd, int p_len) = 0;
    virtual int UsbAttr(std::string cmd, int p_len) = 0;

protected:
    DeviceSession* m_CableCarSession;
    DeviceSession* m_CarSession;
    DeviceSession* m_PtzSession;
    DeviceSession* m_JoystickSession;

private:
    static Crawler* m_Instance;
};