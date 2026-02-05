#pragma once
#include "ProtocolParser.h"

class AnalogProtocolParser : public ProtocolParser
{
public:
    AnalogProtocolParser();

    virtual int Serialize(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_Len, int& p_LenOut, int& p_TimeoutOut);
    virtual int Parse(CmdStruct& p_ProtocolCmd, uint8_t* p_Cmd, int p_Len);

private:
    /*旧改协议*/
    int SerializeCableCar(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_LenOut, int& p_TimeoutOut);
    int SerializeCar(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_LenOut, int& p_TimeoutOut);
    int SerializePtz(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_LenOut, int& p_TimeoutOut);

    int BuildCmd(uint8_t p_Value1, uint8_t p_Value2, uint8_t p_Value3, uint8_t p_Value4, uint8_t p_Value5, uint8_t p_Value6, uint8_t* p_Cmd);
    int BuildCmd(uint8_t* p_Value, int p_Len, uint8_t* p_Cmd);
    int PraseCalibrationParam(Srod::Device::CalibratingParam* p_CalibData, uint8_t* p_Cmd);
    int PraseMeterCalibrationParam(Srod::Device::CalibratingParam* p_CalibData, uint8_t* p_Cmd);
    int SerializeCalibrationParam(Srod::Device::CalibratingParam* p_CalibData, uint8_t* p_Cmd, int p_len);
};
