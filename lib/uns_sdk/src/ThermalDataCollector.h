#ifndef _THERMAL_DATA_COLLECTOR_H_
#define _THERMAL_DATA_COLLECTOR_H_

#include "TcUnsThread.h"
#include "UsrDomain.h"
#include "hydf/SN_Struct.h"
#include "TsMessage.h"

class ThermalDataCollector : public TcUnsThread
{
public:
    ThermalDataCollector(void);
    ~ThermalDataCollector(void);

    void SetRobotID(const char* robotID);
    const char* GetRobotID()const;

    void SetMsgQueueHandle(HANDLE msgQueue);
    void SetIPCameraInfo(const TsIPCameraInfo& ipcameraInfo);

private:
    bool BeforeThreadStart();
    bool AfterThreadStop();

    int Thread();

    int ConnectIPC();
    int DisconnectIPC();

private:
    ThermalDataCollector(const ThermalDataCollector&);
    ThermalDataCollector& operator=(const ThermalDataCollector&);

private:
    char							m_szRobotID[ROBOT_ID_LEN];	//机器人ID
    TsIPCameraInfo					m_IPCameraInfo;				//热成像设备信息

    long							m_nDvsHandle;		//华源大方设备登录句柄
    NVDC_STRUCT::ST_DeviceInfo		m_stDvsInfo;		//华源大方设备信息

    bool							m_bConnectFlag;		//连接标识

    NVDC_STRUCT::ST_ThermalPoint		m_stPoint;			//最高温度所在的点坐标
    NVDC_STRUCT::ST_ThermalTemperature	m_stTemperature;	//最高温度值

    HANDLE							m_hMsgQueue;			//消息队列句柄

    TsRobotThermal					m_RobotThermal;
    TsMessage						m_NotificationMsg;		//热成像温度上报消息
};

#endif //_THERMAL_DATA_COLLECTOR_H_