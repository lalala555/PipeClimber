#ifndef CARTHREAD_H
#define CARTHREAD_H

#include <QObject>
#include "common.h"
#include "SrodDeviceDefine.pb.h"


typedef  struct{
    CmdType                             p_CmdType;
    Srod::Device::CAR_ATTRIBUTE         p_CarAttr;
    Srod::Device::CAR_CTRL              p_CarCtrl;
}stCarCmd;

class CarThread : public QObject
{
    Q_OBJECT
public:
    CarThread();

signals:
    void SigCarState(Srod::Device::CarStatus p_State);

public slots:
    void SlotCarCmd(stCarCmd p_CmdType, char* p_Value, int p_Len);

private:
    Srod::Device::CarAttributeParam m_CarAttr;
};

#endif // CARTHREAD_H
