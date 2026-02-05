#include "ProtocolParser.h"
#include "DeviceBase.h"
#include "DigitalProtocolParser.h"
#include "AnalogProtocolParser.h"

ProtocolParser* ProtocolParser::m_Instance = nullptr;

ProtocolParser::ProtocolParser()
{
}

ProtocolParser* ProtocolParser::Instance(int p_DeviceType)
{
    if (m_Instance == nullptr)
    {
        if (p_DeviceType == SROD_DEVICE_DIGITAL)
            m_Instance = new DigitalProtocolParser();
        else if (p_DeviceType == SROD_DEVICE_ANALOG)
            m_Instance = new AnalogProtocolParser();
    }
    return m_Instance;
}

ProtocolParser* ProtocolParser::Instance()
{
    return m_Instance;
}

void ProtocolParser::ClearProtocolParser()
{
    if (m_Instance == nullptr)
        return;
    delete m_Instance;
    m_Instance = nullptr;
}
