#ifndef _ONVIF_TOOL_H_
#define _ONVIF_TOOL_H_

#include "IThirdDeviceTool.h"
#include <string>

class OnvifTool : public IThirdDeviceTool
{
public:
    OnvifTool(void);
    ~OnvifTool(void);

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
    std::string     _user;
    std::string     _pwd;
    std::string     _ptzUri;
    std::string     _profileToken;
};

#endif //_ONVIF_TOOL_H_