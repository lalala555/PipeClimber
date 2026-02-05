#include "TcClientMsgHandler.h"
#include "USRError.h"
#include "TsUnsCommand.h"
#include <string.h>
#include "CommandConst.h"
#include "UnsOutputDebug.h"
#include "TcUnsTime.h"
#include <stdio.h>
#include "UnsVersionTool.h"
#include "UnsSerializationTool.h"

TcClientMsgHandler::TcClientMsgHandler(void)
    : TcUnsThread("TcClientMsgHandler")
    , m_nTimeOut(5000)
    , m_funcCallbackHandleMessage(NULL)
    , m_userHandleMessage(0)
    , m_nHeartbeatCount(0)
{
    memset(m_szMsgBuff, 0, MAX_ROBOT_MSG_LEN * 6);
}

TcClientMsgHandler::~TcClientMsgHandler(void)
{
}

void TcClientMsgHandler::SetTimeout(int timeout)
{
    m_nTimeOut = timeout;
}

void TcClientMsgHandler::SetSocket(const TcUnsSocket& unsSocket)
{
    m_Socket = unsSocket;
    m_Socket.SetSendBuffSize(FILE_BUFF_SIZE);
    m_CmdProxy.SetSocket(&m_Socket);
}

void TcClientMsgHandler::SetCallbackHandleMessage(funcCallbackHandleMessage cbFunc, unsigned long dwUser)
{
    m_funcCallbackHandleMessage = cbFunc;
    m_userHandleMessage = dwUser;
}

bool TcClientMsgHandler::BeforeThreadStart()
{
    m_nHeartbeatCount = 0;
    return TcUnsThread::BeforeThreadStart();
}

bool TcClientMsgHandler::AfterThreadStop()
{
    m_Socket.Close();
    return TcUnsThread::AfterThreadStop();
}

int TcClientMsgHandler::Thread()
{
    int nRet = m_CmdProxy.RecvCommand(m_szMsgBuff, MAX_ROBOT_MSG_LEN * 6, m_nTimeOut);
    if (USR_SUCCESS != nRet)
    {
        if (USR_ERR_NETWORKIO_RECV_TIMEOUT == nRet)
        {
            //每次阻塞接收20ms,约20秒没有收到数据，则认为连接失效
            unsigned short nUpperLimit = 20000 / m_nTimeOut + 1;
            if (m_nHeartbeatCount++ < nUpperLimit)
                return USR_SUCCESS;
        }

        m_Socket.Close();
        return nRet;
    }
    m_nHeartbeatCount = 0;

    HandleCmd();

    return USR_SUCCESS;
}

int TcClientMsgHandler::HandleCmd()
{
    TsCommandHead* pCmdHead = (TsCommandHead*)m_szMsgBuff;
    int nRet = -1;
    char szDataTime[32] = {0};
    uint cmdID = pCmdHead->nCommandID;
    switch (pCmdHead->nCommandID)
    {
        case CST_CMD_ROBOT_STATUS:
        {
            TsRobotStatusNotification* notification = (TsRobotStatusNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsRobotStatus, sizeof(notification->tsRobotStatus));
            //unsOutputDebug("%s recvMsg:0x%04x %s %s\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsRobotStatus.robotID);
        }
        break;
        case CST_CMD_ROBOT_READY:
        {
            TsRobotReadyNotification* notification = (TsRobotReadyNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsRobotInfo, sizeof(notification->tsRobotInfo));
            //unsOutputDebug("%s recvMsg:0x%04x %s %s\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsRobotInfo.sRobotID);
        }
        break;
        case CST_CMD_ROBOT_CAR_STATUS:
        {
            TsRobotCarStatusNotification* notification = (TsRobotCarStatusNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsCarStatus, sizeof(notification->tsCarStatus));
            //unsOutputDebug("%s recvMsg:0x%04x %s %s\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsCarStatus.robotID);
        }
        break;
        case CST_CMD_ROBOT_SENSOR_INFO:
        {
            TsRobotSensorNotification* notification = (TsRobotSensorNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsCarInfo, sizeof(notification->tsCarInfo));
            //unsOutputDebug("%s recvMsg:0x%04x %s %s\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsSensorInfo.robotID);
        }
        break;
        case CST_CMD_ROBOT_BATTERY_INFO:
        {
            TsRobotBatteryNotification* notification = (TsRobotBatteryNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsBatteryInfo, sizeof(notification->tsBatteryInfo));
            //unsOutputDebug("%s recvMsg:0x%04x %s %s\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsBatteryInfo.robotID);
        }
        break;
        case CST_CMD_ROBOT_THERMAL:
        {
            TsRobotThermalNotification* notification = (TsRobotThermalNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsRobotThermal, sizeof(notification->tsRobotThermal));
            //unsOutputDebug("%s recvMsg:0x%04x %s %s\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsRobotThermal.sRobotID);
        }
        break;
        case CST_CMD_ROBOT_RUNNING_LOG:
        {
            TsRobotRunningLogNotification* notification = (TsRobotRunningLogNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsRunningLog, sizeof(notification->tsRunningLog));
            //unsOutputDebug("%s recvMsg:0x%04x %s %s\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsRunningLog.robotID);
        }
        break;
        case CST_CMD_ROBOT_ARM_STATUS:
        {
            TsRobotArmStatusNotification* notification = (TsRobotArmStatusNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsArmStatus, sizeof(notification->tsArmStatus));
            TsRobotArmAngle* pAngle = &(notification->tsArmStatus.armAngle);
            //unsOutputDebug("%s recvMsg:0x%04x %s %s{%f,%f,%f,%f,%f,%f}\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsArmStatus.sRobotID, pAngle->arm1, pAngle->arm2, pAngle->arm3, pAngle->arm4, pAngle->arm5, pAngle->arm6);
        }
        break;
        case CST_CMD_ROBOT_PTZ_STATUS:
        {
            TsRobotPtzStatusNotification* notification = (TsRobotPtzStatusNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsPtzStatus, sizeof(notification->tsPtzStatus));
            //unsOutputDebug("%s recvMsg:0x%04x %s %s\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsPtzStatus.sRobotID);
        }
        break;
        case CST_CMD_ROADBASE_STATUS:
        {
            TsRoadbaseStatusNotification* notification = (TsRoadbaseStatusNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsRoadbase, sizeof(notification->tsRoadbase));
            //unsOutputDebug("%s recvMsg:0x%04x %s roadbase[%d/%d %s]\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsRoadbase.nS2EID, notification->tsRoadbase.nRoadbaseID, notification->tsRoadbase.sName);
        }
        break;
        case CST_CMD_LEVEL_SENSOR_STATUS:
        {
            TsLevelSensorStatusNotification* notification = (TsLevelSensorStatusNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsLeverSensor, sizeof(notification->tsLeverSensor));
        }
        break;
        case CST_CMD_ROADBASE_BATTERY_STATUS:
        {
            TsRoadbaseBatteryStatusNotification* notification = (TsRoadbaseBatteryStatusNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsBattery, sizeof(notification->tsBattery));
        }
        break;
        case CST_CMD_ALARM_INFO:
        {
            TsAlarmInfoNotification* notification = (TsAlarmInfoNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsAlarmInfo, sizeof(notification->tsAlarmInfo));
            //unsOutputDebug("%s recvMsg:0x%04x %s %s\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsAlarmInfo.robotID);
        }
        break;
        case CST_CMD_TOUR_STATUS:
        {
            TsTourStatusNotification* notification = (TsTourStatusNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsTourStatus, sizeof(notification->tsTourStatus));
            //unsOutputDebug("%s recvMsg:0x%04x %s %s\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsTourStatus.sRobotID);
        }
        break;
        case CST_CMD_LIVE_MEDIA_STATUS:
        {
            TsRobotMediaStatusNotification* notification = (TsRobotMediaStatusNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsStatus, sizeof(notification->tsStatus));
            //unsOutputDebug("%s recvMsg:0x%04x %s %s\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsTourStatus.sRobotID);
        }
        break;
        case CST_CMD_RECORD_STATUS:
        {
            TsRobotRecordStatusNotification* notification = (TsRobotRecordStatusNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsStatus, sizeof(notification->tsStatus));
            //unsOutputDebug("%s recvMsg:0x%04x %s %s\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsStatus.szRobotID);
        }
        break;
        case CST_CMD_UPLOAD_TOUR_STATION:
        {
            TsTourStatusNotification* notification = (TsTourStatusNotification*)m_szMsgBuff;
            HandleMessage(pCmdHead->nCommandID, &notification->tsTourStatus, sizeof(notification->tsTourStatus));
            //unsOutputDebug("%s recvMsg:0x%04x %s %s\n", GetThreadName(), cmdID, UnsStringCmd(cmdID), notification->tsTourStatus.sRobotID);
        }
        break;
        case CST_CMD_HEARTBEAT:
            m_CmdProxy.SendSimpleResponse(CST_CMD_HEARTBEAT + 1, pCmdHead->nSeq, USR_SUCCESS);
            break;
        default:
        {
            printf("[%s] Recv unknown command, id=0x%04x\n", TcUnsTime::GetCurrentDataTime(szDataTime), pCmdHead->nCommandID);
        }
        return USR_SUCCESS;
    }
    //printf("[%s] Recv command, id=0x%04x\n", TcUnsTime::GetCurrentDataTime(szDataTime), pCmdHead->nCommandID);
    return USR_SUCCESS;
}

int TcClientMsgHandler::HandleMessage(unsigned int cmdID, void* inParam, unsigned short inParamLen, void* outParam, unsigned short outParamSize)
{
    if (NULL == m_funcCallbackHandleMessage)
        return USR_ERR_SYS_NOT_READY;

    return (*m_funcCallbackHandleMessage)(cmdID, inParam, inParamLen, outParam, outParamSize, m_userHandleMessage);
}

