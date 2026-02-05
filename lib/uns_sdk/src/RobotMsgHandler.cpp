#include "RobotMsgHandler.h"
#include "USRError.h"
#include "TsUnsCommand.h"
#include <string.h>
//#include "CommandConst.h"
#include <stdio.h>
#include "RobotRemoteConsumerMgr.h"
#include "BaseLogger.h"
#include "UnsSerializationTool.h"
#include "TcUnsTime.h"


RobotMsgHandler::RobotMsgHandler(void)
    : TcUnsThread("RobotMsgHandler")
    , m_nTimeOut(5000)
    , m_funcCallbackHandleMessage(NULL)
    , m_userHandleMessage(0)
    , m_nHeartbeatCount(0)
{
    memset(m_szMsgBuff, 0, MAX_ROBOT_MSG_LEN);
}

RobotMsgHandler::~RobotMsgHandler(void)
{
}

void RobotMsgHandler::SetTimeout(int timeout)
{
    m_nTimeOut = timeout;
}

void RobotMsgHandler::SetCallbackHandleMessage(funcCallbackHandleMessage cbFunc, unsigned long dwUser)
{
    m_funcCallbackHandleMessage = cbFunc;
    m_userHandleMessage = dwUser;
}

void RobotMsgHandler::SetSocket(const TcUnsSocket& unsSocket)
{
    m_Socket = unsSocket;
    m_CmdProxy.SetSocket(&m_Socket);
}

bool RobotMsgHandler::BeforeThreadStart()
{
    m_nHeartbeatCount = 0;
    return TcUnsThread::BeforeThreadStart();
}


bool RobotMsgHandler::AfterThreadStop()
{
    m_Socket.Close();
    return true;
}

int RobotMsgHandler::Thread()
{
    int nRet = m_CmdProxy.RecvCommand(m_szMsgBuff, MAX_ROBOT_MSG_LEN, m_nTimeOut);
    if (USR_SUCCESS != nRet)
    {
        if (USR_ERR_NETWORKIO_RECV_TIMEOUT == nRet)
        {
            //每次阻塞接收10ms,约10秒没有收到数据，则认为连接失效
            unsigned short nUpperLimit = 10000 / m_nTimeOut + 1;
            if (m_nHeartbeatCount++ < nUpperLimit)
                return USR_SUCCESS;
        }

        uns_printf("RobotMsgHandler RecvCommand failed：%d, HeartbeatCount:%d\n", nRet, m_nHeartbeatCount);
        m_Socket.Close();
        return nRet;
    }
    m_nHeartbeatCount = 0;

    HandleCmd();

    return USR_SUCCESS;
}

int RobotMsgHandler::HandleCmd()
{
    TsCommandHead* pCmdHead = (TsCommandHead*)m_szMsgBuff;
    int nErrCode = -1;
    bool bSendSimpleResp = true;
    switch (pCmdHead->nCommandID)
    {
    case CST_CMD_CTRL_ROBOT_MOTION:
        {
            TsCtrlRobotMotionCmd* pCmd = (TsCtrlRobotMotionCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsRobotMotion, sizeof(pCmd->tsRobotMotion));
        }
        break;
    case CST_CMD_SET_ROBOT_PRESSURE:
        {
            TsSetRobotPressureCmd* pCmd = (TsSetRobotPressureCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsRobotPressure, sizeof(pCmd->tsRobotPressure));
        }
        break;
    case CST_CMD_GET_ROBOT_LAMP:
        {
            TsRobotSimpleRequestCmd* pCmd = (TsRobotSimpleRequestCmd*)m_szMsgBuff;

            TsGetRobotLampResponseCmd respCmd(pCmd->tsHead.nSeq);
            respCmd.nResultCode = HandleMessage(pCmdHead->nCommandID, pCmd->sRobotID, sizeof(pCmd->sRobotID), &respCmd.tsLampStatus, sizeof(respCmd.tsLampStatus));

            m_CmdProxy.SendData((const char*)&respCmd, sizeof(respCmd), m_nTimeOut);
            bSendSimpleResp = false;
            nErrCode = respCmd.nResultCode;
        }
        break;
    case CST_CMD_SET_ROBOT_LAMP:
        {
            TsSetRobotLampCmd* pCmd = (TsSetRobotLampCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsRobotLamp, sizeof(pCmd->tsRobotLamp));
        }
        break;
    case CST_CMD_GET_AVOID_OBSTACLE:
        {
            TsRobotSimpleRequestCmd* pCmd = (TsRobotSimpleRequestCmd*)m_szMsgBuff;

            TsGetRobotAvoidObstacleResponseCmd respCmd(pCmd->tsHead.nSeq);
            respCmd.nResultCode = HandleMessage(pCmdHead->nCommandID, pCmd->sRobotID, sizeof(pCmd->sRobotID), &respCmd.tsAvoidObstacle, sizeof(respCmd.tsAvoidObstacle));

            m_CmdProxy.SendData((const char*)&respCmd, sizeof(respCmd), m_nTimeOut);
            bSendSimpleResp = false;
            nErrCode = respCmd.nResultCode;
        }
        break;
    case CST_CMD_SET_AVOID_OBSTACLE:
        {
            TsSetRobotAvoidObstacleCmd* pCmd = (TsSetRobotAvoidObstacleCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsAvoidObstacle, sizeof(pCmd->tsAvoidObstacle));
        }
        break;
    case CST_CMD_ROBOT_PARKING:
        {
            TsRobotParkingCmd* pCmd = (TsRobotParkingCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsRobotParking, sizeof(pCmd->tsRobotParking));
        }
        break;
    case CST_CMD_ROBOT_TOUR_CTRL:
        {
            TsRobotTourCtrlCmd* pCmd = (TsRobotTourCtrlCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsRobotTourCtrl, sizeof(pCmd->tsRobotTourCtrl));
        }
        break;
    case CST_CMD_ROBOT_SCRAM:
    case CST_CMD_ROBOT_CLEAR:
    case CST_CMD_ROBOT_SHUTDOWN:
    case CST_CMD_ROBOT_RESTART:
    case CST_CMD_ROBOT_BACK_HOME:
        {
            TsRobotSimpleRequestCmd* pCmd = (TsRobotSimpleRequestCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, pCmd->sRobotID, sizeof(pCmd->sRobotID));
        }
        break;
    case CST_CMD_ROBOT_CHARGE:
        {
            TsRobotChargeCmd* pCmd = (TsRobotChargeCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsChargeCtrl, sizeof(pCmd->tsChargeCtrl));
        }
        break;
    case CST_CMD_ROBOT_REVISE_LOCATION:
        {
            TsRobotLocationCmd* pCmd = (TsRobotLocationCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsLocation, sizeof(pCmd->tsLocation));
        }
        break;
    case CST_CMD_ROBOT_GOTO_LOCATION:
        {
            TsRobotLocationCmd* pCmd = (TsRobotLocationCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsLocation, sizeof(pCmd->tsLocation));
        }
        break;
    case CST_CMD_ROBOT_MANUAL_TOUR:
        {
            TsRobotManualTourCmd* pCmd = (TsRobotManualTourCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsManualTourParam, sizeof(pCmd->tsManualTourParam));
        }
        break;
    case CST_CMD_SET_ROBOT_TOUR:
        {
            TsSetRobotTourCmd* pCmd = (TsSetRobotTourCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsRobotTour, sizeof(pCmd->tsRobotTour));
        }
        break;
    case CST_CMD_GET_ROBOT_TOUR:
        {
            TsRobotSimpleRequestCmd* pCmd = (TsRobotSimpleRequestCmd*)m_szMsgBuff;
            TsGetRobotTourResponseCmd respCmd(pCmd->tsHead.nSeq);
            respCmd.nResultCode = HandleMessage(pCmdHead->nCommandID, pCmd->sRobotID, sizeof(pCmd->sRobotID), &respCmd.tsRobotTour, sizeof(respCmd.tsRobotTour));

            m_CmdProxy.SendData((const char*)&respCmd, sizeof(respCmd), m_nTimeOut);
            bSendSimpleResp = false;
            nErrCode = respCmd.nResultCode;
        }
        break;
    case CST_CMD_ROBOT_AUTO_TOUR:
        {
            TsRobotAutoTourCmd* pCmd = (TsRobotAutoTourCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsAutoTour, sizeof(pCmd->tsAutoTour));
        }
        break;
    case CST_CMD_ROBOT_PTZ_CTRL:
        {
            TsRobotPtzCtrlCmd* pCmd = (TsRobotPtzCtrlCmd*)m_szMsgBuff;
            //printf("RobotPtzCtrl:%s, %d, %d, %u\n", pCmd->tsPtzCtrl.sRobotID, pCmd->tsPtzCtrl.nPtzID, pCmd->tsPtzCtrl.nCtrlType, pCmd->tsPtzCtrl.nCtrlParam);
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsPtzCtrl, sizeof(pCmd->tsPtzCtrl));
        }
        break;
    case CST_CMD_ROBOT_ARM_CTRL:
        {
            TsRobotArmCtrlCmd* pCmd = (TsRobotArmCtrlCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsArmCtrl, sizeof(pCmd->tsArmCtrl));
        }
        break;
    case CST_CMD_ROBOT_PTZ_3DPOSITION:
        {
            TsPtzThreeDimensionalPosCmd* pCmd = (TsPtzThreeDimensionalPosCmd*)m_szMsgBuff;
            //printf("RobotPtzCtrl:%s, %d, %d, %u\n", pCmd->tsPtzCtrl.sRobotID, pCmd->tsPtzCtrl.nPtzID, pCmd->tsPtzCtrl.nCtrlType, pCmd->tsPtzCtrl.nCtrlParam);
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsPtz3DParam, sizeof(pCmd->tsPtz3DParam));
        }
        break;
    case CST_CMD_GET_ALARM_POLICY:
        {
            TsRobotSimpleRequestCmd* reqCmd = (TsRobotSimpleRequestCmd*)m_szMsgBuff;
            TsGetAlarmPolicyResponseCmd respCmd(reqCmd->tsHead.nSeq);
            respCmd.nResultCode = HandleMessage(pCmdHead->nCommandID, reqCmd->sRobotID, sizeof(reqCmd->sRobotID), &respCmd.tsAlarmPolicy, sizeof(respCmd.tsAlarmPolicy));
            nErrCode = respCmd.nResultCode;
            m_CmdProxy.SendData((const char*)&respCmd, sizeof(respCmd), m_nTimeOut);
            bSendSimpleResp = false;
        }
        break;
    case CST_CMD_SET_ALARM_POLICY:
        {
            TsSetAlarmPolicyCmd* pCmd = (TsSetAlarmPolicyCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsAlarmPolicy, sizeof(pCmd->tsAlarmPolicy));
        }
        break;
    case CST_CMD_ROADBASE_STATUS:
        {
            TsRoadbaseStatusNotification* notification = (TsRoadbaseStatusNotification*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &notification->tsRoadbase, sizeof(notification->tsRoadbase));
            LogFileDebug(ROADTBASE_PATH, "S2E:%d Roadbase{%u, %s, %u} \n", notification->tsRoadbase.nS2EID, notification->tsRoadbase.nRoadbaseID, notification->tsRoadbase.sName, notification->tsRoadbase.nStatus);

            bSendSimpleResp = false;
        }
        break;
    case CST_CMD_LEVEL_SENSOR_STATUS:
        {
            TsLevelSensorStatusNotification* notification = (TsLevelSensorStatusNotification*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &notification->tsLeverSensor, sizeof(notification->tsLeverSensor));
            bSendSimpleResp = false;
        }
        break;
    case CST_CMD_ALARM_INFO:
        {
            TsAlarmInfoNotification* notification = (TsAlarmInfoNotification*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &notification->tsAlarmInfo, sizeof(notification->tsAlarmInfo));
            bSendSimpleResp = false;
        }
        break;
    case CST_CMD_SET_TOUR_TASK:
        {
            TsSetTourTaskCmd* pCmd = (TsSetTourTaskCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, &pCmd->tsTourTask, sizeof(pCmd->tsTourTask));
        }
        break;
    case CST_CMD_GET_MEDIA_SUMMARY_INFO:
        {
            TsRobotSimpleRequestCmd* reqCmd = (TsRobotSimpleRequestCmd*)m_szMsgBuff;

            TsGetMediaSummaryInfoResponseCmd respCmd(reqCmd->tsHead.nSeq);
            respCmd.nResultCode = HandleMessage(pCmdHead->nCommandID, reqCmd->sRobotID, ROBOT_ID_LEN, &respCmd.tsSummaryInfo, sizeof(respCmd.tsSummaryInfo));
            //respCmd.nResultCode = HandleGetMediaSummaryInfo(reqCmd->sRobotID, respCmd.tsSummaryInfo);
            nErrCode = respCmd.nResultCode;
            m_CmdProxy.SendData((const char*)&respCmd, sizeof(respCmd), m_nTimeOut);
            bSendSimpleResp = false;
        }
        break;
    case CST_CMD_GET_VERSION:
        {
            TsRobotSimpleRequestCmd* reqCmd = (TsRobotSimpleRequestCmd*)m_szMsgBuff;

            TsGetVersionResponseCmd respCmd(reqCmd->tsHead.nSeq);
            respCmd.nResultCode = HandleMessage(pCmdHead->nCommandID, reqCmd->sRobotID, ROBOT_ID_LEN, respCmd.szVersion, MAX_VERSION_LEN);
            nErrCode = respCmd.nResultCode;
            m_CmdProxy.SendData((const char*)&respCmd, sizeof(respCmd), m_nTimeOut);
            bSendSimpleResp = false;
        }
        break;
    case CST_CMD_SET_ROBOT_NAME:
        {
            TsSetRobotNameCmd* reqCmd = (TsSetRobotNameCmd*)m_szMsgBuff;
            nErrCode = HandleMessage(pCmdHead->nCommandID, reqCmd->sName, DEV_NAME_LEN, NULL, 0);
            bSendSimpleResp = true;
        }
        break;
    case CST_CMD_START_TALKBACK:
        {
            TsStartTalkbackCmd* reqCmd = (TsStartTalkbackCmd*)m_szMsgBuff;
            nErrCode = RobotRemoteConsumerMgr::GetInstance()->StartTalkback(reqCmd->tsMediaSourceID.nChannelID);
            bSendSimpleResp = true;
        }
        break;
    case CST_CMD_STOP_TALKBACK:
        {
            TsStopTalkbackCmd* reqCmd = (TsStopTalkbackCmd*)m_szMsgBuff;
            nErrCode = RobotRemoteConsumerMgr::GetInstance()->StopTalkback(reqCmd->tsMediaSourceID.nChannelID);
            bSendSimpleResp = true;
        }
        break;
    case CST_CMD_SUBSCRIBE_RT_TOUR_STATION:
        {
            nErrCode = HandleMessage(pCmdHead->nCommandID, NULL, 0, NULL, 0);
            bSendSimpleResp = true;
        }
        break;
    case CST_CMD_UNSUBSCRIBE_RT_TOUR_STATION:
        {
            nErrCode = HandleMessage(pCmdHead->nCommandID, NULL, 0, NULL, 0);
            bSendSimpleResp = true;
        }
        break;
    case CST_CMD_GET_TOUR_STATUS:
        {
            TsRobotSimpleRequestCmd* reqCmd = (TsRobotSimpleRequestCmd*)m_szMsgBuff;

            TsGetTourStatusResponseCmd respCmd(reqCmd->tsHead.nSeq);
            respCmd.nResultCode = HandleMessage(pCmdHead->nCommandID, reqCmd->sRobotID, ROBOT_ID_LEN, &(respCmd.tourStatus), sizeof(respCmd.tourStatus));
            nErrCode = respCmd.nResultCode;
            m_CmdProxy.SendData((const char*)&respCmd, sizeof(respCmd), m_nTimeOut);
            bSendSimpleResp = false;
        }
        break;
    case CST_CMD_HEARTBEAT:
        {
            bSendSimpleResp = true;
            nErrCode = USR_SUCCESS;
        }
        break;
    default:
        {
            nErrCode = USR_ERR_COMMAND_UNKNOWN;
        }
    }

    char szTime[32] = {0};
    if (bSendSimpleResp)
    {
        int nRet = m_CmdProxy.SendSimpleResponse(pCmdHead->nCommandID + 1, pCmdHead->nSeq, nErrCode);
        if (USR_SUCCESS != nRet)
        {
            //            printf("%s RobotMsgHandler handle:0x%04x %s nErrCode:%d, SendSimpleResp:%d\n", TcUnsTime::GetCurrentDataTime(szTime), pCmdHead->nCommandID, UnsStringCmd(pCmdHead->nCommandID), nErrCode, bSendSimpleResp);
            return nRet;
        }
    }
    //if (CST_CMD_HEARTBEAT != pCmdHead->nCommandID)
    //    printf("%s RobotMsgHandler handle:0x%04x %s nErrCode:%d, SendSimpleResp:%d\n", TcUnsTime::GetCurrentDataTime(szTime), pCmdHead->nCommandID, UnsStringCmd(pCmdHead->nCommandID), nErrCode, bSendSimpleResp);

    return USR_SUCCESS;
}

int RobotMsgHandler::HandleGetMediaSummaryInfo(const char* robotID, TsMediaSummaryInfo& summaryInfo)
{
    //     TsMediaChannelInfo channelInfo;
    //     RobotMediaSourceMgr::GetInstance()->GetMediaChannelInfo(channelInfo);
    //
    //     if (0 != strcmp(robotID, channelInfo.sRobotID))
    //         return USR_ERR_SYS_BAD_PARAM;
    //
    //     strcpy(summaryInfo.sRobotID, channelInfo.sRobotID);
    //     summaryInfo.nCameraNum = channelInfo.nCameraNum;
    //     for (int i = 0; i < channelInfo.nCameraNum; ++i)
    //     {
    //         TsIPCSummaryInfo* pDest = &(summaryInfo.arrIPCSummaryInfo[i]);
    //         TsIPCameraInfo* pSrc = &(channelInfo.arrIPCameraInfo[i]);
    //         pDest->uChannelID = pSrc->uChannelID;
    //         strcpy(pDest->sName, pSrc->sName);
    //     }
    return USR_SUCCESS;
}

int RobotMsgHandler::HandleMessage(unsigned int cmdID, void* inParam, unsigned short inParamLen, void* outParam, unsigned short outParamSize)
{
    if (NULL == m_funcCallbackHandleMessage)
        return USR_ERR_SYS_NOT_READY;

    return (*m_funcCallbackHandleMessage)(cmdID, inParam, inParamLen, outParam, outParamSize, m_userHandleMessage);
}
