#include "pch.h"
#include "framework.h"
#include "OnvifTool.h"
#include "USRError.h"
#include "ThirdDeviceTestTool.h"
#include "BaseLogger.h"
#include "UnsOutputDebug.h"
#include "UnsSerializationTool.h"
#include "onvifsdk/UnsOnvifSdk.h"

OnvifTool::OnvifTool(void)
{
    m_nPtzCtrlType = CTRL_ONVIF;
}

OnvifTool::~OnvifTool(void)
{
}

int OnvifTool::OpenPtz(int ptzCtrlType, const char* dvsIP, int port, int addr485, const char* user, const char* pwd)
{
    _user = user;
    _pwd = pwd;
    OnvifGetPtzUri(dvsIP, 0, user, pwd, _ptzUri, _profileToken);
    LogFileDebug("ptz.log", "connect %s:%d success\n", dvsIP, port);
    return USR_SUCCESS;
}
void OnvifTool::ClosePtz()
{
    //sdks_dev_close_ptz(m_nSnHandle);

    //sdks_dev_conn_close(m_nSnHandle);
    LogFileDebug("ptz.log", "disconnect\n");
}

int OnvifTool::PtzStop()
{
    OnvifPtzStop(_ptzUri.c_str(), _user.c_str(), _pwd.c_str(), _profileToken.c_str());
    return USR_ERR_SYS_NOT_SUPPORT;
}

int OnvifTool::FocusNear()
{
    return USR_ERR_SYS_NOT_SUPPORT;
}
int OnvifTool::FocusFar()
{
    return USR_ERR_SYS_NOT_SUPPORT;
}
int OnvifTool::FocusAuto()
{
    return USR_ERR_SYS_NOT_SUPPORT;
}

int OnvifTool::ZoomIn()
{
    OnvifPtzContinuousMove(_ptzUri.c_str(), _user.c_str(), _pwd.c_str(), _profileToken.c_str(), 0, 0, 1);
    return USR_SUCCESS;
}
int OnvifTool::ZoomOut()
{
    OnvifPtzContinuousMove(_ptzUri.c_str(), _user.c_str(), _pwd.c_str(), _profileToken.c_str(), 0, 0, -1);
    return USR_SUCCESS;
}

int OnvifTool::PtzTurnLeft()
{
    //return PtzGotoPreset(101);
    return OnvifPtzContinuousMove(_ptzUri.c_str(), _user.c_str(), _pwd.c_str(), _profileToken.c_str(), -1, 0, 0);
}
int OnvifTool::PtzTurnRight()
{
    OnvifPtzContinuousMove(_ptzUri.c_str(), _user.c_str(), _pwd.c_str(), _profileToken.c_str(), 1, 0, 0);
    return USR_ERR_SYS_NOT_SUPPORT;
}
int OnvifTool::PtzTurnUp()
{
    OnvifPtzContinuousMove(_ptzUri.c_str(), _user.c_str(), _pwd.c_str(), _profileToken.c_str(), 0, 1, 0);
    return USR_ERR_SYS_NOT_SUPPORT;
}
int OnvifTool::PtzTurnDown()
{
    OnvifPtzContinuousMove(_ptzUri.c_str(), _user.c_str(), _pwd.c_str(), _profileToken.c_str(), 0, -1, 0);
    return USR_ERR_SYS_NOT_SUPPORT;
}
int OnvifTool::PtzReset()
{
    //sdks_dev_ptz_postion(m_nSnHandle, 1, PTZ_SET_PTZ_POSTION, 4, 0, 0, 100);
    //FocusAuto();
    return USR_SUCCESS;
}

int OnvifTool::SetPtzPos(int horizontal, int vertical, int zoom)
{
    return USR_ERR_SYS_NOT_SUPPORT;;
}
int OnvifTool::GetPtzPos(int& horizontal, int& vertical, int& zoom)
{
    return USR_ERR_SYS_NOT_SUPPORT;
}

int OnvifTool::PtzRunBrush()
{
    return USR_ERR_SYS_NOT_SUPPORT;
}
int OnvifTool::PtzStopBrush()
{
    return USR_ERR_SYS_NOT_SUPPORT;
}
int OnvifTool::PtzOpenLight()
{
    return USR_ERR_SYS_NOT_SUPPORT;
}
int OnvifTool::PtzCloseLight()
{
    return USR_ERR_SYS_NOT_SUPPORT;
}

int OnvifTool::PtzGotoPreset(unsigned int presetID)
{
    char presetToken[128] = {0};
    sprintf(presetToken, "%d", presetID);
    return OnvifPtzGotoPreset(_ptzUri.c_str(), _user.c_str(), _pwd.c_str(), _profileToken.c_str(), presetToken);
}

int OnvifTool::GetThermalTemperature(float& thermal)
{
    return USR_ERR_SYS_NOT_SUPPORT;
}
