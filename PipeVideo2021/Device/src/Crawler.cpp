#include "pch.h"
#include "Crawler.h"
#include "DigitalCrawler.h"
#include "AnalogCrawler.h"

Crawler* Crawler::m_Instance = nullptr;

Crawler::Crawler()
    : m_CableCarSession(nullptr)
    , m_CarSession(nullptr)
    , m_PtzSession(nullptr)
    , m_JoystickSession(nullptr)
{

}

Crawler::~Crawler()
{
}

Crawler* Crawler::Instance()
{
    return m_Instance;
}

Crawler* Crawler::Instance(int p_DeviceMode)
{
    if (m_Instance == nullptr)
    {
        if (p_DeviceMode == SROD_DEVICE_DIGITAL)
            m_Instance = new DigitalCrawler();
        else if (p_DeviceMode == SROD_DEVICE_ANALOG)
            m_Instance = new AnalogCrawler();
        else if (p_DeviceMode == SROD_DEVICE_ANALOG_OLD)
            m_Instance = new AnalogCrawler("old");
    }
    return m_Instance;
}

void Crawler::ClearInstance()
{
    if (m_Instance != nullptr)
    {
        delete m_Instance;
        m_Instance = nullptr;
    }
}
