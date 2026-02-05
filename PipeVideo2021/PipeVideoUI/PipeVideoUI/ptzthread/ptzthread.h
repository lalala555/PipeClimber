#ifndef PTZTHREAD_H
#define PTZTHREAD_H

#include <QObject>
#include "common.h"
#include "SrodDeviceDefine.pb.h"


typedef  struct{
    CmdType                       p_CmdType;
    Srod::Device::PTZ_ATTRIBUTE   p_PtzAttr;
    Srod::Device::PTZ_CTRL        p_PtzCtrl;
}stPtzCmd;

class PtzThread : public QObject
{
    Q_OBJECT
public:
    PtzThread();

private:
    void InitPtz();
    void UninitPtz();

signals:
    void SigPtzState(Srod::Device::PtzStatus p_State);

public slots:
    void SlotPtzCmd(stPtzCmd p_CmdType, char* p_Value, int p_Len);

    void SlotUsbPtzCmd(int cmdtype, std::string cmd, int p_Len);

private:
    Srod::Device::PtzAttributeParam m_PtzAttr;
    QMutex mutex;
};

#endif // PTZTHREAD_H
