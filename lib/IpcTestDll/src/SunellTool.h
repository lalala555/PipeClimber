#ifndef _SUNELL_TOOL_H_
#define _SUNELL_TOOL_H_

#include "IThirdDeviceTool.h"
#include "TcCmdTransmitProxy.h"

class SunellTool : public IThirdDeviceTool
{
public:
    SunellTool(void);
    ~SunellTool(void);

    virtual int OpenPtz(int ptzCtrlType, const char* dvsIP, int port, int addr485, const char* user, const char* pwd);
    virtual void ClosePtz();

    virtual int PtzStop();

    virtual int FocusNear();
    virtual int FocusFar();
    virtual int FocusAuto();

    virtual int ZoomIn();
    virtual int ZoomOut();

    virtual int PtzTurnLeft();
    virtual int PtzTurnRight();
    virtual int PtzTurnUp();
    virtual int PtzTurnDown();
    virtual int PtzReset();
    virtual int SetPtzPos(int horizontal, int vertical, int zoom);
    virtual int GetPtzPos(int& horizontal, int& vertical, int& zoom);

    virtual int PtzRunBrush();
    virtual int PtzStopBrush();
    virtual int PtzOpenLight();
    virtual int PtzCloseLight();

    virtual int PtzGotoPreset(unsigned int presetID);

    virtual int GetThermalTemperature(float& thermal);

private:
    uchar CheckSum(uchar* data, int len);
    void ClearSocket();

private:
    bool					m_bOpen;
    uint					m_nSnHandle;
};

#endif //_SUNELL_TOOL_H_