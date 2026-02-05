#ifndef _I_THIRD_DEVICE_TOOL_H_
#define _I_THIRD_DEVICE_TOOL_H_

class IThirdDeviceTool
{
public:
    IThirdDeviceTool(void)
    {
        m_nPtzCtrlType = -1;
    }
    virtual ~IThirdDeviceTool(void)
    {
    }

    int GetPtzCtrlType()
    {
        return m_nPtzCtrlType;
    }

    virtual int OpenPtz(int ptzCtrlType, const char* dvsIP, int port, int addr485, const char* user, const char* pwd) = 0;
    virtual void ClosePtz() = 0;

    virtual int PtzStop() = 0;

    virtual int FocusNear() = 0;
    virtual int FocusFar() = 0;
    virtual int FocusAuto() = 0;

    virtual int ZoomIn() = 0;
    virtual int ZoomOut() = 0;

    virtual int PtzTurnLeft() = 0;
    virtual int PtzTurnRight() = 0;
    virtual int PtzTurnUp() = 0;
    virtual int PtzTurnDown() = 0;
    virtual int PtzReset() = 0;
    virtual int SetPtzPos(int horizontal, int vertical, int zoom) = 0;
    virtual int GetPtzPos(int& horizontal, int& vertical, int& zoom) = 0;

    virtual int PtzRunBrush() = 0;
    virtual int PtzStopBrush() = 0;
    virtual int PtzOpenLight() = 0;
    virtual int PtzCloseLight() = 0;

    virtual int PtzGotoPreset(unsigned int presetID) = 0;

    virtual int GetThermalTemperature(float& thermal)
    {
        return 0;
    }

protected:
    int			m_nPtzCtrlType;
};

#endif //_I_THIRD_DEVICE_TOOL_H_