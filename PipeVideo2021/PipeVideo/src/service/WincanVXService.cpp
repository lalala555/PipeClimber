#include "WincanVXService.h"
#include "../../../include/SrodDeviceApi.h"

WincanVXService::WincanVXService()
{
}

WincanVXService::~WincanVXService()
{
	UninitWincanVX();
}

int WincanVXService::InitWincanVX(lpWincanVXCallback p_func, void * p_user, const char * p_serial, int p_baud)
{
	return SROD_Device_InitWincanVX(p_func, p_user, p_serial, p_baud);
}

void WincanVXService::UninitWincanVX()
{
	SROD_Device_UnInitWincanVX();
}

void WincanVXService::WincanVXStatus(void * p_inParam, int p_inLen)
{
	SROD_Device_WincanVXStatus(p_inParam, p_inLen);
}
