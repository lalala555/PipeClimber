#pragma once
#include "SrodCallback.h"

class WincanVXService
{

public:
	WincanVXService();
	~WincanVXService();

	int InitWincanVX(lpWincanVXCallback p_func, void * p_user, const char * p_serial, int p_baud);
	void UninitWincanVX();
	void WincanVXStatus(void* p_inParam, int p_inLen);
};