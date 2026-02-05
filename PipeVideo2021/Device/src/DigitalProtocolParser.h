#pragma once
#include "ProtocolParser.h"

class DigitalProtocolParser : public ProtocolParser
{
public:
    DigitalProtocolParser();

    virtual int Serialize(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_Len, int& p_LenOut, int& p_TimeoutOut);
    virtual int Parse(CmdStruct& p_ProtocolCmd, uint8_t* p_Cmd, int p_Len);

private:
    int SerializeCableCar(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_LenOut, int& p_TimeoutOut);
    int SerializeCar(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_LenOut, int& p_TimeoutOut);
    int SerializePtz(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_LenOut, int& p_TimeoutOut);
    //int SerializeJoystick(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd);

    int BuildCmd(uint8_t p_SlaveCode, uint8_t p_CmdCode, uint16_t p_FuncCode, uint8_t* p_Value, int p_ValueLen, uint8_t* p_Cmd);
    int SerializeCalibrationParam(Srod::Device::CalibratingParam* p_CalibData, uint8_t* p_Cmd, int p_Len);
    int PraseCalibrationParam(int p_type, Srod::Device::CalibratingParam* p_CalibData, uint8_t* p_Cmd);
    int BuildCtrlCmd(CmdStruct p_ProtocolCmd, CmdDevice p_Device, uint16_t p_FuncCode, uint8_t* p_Cmd);
};