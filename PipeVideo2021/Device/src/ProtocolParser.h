#pragma once
#include "DeviceBase.h"

class ProtocolParser
{
public:
    ProtocolParser();
    static ProtocolParser* Instance(int p_DeviceType);
    static ProtocolParser* Instance();
    static void ClearProtocolParser();

    virtual int Serialize(CmdStruct p_ProtocolCmd, uint8_t* p_Cmd, int& p_Len, int& p_LenOut, int& p_TimeoutOut) = 0;
    virtual int Parse(CmdStruct& p_ProtocolCmd, uint8_t* p_Cmd, int p_Len) = 0;

private:
    static ProtocolParser* m_Instance;
};