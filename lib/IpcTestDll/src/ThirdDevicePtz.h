#ifndef _THIRD_DEVICE_PTZ_H_
#define _THIRD_DEVICE_PTZ_H_

#include "TcUnsThread.h"
#include "IThirdDeviceTool.h"
#include "TcUnsMutex.h"
#include "ThirdDeviceTestTool.h"
#include "UsrCommonConst.h"

class ThirdDevicePtz : public TcUnsThread
{
public:
    ThirdDevicePtz(void);
    ~ThirdDevicePtz(void);

    int OpenPtz(int ptzCtrlType, const char* dvsIP, int port, int addr485, const char* user, const char* pwd);
    void ClosePtz();

    void SetMessageFrequency(int msec);

    int PtzStop();

    int FocusNear();
    int FocusFar();
    int FocusAuto();

    int ZoomIn();
    int ZoomOut();

    int PtzTurnLeft();
    int PtzTurnRight();
    int PtzTurnUp();
    int PtzTurnDown();
    int PtzReset();

    int SetPtzPosCallback(funcCallbackPtzPos func, ulong dwUser);
    int SetPtzPos(int horizontal, int vertical, int zoom);

    int PtzRunBrush();
    int PtzStopBrush();
    int PtzOpenLight();
    int PtzCloseLight();

    int PtzGotoPreset(unsigned int presetID);

    int SetThermalTemperatureCallback(funcCallbackThermalTemperature func, unsigned long dwUser);
private:
    virtual bool BeforeThreadStart();
    virtual bool AfterThreadStop();
    virtual int Thread();

    void GetPtzPos();

    void GetThermalTemperature();

private:
    void ResetCallback();
    //int Connect();
    //void Disconnect();

    //int ReadRoadbaseStatus();

    //ushort CheckPlateTransferStatus(TsRoadbase* pRoadbase, ushort nState);

    //int ReadRegisters(ushort nRoadbaseType,unsigned char roadbaseID, const TsRoadbaseActionParam& actionParam, ushort& status);

    //int TransmitMsg(const char* src, ushort srcLen, char* dest, ushort expectDestLen);

private:
    ThirdDevicePtz(const ThirdDevicePtz&);
    ThirdDevicePtz& operator=(const ThirdDevicePtz&);

private:
    TcUnsMutex				m_mutex;
    IThirdDeviceTool*		m_pThirdDeviceTool;

    funcCallbackPtzPos		m_funcCallbackPtzPos;
    ulong					m_dwUserCallbackPtzPos;

    funcCallbackThermalTemperature m_funcCallbackThermalTemperature;
    ulong						   m_dwUserCallbackThermalTemperature;
};

#endif //_THIRD_DEVICE_PTZ_H_