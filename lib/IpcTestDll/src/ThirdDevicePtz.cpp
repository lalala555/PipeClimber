#include "pch.h"
#include "framework.h"
#include "ThirdDevicePtz.h"
#include "USRError.h"
#include "RS485Tool.h"
#include "SunellTool.h"
#include "BaseLogger.h"
#include "TcUnsTime.h"
#include "OnvifTool.h"

ThirdDevicePtz::ThirdDevicePtz(void)
    : TcUnsThread("RoadbaseS2ESession")
    , m_pThirdDeviceTool(NULL)
{
    TcUnsThread::SetRunInterval(1000);
    ResetCallback();
}

ThirdDevicePtz::~ThirdDevicePtz(void)
{
    if (NULL != m_pThirdDeviceTool)
    {
        m_pThirdDeviceTool->ClosePtz();
        delete m_pThirdDeviceTool;
    }
}

void ThirdDevicePtz::ResetCallback()
{
    m_funcCallbackPtzPos = NULL;
    m_dwUserCallbackPtzPos = 0;
    m_funcCallbackThermalTemperature = NULL;
    m_dwUserCallbackThermalTemperature = 0;
}

int ThirdDevicePtz::OpenPtz(int ptzCtrlType, const char* dvsIP, int port, int addr485, const char* user, const char* pwd)
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL != m_pThirdDeviceTool)
    {
        m_pThirdDeviceTool->ClosePtz();
        ResetCallback();
        if (ptzCtrlType != m_pThirdDeviceTool->GetPtzCtrlType())
        {
            delete m_pThirdDeviceTool;
            m_pThirdDeviceTool = NULL;
        }
    }
    if (NULL == m_pThirdDeviceTool)
    {
        if (PTZ_CTRL_485 == ptzCtrlType)
            m_pThirdDeviceTool = new RS485Tool();
        else if (CTRL_SUNELL == ptzCtrlType)
            m_pThirdDeviceTool = new SunellTool();
        else if (CTRL_ONVIF == ptzCtrlType)
            m_pThirdDeviceTool = new OnvifTool();
        else
            return USR_ERR_SYS_BAD_PARAM;
    }
    int nRet = m_pThirdDeviceTool->OpenPtz(ptzCtrlType, dvsIP, port, addr485, user, pwd);
    if ( USR_SUCCESS != nRet)
        return nRet;

    LogFileDebug("ptz.log", "%s Connect %s:%d success\n", __FUNCTION__, dvsIP, port);
    TcUnsThread::Start();
    return USR_SUCCESS;
}
void ThirdDevicePtz::ClosePtz()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return;
    TcUnsThread::Stop();
    m_pThirdDeviceTool->ClosePtz();
    ResetCallback();
    LogFileDebug("ptz.log", "%s Disonnect\n", __FUNCTION__);
}

void ThirdDevicePtz::SetMessageFrequency(int msec)
{
    TcUnsThread::SetRunInterval(msec);
}

int ThirdDevicePtz::PtzStop()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->PtzStop();
}

int ThirdDevicePtz::FocusNear()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->FocusNear();
}
int ThirdDevicePtz::FocusFar()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->FocusFar();
}
int ThirdDevicePtz::FocusAuto()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->FocusAuto();
}

int ThirdDevicePtz::ZoomIn()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->ZoomIn();
}
int ThirdDevicePtz::ZoomOut()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->ZoomOut();
}

int ThirdDevicePtz::SetPtzPosCallback(funcCallbackPtzPos func, ulong dwUser)
{
    LogFileDebug("ptz.log", "ThirdDevicePtz %s cbFunc:%p dwUser:%u\n", __FUNCTION__, func, dwUser);
    m_funcCallbackPtzPos = func;
    m_dwUserCallbackPtzPos = dwUser;
    return USR_SUCCESS;
}
int ThirdDevicePtz::SetPtzPos(int horizontal, int vertical, int zoom)
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->SetPtzPos(horizontal, vertical, zoom);
}
int ThirdDevicePtz::PtzTurnLeft()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->PtzTurnLeft();
}
int ThirdDevicePtz::PtzTurnRight()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->PtzTurnRight();
}
int ThirdDevicePtz::PtzTurnUp()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->PtzTurnUp();
}
int ThirdDevicePtz::PtzTurnDown()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->PtzTurnDown();
}
int ThirdDevicePtz::PtzReset()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->PtzReset();
}

int ThirdDevicePtz::PtzRunBrush()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->PtzRunBrush();
}
int ThirdDevicePtz::PtzStopBrush()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->PtzStopBrush();
}
int ThirdDevicePtz::PtzOpenLight()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->PtzOpenLight();
}
int ThirdDevicePtz::PtzCloseLight()
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->PtzCloseLight();
}

int ThirdDevicePtz::PtzGotoPreset(unsigned int presetID)
{
    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pThirdDeviceTool)
        return USR_ERR_DVS_NOT_READY;
    return m_pThirdDeviceTool->PtzGotoPreset(presetID);
}

int ThirdDevicePtz::SetThermalTemperatureCallback(funcCallbackThermalTemperature func, unsigned long dwUser)
{
    m_funcCallbackThermalTemperature = func;
    m_dwUserCallbackThermalTemperature = dwUser;
    return USR_SUCCESS;
}

bool ThirdDevicePtz::BeforeThreadStart()
{
    LogFileDebug("ptz.log", "ThirdDevicePtz Thread start...\n");
    return TcUnsThread::BeforeThreadStart();
}
bool ThirdDevicePtz::AfterThreadStop()
{
    LogFileDebug("ptz.log", "ThirdDevicePtz Thread stop\n");
    return TcUnsThread::AfterThreadStop();
}
int ThirdDevicePtz::Thread()
{
    GetPtzPos();

    GetThermalTemperature();

    return USR_SUCCESS;
}

void ThirdDevicePtz::GetPtzPos()
{
    if (NULL == m_funcCallbackPtzPos)
        return;

    int nHorizontal = 0; // TcUnsTime::GetSeconds() % 360;
    int nVertical = 0;// TcUnsTime::GetSeconds() % 90;
    int nZoom = 0;
    int nRet = m_pThirdDeviceTool->GetPtzPos(nHorizontal, nVertical, nZoom);
    if (USR_SUCCESS != nRet)
    {
        return;
        INT64 nMsec = TcUnsTime::GetMilliseconds();
        nHorizontal = nMsec % 360;
        nVertical = nMsec % 90;
        nZoom = nMsec % 30;
    }

    LogFileDebug("ptz.log", "%s Horizontal:%d Vertical:%d zoom:%d\n", __FUNCTION__, nHorizontal, nVertical, nZoom);
    m_funcCallbackPtzPos(nHorizontal, nVertical, nZoom, m_dwUserCallbackPtzPos);
}
void ThirdDevicePtz::GetThermalTemperature()
{
    if (NULL == m_funcCallbackThermalTemperature)
        return;

    float thermal = 0.0;
    int nThermal = 0;
    int nRet = m_pThirdDeviceTool->GetThermalTemperature(thermal);
    if (USR_SUCCESS != nRet)
    {
        return;
        INT64 nMsec = TcUnsTime::GetMilliseconds();
        nThermal = nMsec % 100;
    }
    else
        nThermal = (int)(thermal);

    LogFileDebug("ptz.log", "%s Thermal:%d\n", __FUNCTION__, nThermal);
    m_funcCallbackThermalTemperature(nThermal, m_dwUserCallbackThermalTemperature);
}
