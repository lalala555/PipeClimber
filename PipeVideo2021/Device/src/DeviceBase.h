#pragma once
#include "PBSerializer.h"
#include "SrodError.pb.h"
#include "SrodDeviceDefine.pb.h"
#include "SrodCallback.h"

#define SROD_DEVICE_DIGITAL 1
#define SROD_DEVICE_ANALOG  2
#define SROD_DEVICE_ANALOG_OLD  3

using SrodDevice = Srod::Device::DeviceInfo;
using SrodCableCarCtrl = Srod::Device::CableCarCtrlParam;
using SrodCableCarAttr = Srod::Device::CableCarAttributeParam;
using SrodCarCtrl = Srod::Device::CarCtrlParam;
using SrodCarAttr = Srod::Device::CarAttributeParam;
using SrodPtzCtrl = Srod::Device::PtzCtrlParam;
using SrodPtzAttr = Srod::Device::PtzAttributeParam;

enum class CmdDevice
{
    DEVICE_CMD_CABLECAR = 0,//���߳�
    DEVICE_CMD_CAR, //С��
    DEVICE_CMD_PTZ, //��ͷ
    DEVICE_CMD_JOYSTICK,
    DEVICE_CMD_UNKNOW = 100
};

enum class CmdType
{
    DEVICE_CMD_CTRL = 0,
    DEVICE_CMD_ATTRIBUTE,
    DEVICE_CMD_STATUS
};

struct CmdData
{
    CmdDevice cmdDevice;
    CmdType cmdType;
    int currentCmd;
    Srod::Device::CableCarCtrlParam			cableCarCtrl;
    Srod::Device::CableCarAttributeParam	cableCarAttr;
    Srod::Device::CarCtrlParam				carCtrl;
    Srod::Device::CarAttributeParam			carAttr;
    Srod::Device::PtzCtrlParam				ptzCtrl;
    Srod::Device::PtzAttributeParam			ptzAttr;
    Srod::Device::CableCarStatus			cableCarStatus;
    Srod::Device::CarStatus					carStatus;
    Srod::Device::PtzStatus					ptzStatus;
    bool operator = (const CmdData p_tmp)
    {
        cmdDevice = p_tmp.cmdDevice;
        cmdType = p_tmp.cmdType;
        currentCmd = p_tmp.currentCmd;
        cableCarCtrl = p_tmp.cableCarCtrl;
        cableCarAttr = p_tmp.cableCarAttr;
        carCtrl = p_tmp.carCtrl;
        carAttr = p_tmp.carAttr;
        ptzCtrl = p_tmp.ptzCtrl;
        ptzAttr = p_tmp.ptzAttr;
        cableCarStatus = p_tmp.cableCarStatus;
        carStatus = p_tmp.carStatus;
        ptzStatus = p_tmp.ptzStatus;
    }
};

static uint8_t CalcCRC8(uint8_t* p_Value, int p_Len)
{
    if (p_Value == nullptr || p_Len <= 0)
        return 0;

    uint8_t nRet = p_Value[0] ^ p_Value[1];
    for (int i = 2; i < p_Len; i++)
        nRet = nRet ^ p_Value[i];
    return nRet;
}

typedef CmdData CmdStruct;