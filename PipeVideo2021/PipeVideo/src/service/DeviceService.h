#pragma once
#include "SrodCallback.h"
#include "SrodDeviceDefine.pb.h"
#include "SrodCallBackType.pb.h"
#include "SrodError.pb.h"
#include <mutex>

using namespace std;

class DeviceService
{
public:
    DeviceService();
    int OpenDevice(Srod::Device::DeviceInfo& device, lpDeviceCallback p_lpCallback, void* p_pUser, int p_type);
    int CloseDevice();
    int OnCB(int type, int error, void* pInParam, int inLength);
    int SetDeviceCallback(int p_type, lpDeviceConnectCallback p_lpCallback, void* p_pUser);
    void GetDeviceInfo(Srod::Device::DeviceInfo& device);
    void GetDeviceAttribute(int p_type);

    int CableCarCtrl(Srod::Device::CableCarCtrlParam param);
    int GetCableCarAttribute(Srod::Device::CableCarAttribute& cableCarAttr);
    int SetCableCarAttribute(Srod::Device::CableCarAttributeParam& param);
    int GetCableCarStatus(Srod::Device::CableCarStatus& cableCarStatus);

    int CarCtrl(Srod::Device::CarCtrlParam param);
    int GetCarAttribute(Srod::Device::CarAttribute& carAttr);
    int SetCarAttribute(Srod::Device::CarAttributeParam& param);
    int GetCarStatus(Srod::Device::CarStatus& carStatus);
    int GetCurrentCamera();

    int PtzCtrl(Srod::Device::PtzCtrlParam param);
    int GetPtzAttribute(Srod::Device::PtzAttribute& ptzAttr);
    int SetPtzAttribute(Srod::Device::PtzAttributeParam& param);
    int GetPtzStatus(Srod::Device::PtzStatus& ptzStatus);
    int ChangeSerial(int p_type, const char* p_cablecar, int p_cablelen, const char* p_car, int p_carlen);

    int  JoystickInit(int p_type, lpJoystickCallback p_func, void* p_user, const char* p_serial, int p_baud);
    void JoystickUninit();
    int  JoystickStart();
    void JoystickStop();
    int SetSerialPort(int p_type, const char* p_serial, int p_baud);
    void JoystickStatus(void* p_pInParam, int p_inLength);
    void JoystickChannel(int p_channel);
    int GetJoystickChannel();
    //usb摄像头控制
    int UsbCameraCtrl(int p_type, std::string cmd, int p_len);

private:
    void CalculateParamAB(float& a, float& b, int calibratingLow, int calibratingHigh, int measureLow, int measureHigh);
    void CalculateCableCarStatus();
    void CalculateCarStatus();
    void CalculatePtzStatus();

    void InitCalibration(Srod::Device::CalibratingParam* p_calib);
    void InitEleData(Srod::Device::EleParam* p_calib);
    void InitPullData (Srod::Device::PullParam* p_calib);

private:
    lpDeviceCallback                m_pCallback;
    void*                           m_pUser;
    atomic<bool>                    m_bCableCarAttrReady;
    atomic<bool>                    m_bCarAttrReady;
    int                             m_camera;
    Srod::Device::DeviceInfo        m_device;
    Srod::Device::CableCarAttribute m_cableCarAttr;
    Srod::Device::CableCarStatus    m_cableCarStatus;
    Srod::Device::CarAttribute      m_carAttr;
    Srod::Device::CarStatus         m_carStatus;
    Srod::Device::PtzAttribute      m_ptzAttr;
    Srod::Device::PtzStatus         m_ptzStatus;
    recursive_mutex                 m_mutex;
};

