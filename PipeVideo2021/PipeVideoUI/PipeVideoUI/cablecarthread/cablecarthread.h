#ifndef CABLECARTHREAD_H
#define CABLECARTHREAD_H

#include <QObject>
#include "common.h"
#include "SrodDeviceDefine.pb.h"

typedef  struct{
    CmdType                             p_CmdType;
    Srod::Device::CABLE_CAR_ATTRIBUTE   p_CableCarAttr;
    Srod::Device::CABLE_CAR_CTRL        p_CableCarCtrl;
}stCableCarCmd;

class CableCarThread : public QObject
{
    Q_OBJECT
public:
    CableCarThread();
    ~CableCarThread();

private:
    void InitCableCar();
    void UninitCableCar();

signals:
    void SigCableCarState(Srod::Device::CableCarStatus p_State);

public slots:
    void SlotCableCarCmd(stCableCarCmd p_CmdType, char* p_Value, int p_Len);
    void StopCableCarThread();

private:
    Srod::Device::CableCarAttributeParam m_CableCarAttr;

};

#endif // CABLECARTHREAD_H
