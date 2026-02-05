#include "pch.h"
#include "framework.h"
#include "ThirdDeviceTestTool.h"
#include "USRError.h"
#include "onvifsdk/UnsOnvifSdk.h"
#include "src/ThirdDevicePtz.h"
#include "BaseLogger.h"
#include "UnsOutputDebug.h"

char ch = BaseLogger::SetEnableConsole(true);

int TDTT_SetDateAndTime(const char* dvsIP, const char* user, const char* pwd, unsigned int seconds)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    SetSystemDateAndTime(dvsIP, user, pwd, seconds);
    return USR_SUCCESS;
}

unsigned int TDTT_Open(int ptzCtrlType, const char* dvsIP, int port, int addr485, const char* user, const char* pwd)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    ThirdDevicePtz* pThirdDevicePtz = new ThirdDevicePtz();
    int nRet = pThirdDevicePtz->OpenPtz(ptzCtrlType, dvsIP, port, addr485, user, pwd);
    if (USR_SUCCESS != nRet)
    {
        delete pThirdDevicePtz;
        return 0;
    }
    return (uint)pThirdDevicePtz;
}

#define GetThirdDevicePtz_NO_RETURN(handle) \
    if (0 == handle) \
        return ; \
    ThirdDevicePtz* g_ThirdDevicePtz = (ThirdDevicePtz*)handle

#define GetThirdDevicePtz_RETURN(handle) \
    if (0 == handle) \
        return USR_ERR_SYS_NULL_POINTER; \
    ThirdDevicePtz* g_ThirdDevicePtz = (ThirdDevicePtz*)handle

void TDTT_Close(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_NO_RETURN(handle);
    g_ThirdDevicePtz->ClosePtz();
}

int TDTT_SetMessageFrequency(unsigned int handle, int msec)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    g_ThirdDevicePtz->SetMessageFrequency(msec);
    return USR_SUCCESS;
}

int TDTT_PtzStop(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->PtzStop();
}

int TDTT_FocusNear(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->FocusNear();
}
int TDTT_FocusFar(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->FocusFar();
}
int TDTT_FocusAuto(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->FocusAuto();
}

int TDTT_ZoomIn(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->ZoomIn();
}
int TDTT_ZoomOut(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->ZoomOut();
}

int TDTT_SetPtzPosCallback(unsigned int handle, funcCallbackPtzPos func, ulong dwUser)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->SetPtzPosCallback(func, dwUser);
}
int TDTT_PtzTurnLeft(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->PtzTurnLeft();
}
int TDTT_PtzTurnRight(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->PtzTurnRight();
}
int TDTT_PtzTurnUp(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->PtzTurnUp();
}
int TDTT_PtzTurnDown(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->PtzTurnDown();
}
int TDTT_PtzReset(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->PtzReset();
}
int TDTT_SetPtz(unsigned int handle, int horizontal, int vertical, int zoom)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->SetPtzPos(horizontal, vertical, zoom);
}
int TDTT_PtzRunBrush(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->PtzRunBrush();
}
int TDTT_PtzStopBrush(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->PtzStopBrush();
}
int TDTT_PtzOpenLight(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->PtzOpenLight();
}
int TDTT_PtzCloseLight(unsigned int handle)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->PtzCloseLight();
}

int TDTT_PtzGotoPreset(unsigned int handle, unsigned int presetID)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->PtzGotoPreset(presetID);
}

int TDTT_SetThermalTemperatureCallback(unsigned int handle, funcCallbackThermalTemperature func, unsigned long dwUser)
{
    unsOutputDebug("%s %d %s\n", __FILE__, __LINE__, __FUNCTION__);
    GetThirdDevicePtz_RETURN(handle);
    return g_ThirdDevicePtz->SetThermalTemperatureCallback(func, dwUser);
}

