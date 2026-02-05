#ifndef _RS485_TOOL_H_
#define _RS485_TOOL_H_

#include "IThirdDeviceTool.h"
#include "TcCmdTransmitProxy.h"

class RS485Tool : public IThirdDeviceTool
{
public:
    RS485Tool(void);
    ~RS485Tool(void);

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

private:
    int SetZoom(int zoom);
    int GetZoom(int& zoom);

    int SetHorizontal(int horizontal);
    int GetHorizontal(int& horizontal);

    int SetVertical(int vertical);
    int GetVertical(int& vertical);

    int RS485SendAndRecv(const char* func);

    uchar CheckSum(uchar* data, int len);
    void ClearSocket();

private:
    int						m_nAddr485;

    bool					m_bOpen;
    TcUnsSocket				m_socket;
    int						m_nTimeout;
    TcCmdTransmitProxy		m_socketProxy;

    uchar					speed_;
    uchar					pelco_d_cmd_[10];
    uchar					pelco_d_recv_[10];
};

#endif //_RS485_TOOL_H_