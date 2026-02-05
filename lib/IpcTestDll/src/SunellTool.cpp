#include "pch.h"
#include "framework.h"
#include "SunellTool.h"
#include "USRError.h"
#include "ThirdDeviceTestTool.h"
#include "BaseLogger.h"
#include "UnsOutputDebug.h"
#include "UnsSerializationTool.h"
#include "sunell/include/sdks.h"
#include "cJSON.h"

SunellTool::SunellTool(void)
    : m_bOpen(false)
{
    m_nPtzCtrlType = CTRL_SUNELL;
    sdks_dev_init(NULL);
}

SunellTool::~SunellTool(void)
{
    sdks_dev_quit();
}

int SunellTool::OpenPtz(int ptzCtrlType, const char* dvsIP, int port, int addr485, const char* user, const char* pwd)
{
    if (m_bOpen)
        return USR_SUCCESS;

    m_nSnHandle = sdks_dev_conn(dvsIP, port, user, pwd, NULL, 0);
    if (0 >= m_nSnHandle)
    {
        LogFileDebug("ptz.log", "connect %s:%d failed.\n", dvsIP, port);
        return -1;
    }

    int nRet = sdks_dev_open_ptz(m_nSnHandle);
    if ( USR_SUCCESS != nRet)
        return nRet;

    LogFileDebug("ptz.log", "connect %s:%d success\n", dvsIP, port);
    m_bOpen = true;
    return USR_SUCCESS;
}
void SunellTool::ClosePtz()
{
    if (!m_bOpen)
        return;

    sdks_dev_close_ptz(m_nSnHandle);

    sdks_dev_conn_close(m_nSnHandle);
    m_bOpen = false;
    LogFileDebug("ptz.log", "disconnect\n");
}

int SunellTool::PtzStop()
{
    return sdks_dev_ptz_stop(m_nSnHandle, 1);
}

int SunellTool::FocusNear()
{
    return sdks_dev_ptz_focus(m_nSnHandle, 1, PTZ_FOCUS_NEAR);
}
int SunellTool::FocusFar()
{
    return sdks_dev_ptz_focus(m_nSnHandle, 1, PTZ_FOCUS_FAR);
}
int SunellTool::FocusAuto()
{
    return sdks_dev_ptz_focus(m_nSnHandle, 1, PTZ_AUTO_FOCUS);
}

int SunellTool::ZoomIn()
{
    return sdks_dev_ptz_zoom(m_nSnHandle, 1, PTZ_ZOOM_IN, 32);
}
int SunellTool::ZoomOut()
{
    return sdks_dev_ptz_zoom(m_nSnHandle, 1, PTZ_ZOOM_OUT, 32);
}

int SunellTool::PtzTurnLeft()
{
    return sdks_dev_ptz_rotate(m_nSnHandle, 1, PTZ_LEFT, 32);
}
int SunellTool::PtzTurnRight()
{
    return sdks_dev_ptz_rotate(m_nSnHandle, 1, PTZ_RIGHT, 32);
}
int SunellTool::PtzTurnUp()
{
    return sdks_dev_ptz_rotate(m_nSnHandle, 1, PTZ_UP, 32);
}
int SunellTool::PtzTurnDown()
{
    return sdks_dev_ptz_rotate(m_nSnHandle, 1, PTZ_DOWN, 32);
}
int SunellTool::PtzReset()
{
    sdks_dev_ptz_postion(m_nSnHandle, 1, PTZ_SET_PTZ_POSTION, 4, 0, 0, 100);
    FocusAuto();
    return USR_SUCCESS;
}

int SunellTool::SetPtzPos(int horizontal, int vertical, int zoom)
{
    sdks_dev_ptz_postion(m_nSnHandle, 1, PTZ_SET_PTZ_POSTION, 4, horizontal, vertical, zoom);
    return USR_SUCCESS;
}
int SunellTool::GetPtzPos(int& horizontal, int& vertical, int& zoom)
{
    char* pszResult = NULL;
    int nRet = sdks_dev_get_ptz_postion(m_nSnHandle, 1, &pszResult);
    if (0 != nRet)
    {
        LogFileDebug("ptz.log", "%s, ret:%d\n", __FUNCTION__, nRet);
        return nRet;
    }
    unsOutputDebug("%s %d %s\n", __FUNCTION__, __LINE__, pszResult);
    cJSON* pRootNode = cJSON_Parse(pszResult);
    cJSON* pPanNode = cJSON_GetObjectItem(pRootNode, "pan");
    if (NULL == pPanNode)
        return USR_ERR_SYS_NOT_FOUND;
    cJSON* pTiltNode = cJSON_GetObjectItem(pRootNode, "tilt");
    if (NULL == pTiltNode)
        return USR_ERR_SYS_NOT_FOUND;
    cJSON* pZoomNode = cJSON_GetObjectItem(pRootNode, "zoom");
    if (NULL == pZoomNode)
        return USR_ERR_SYS_NOT_FOUND;

    horizontal = atoi(pPanNode->valuestring);
    vertical = atoi(pTiltNode->valuestring);
    zoom = atoi(pZoomNode->valuestring);
    sdks_free_result(pszResult);
    return USR_SUCCESS;
}

int SunellTool::PtzRunBrush()
{
    return sdks_dev_ptz_brush(m_nSnHandle, 1, PTZ_RUN_BRUSH, 0, 0);
}
int SunellTool::PtzStopBrush()
{
    return sdks_dev_ptz_brush(m_nSnHandle, 1, PTZ_STOP_BRUSH, 0, 0);
}
int SunellTool::PtzOpenLight()
{
    return sdks_dev_ptz_light(m_nSnHandle, 1, PTZ_OPEN_LIGHT);
}
int SunellTool::PtzCloseLight()
{
    return sdks_dev_ptz_light(m_nSnHandle, 1, PTZ_CLOSE_LIGHT);
}

int SunellTool::PtzGotoPreset(unsigned int presetID)
{
    return -1;// sdks_dev_ptz_preset();
}

int SunellTool::GetThermalTemperature(float& thermal)
{
    const char* pszParam = "{\"chn_id\":0, \"area_oper_type\" : 1}";
    char* pszResult = NULL;
    int nRet = sdks_get_thermal_area_feature_temperature(m_nSnHandle, (char*)pszParam, &pszResult);
    if (0 != nRet)
    {
        LogFileDebug("ptz.log", "%s, ret:%d\n", __FUNCTION__, nRet);
        return nRet;
    }
    unsOutputDebug("%s %d %s\n", __FUNCTION__, __LINE__, pszResult);

    bool bFind = false;
    cJSON* parrResultNode = cJSON_Parse(pszResult);
    int nSize = cJSON_GetArraySize(parrResultNode);
    for (int i = 0; i < nSize; ++i)
    {
        cJSON* pItemNode = cJSON_GetArrayItem(parrResultNode, i);
        cJSON* pAreaIdNode = cJSON_GetObjectItem(pItemNode, "area_id");
        if (NULL == pAreaIdNode)
            continue;
        if (0 != pAreaIdNode->valueint)
            continue;

        cJSON* pMaxTemperatureNode = cJSON_GetObjectItem(pItemNode, "area_max_temperature");
        if (NULL == pMaxTemperatureNode)
            continue;

        bFind = true;
        thermal = pMaxTemperatureNode->valuedouble;
        break;
    }
    sdks_free_result(pszResult);

    if (!bFind)
        return -1;
    return 0;
}
