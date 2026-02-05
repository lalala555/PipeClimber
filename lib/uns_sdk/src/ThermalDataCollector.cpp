#include "ThermalDataCollector.h"
#include "USRError.h"
#include <memory.h>
#include "TcUnsTime.h"
//#include "hydf/NvdcDll.h"
#include <stdio.h>
#include "TsUnsCommand.h"

//using namespace NVDC_FUC;

ThermalDataCollector::ThermalDataCollector(void)
    : TcUnsThread("ThermalDataCollector")
    , m_bConnectFlag(false)
{
    memset(m_szRobotID, 0, ROBOT_ID_LEN);
    memset(&m_IPCameraInfo, 0, sizeof(TsIPCameraInfo));
}

ThermalDataCollector::~ThermalDataCollector(void)
{
}

void ThermalDataCollector::SetRobotID(const char* robotID)
{
    if (NULL == robotID)
        return ;

    strcpy(m_szRobotID, robotID);
}
const char* ThermalDataCollector::GetRobotID()const
{
    return m_szRobotID;
}

void ThermalDataCollector::SetMsgQueueHandle(HANDLE msgQueue)
{
    m_hMsgQueue = msgQueue;
}

void ThermalDataCollector::SetIPCameraInfo(const TsIPCameraInfo& ipcameraInfo)
{
    memcpy(&m_IPCameraInfo, &ipcameraInfo, sizeof(TsIPCameraInfo));
}

bool ThermalDataCollector::BeforeThreadStart()
{
    //ST_InetAddr* pstAddr = &m_stDvsInfo.stInetAddr;;
    //strcpy(pstAddr->szHostIP, m_IPCameraInfo.sIP);
    //pstAddr->nPORT = m_IPCameraInfo.uPort;
    //pstAddr->nIPProtoVer = IPPROTO_V4;

    //strcpy(m_stDvsInfo.szUserID, m_IPCameraInfo.sUser);
    //strcpy(m_stDvsInfo.szPassword, m_IPCameraInfo.sPwd);
    //m_stDvsInfo.nDeviceType = IPCAMERA;

    ////配置热成像数据只需要设置一次的参数
    //strcpy(m_RobotThermal.sRobotID, m_szRobotID);
    //m_RobotThermal.uChannelID = m_IPCameraInfo.uChannelID;

    //memset(&m_stPoint, 0, sizeof(ST_ThermalPoint));
    //memset(&m_stTemperature, 0, sizeof(ST_ThermalTemperature));

    char szThreadName[64] = {0};
    sprintf(szThreadName, "%s/%d_thermal", m_szRobotID, m_IPCameraInfo.uChannelID);
    TcUnsThread::SetThreadName(szThreadName);
    return true;
}
bool ThermalDataCollector::AfterThreadStop()
{
    m_bConnectFlag = false;
    return true;
}

int ThermalDataCollector::Thread()
{
// 	if (!m_bConnectFlag)
// 	{
// 		int nRet = ConnectIPC();
// 		if (USR_SUCCESS != nRet)
// 		{
// 			TcUnsTime::Wait(1000);
// 			printf("%s [%p] connect Failed, nRet=%d.\n", GetThreadName(), this, nRet);
// 			return USR_SUCCESS;
// 		}
// 		m_bConnectFlag = true;
// 		printf("%s [%p] connect Success.\n", GetThreadName(), this);
// 	}

// 	else
// 	{
// 		//华源大方热成像获取全屏最高温，区域ID为0
// 		int nRet = Remote_Thermal2_GetAreaTemperature(m_nDvsHandle, 0, &m_stPoint, &m_stTemperature);
// 		if ( USR_SUCCESS != nRet )

// 		{

// 			DisconnectIPC();

// 			m_bConnectFlag = false;

// 			printf("%s/%d GetAreaTemperature, nRet=%d\n", m_szRobotID, m_IPCameraInfo.uChannelID, nRet);
// 		}
//
// 		m_RobotThermal.nX = m_stPoint.nX;
// 		m_RobotThermal.nY = m_stPoint.nY;
// 		m_RobotThermal.fHighTemperature = m_stTemperature.fHighTemperature;
//
// 		TsRobotThermalNotification* pNotification = (TsRobotThermalNotification*)m_NotificationMsg.szBuff;
// 		InitRobotThermalNotification(*pNotification, m_RobotThermal);
//
// 		m_NotificationMsg.nCommandID = pNotification->tsHead.nCommandID;
// 		m_NotificationMsg.nMsgLen = sizeof(TsRobotThermalNotification);
//
// 		TcMsgQueue* pMsgQueue = (TcMsgQueue*)m_hMsgQueue;
// 		pMsgQueue->pushData(&m_NotificationMsg);
//
// 		printf("%s/%d GetAreaTemperature X=%d, Y=%d, high=%f, low=%f\n",
// 				m_szRobotID, m_IPCameraInfo.uChannelID, m_stPoint.nX, m_stPoint.nY, m_stTemperature.fHighTemperature, m_stTemperature.fLowTemperature);
// 		TcUnsTime::Wait(2000);
// 	}

    return USR_SUCCESS;
}

int ThermalDataCollector::ConnectIPC()
{
    /*int nRet = Remote_Nvd_Init(&m_nDvsHandle, &m_stDvsInfo, TCP);
    if ( SN_SUCCESS != nRet)
    {
    	return USR_ERR_SYS_NOT_READY;
    }

    nRet = Remote_Thermal2_Open(m_nDvsHandle);
    if (nRet != SN_SUCCESS)
    {
    	Remote_Nvd_UnInit(m_nDvsHandle);
    	return USR_ERR_SYS_NOT_READY;
    }*/

    return USR_SUCCESS;
}

int ThermalDataCollector::DisconnectIPC()
{
    //Remote_Thermal2_Close(m_nDvsHandle);
    //Remote_Nvd_UnInit(m_nDvsHandle);
    return USR_SUCCESS;
}