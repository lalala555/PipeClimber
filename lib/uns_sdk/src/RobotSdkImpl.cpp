#include "RobotSdkImpl.h"
#include "USRError.h"
#include "TsUnsCommand.h"
#include <string.h>
//#include "CommandConst.h"
#include <stdio.h>
//#include "RobotMediaSourceMgr.h"
#include "RtspMediaSourceMgrV2.h"
#include "RobotRemoteConsumerMgr.h"
#include "RobotSnapshotConsumerMgr.h"
#include "MockMediaSourceMgr.h"
#include "BaseLogger.h"
#include "RobotMediaProxy.h"
/*************************************************************************/
#include "UnsSerializationTool.h"
#include "TcUnsTime.h"


RobotSdkImpl::RobotSdkImpl(void)
    : TcUnsThread("RobotSdkImpl")
    , m_nTimeOut(5000)
    , m_nConnectInterval(5000)
    , m_nConnectTime(0)
    , m_nMediaPort(0)
    , m_ConnectStatus(ENM_CONNECT_IDLE)
    , m_bReady(false)
    , m_funcCallbackConnectStatus(NULL)
    , m_userHandleConnectStatus(0)
    , m_pThermalDataCollector(NULL)
    , m_nHeartbeatInterval(10)
    , m_nSeq(0)
    , m_nMediaMode(0)
{
    memset(&m_LoginInfo, 0, sizeof(TsLoginInfo));
    memset(&m_RobotInfo, 0, sizeof(TsRobotInfo));

    BaseLogger::SetEnableConsole(true);
}

RobotSdkImpl::~RobotSdkImpl(void)
{
    if (NULL != m_pThermalDataCollector)
    {
        m_pThermalDataCollector->Stop();
        delete m_pThermalDataCollector;
        m_pThermalDataCollector = NULL;
    }
    if (0 == m_nMediaMode)
        RtspMediaSourceMgrV2::GetInstance()->Stop();
}
void RobotSdkImpl::SetUnsAddr(const char* unsIP, const int unsPort)
{
    m_AccessAddr.SetIP(unsIP);
    m_AccessAddr.SetPORT(unsPort);
}
void RobotSdkImpl::SetUserInfo(const char* userID, const char* pwd, const char* robotID)
{
    if (NULL == userID || NULL == pwd)
        return ;

    if (strlen(userID) >= MAX_USER_ID_LEN || strlen(pwd) >= MAX_PWD_LEN || strlen(robotID) >= ROBOT_ID_LEN)
        return ;

    strcpy(m_LoginInfo.sUser, userID);
    strcpy(m_LoginInfo.sPwd, pwd);
    strcpy(m_LoginInfo.sDvsID, robotID);
    m_LoginInfo.nDvsType = ENM_DVS_ROBOT;
}
void RobotSdkImpl::SetRobotInfo(const TsRobotInfo& robotInfo)
{
    memcpy(&m_RobotInfo, &robotInfo, sizeof(TsRobotInfo));
}

void RobotSdkImpl::SetMediaChannelInfo(const TsMediaChannelInfo& channelInfo, short mode)
{
    m_nMediaMode = mode;
    RobotSnapshotConsumerMgr::GetInstance()->Init(channelInfo.sRobotID, m_nMediaMode);
    if (2 == mode)
        RobotMediaProxy::GetInstance()->SetMediaChannel(channelInfo);
    else
    {
        RtspMediaSourceMgrV2::GetInstance()->SetMediaChannelInfo(channelInfo);

        if (1 == mode)
        {
            MockMediaSourceMgr* pMockMediaSourceMgr = MockMediaSourceMgr::GetInstance();
            pMockMediaSourceMgr->SetMediaChannelInfo(channelInfo);
            RobotRemoteConsumerMgr::GetInstance()->SetMediaSourceMgr(pMockMediaSourceMgr);
            RobotSnapshotConsumerMgr::GetInstance()->SetMediaSourceMgr(pMockMediaSourceMgr);
        }
    }
}

void RobotSdkImpl::SetTimeout(int timeout)
{
    m_nTimeOut = timeout;
}

void RobotSdkImpl::SetConnectInterval(int interval)
{
    m_nConnectInterval = interval;
}

void RobotSdkImpl::SetCallbackConnectStatus(funcCallbackConnectStatus cbFunc, unsigned long dwUser)
{
    m_funcCallbackConnectStatus = cbFunc;
    m_userHandleConnectStatus = dwUser;
}

void RobotSdkImpl::SetCallbackHandleMessage(funcCallbackHandleMessage cbFunc, unsigned long dwUser)
{
    m_MsgHandler.SetCallbackHandleMessage(cbFunc, dwUser);
}


int RobotSdkImpl::Open()
{
    if (!Start())
        return USR_ERR_THREAD_START_FAILED;

    if (NULL != m_pThermalDataCollector)
        m_pThermalDataCollector->Start();

    return USR_SUCCESS;
}
void RobotSdkImpl::Close()
{
    if (NULL != m_pThermalDataCollector)
        m_pThermalDataCollector->Stop();

    Stop();
}
int RobotSdkImpl::GetUnsDateTime(unsigned int& seconds)
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_GET_UNS_DATE_TIME, m_nSeq++);

    TsGetUnsDateTimeResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    seconds = respCmd.nSeconds;
    return USR_SUCCESS;
}

int RobotSdkImpl::GetRobotName(char* robotName, int size)
{
    TsRobotSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_GET_ROBOT_NAME, m_nSeq++, m_RobotInfo.sRobotID);

    TsGetRobotNameResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    strcpy(robotName, respCmd.sName);
    return USR_SUCCESS;
}

int RobotSdkImpl::GetPipeGallery(const char* galleryName, TsPipeGallery& pipeGallery)
{
    int nPos = 0;

    TsGetPipeGalleryCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = nPos;

    TsGetPipeGalleryResponseCmd respCmd(0);
    do
    {
        int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
        if (USR_SUCCESS != nRet)
            return nRet;

        TsPipeGalleryQueryResult* pQueryResult = &respCmd.tsQueryResult;
        for (int i = 0; i < pQueryResult->nNum; ++i)
        {
            TsPipeGallery* pGallery = &pQueryResult->arrPipeGallery[i];
            if (0 != strcmp(pGallery->sName, galleryName))
                continue;

            memcpy(&pipeGallery, pGallery, sizeof(TsPipeGallery));
            return USR_SUCCESS;
        }
        nPos += pQueryResult->nNum;
    }
    while (nPos < respCmd.tsQueryResult.nTotalNum);

    return USR_ERR_SYS_NOT_FOUND;
}

int RobotSdkImpl::GetPipeGallery(const ushort galleryID, TsPipeGallery& pipeGallery)
{
    int nPos = 0;

    TsGetPipeGalleryCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_SELECTED;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = galleryID;

    TsGetPipeGalleryResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    if (respCmd.tsQueryResult.nNum <= 0)
        return USR_ERR_SYS_NOT_FOUND;

    memcpy(&pipeGallery, &respCmd.tsQueryResult.arrPipeGallery[0], sizeof(TsPipeGallery));
    return USR_SUCCESS;
}

int RobotSdkImpl::GetPipeGallery(ushort queryPos, TsPipeGalleryQueryResult& queryResult)
{
    int nPos = 0;

    TsGetPipeGalleryCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = queryPos;

    TsGetPipeGalleryResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsPipeGalleryQueryResult));
    return USR_SUCCESS;
}

int RobotSdkImpl::SetRoadbase(const TsRoadbase& roadbase)
{
	TsSetRoadbaseCmd reqCmd(m_nSeq++);
	reqCmd.SetCmdParam(roadbase);

	return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}
int RobotSdkImpl::AddRoadbaseS2e(const TsRoadbaseS2E& roadbaseS2E, ushort& s2eID)
{
	TsAddRoadbaseS2ECmd reqCmd(m_nSeq++);
	reqCmd.SetCmdParam(roadbaseS2E);

	TsAddRoadbaseS2EResponseCmd respCmd(0);
	int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
	if (USR_SUCCESS != nRet)
		return nRet;
	if (USR_SUCCESS != respCmd.nResultCode)
		return respCmd.nResultCode;

	s2eID = respCmd.nS2EID;
	return USR_SUCCESS;
}
int RobotSdkImpl::NotifyCarStatus(const TsCarStatus& carStatus)
{
    TsRobotCarStatusNotification notification(m_nSeq++);
    notification.SetCmdParam(carStatus);
    return Notify(&notification, sizeof(notification));
}

int RobotSdkImpl::NotifyBatteryInfo(const TsBatteryInfo& batteryInfo)
{
    TsRobotBatteryNotification notification(m_nSeq++);
    notification.SetCmdParam(batteryInfo);
    return Notify(&notification, sizeof(notification));
}

int RobotSdkImpl::NotifyRunningLog(const TsRobotRunningLog& runningStatus)
{
    TsRobotRunningLogNotification notification(m_nSeq++);
    notification.SetCmdParam(runningStatus);
    return Notify(&notification, sizeof(notification));
}

int RobotSdkImpl::NotifyArmStatus(const TsRobotArmStatus& armStatus)
{
    TsRobotArmStatusNotification notification(m_nSeq++);
    notification.SetCmdParam(armStatus);
    return Notify(&notification, sizeof(notification));
}
int RobotSdkImpl::NotifyPtzStatus(const TsRobotPtzStatus& ptzStatus)
{
    TsRobotPtzStatusNotification notification(m_nSeq++);
    notification.SetCmdParam(ptzStatus);
    return Notify(&notification, sizeof(notification));
}

int RobotSdkImpl::NotifyAlarmInfo(const TsAlarmInfo& alarmInfo)
{
    TsAlarmInfoNotification notification(m_nSeq++);
    notification.SetCmdParam(alarmInfo);
    return Notify(&notification, sizeof(notification));
}

int RobotSdkImpl::NotifyTourStatus(const TsTourStatus& tourStatus)
{
    TsTourStatusNotification notification(m_nSeq++);
    notification.SetCmdParam(tourStatus);
    return Notify(&notification, sizeof(notification));
}

int RobotSdkImpl::NotifyThermal(const TsRobotThermal& robotThermal)
{
    TsRobotThermalNotification notification(m_nSeq++);
    notification.SetCmdParam(robotThermal);
    return Notify(&notification, sizeof(notification));
}

int RobotSdkImpl::Notify(void* msg, unsigned short msgLen)
{
  if (ENM_CONNECTED != m_ConnectStatus)
    return USR_ERR_SDK_DISCONNECT;

  LOCK_UNSMUTEX(m_mutex);
  int nRet = m_CmdProxy.SendData((const char*)msg, msgLen);
  m_nHeartbeatCount = 0;
  TsCommandHead* pHead = (TsCommandHead*)msg;
  switch (pHead->nCommandID)
  {
  case CST_CMD_ROBOT_SENSOR_INFO:
    //printf("notify %s, %d\n", UnsStringCmd(pHead->nCommandID), nRet);
    break;
  default:
    break;
  }

  return nRet;
}

int RobotSdkImpl::GetRoadbase(ushort galleryID, ushort queryPos, TsRoadbaseQueryResult& queryResult)
{
    TsGetRoadbaseRequestCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_LIST;
    reqCmd.tsQueryCondition.nQueryNum = 2;
    reqCmd.tsQueryCondition.arrQueryParam[0] = galleryID;
    reqCmd.tsQueryCondition.arrQueryParam[1] = queryPos;

    TsGetRoadbaseResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.queryResult, sizeof(queryResult));
    return USR_SUCCESS;
}

int RobotSdkImpl::RoadbaseCtrl(unsigned short groupID, unsigned char roadbaseID, unsigned short roadbaseType, unsigned short action)
{
    TsRoadbaseCtrlCmd reqCmd(m_nSeq++);
    TsRoadbaseCtrl* pRoadbaseCtrl = &reqCmd.tsRoadbaseCtrl;
    pRoadbaseCtrl->nGroupID = groupID;
    pRoadbaseCtrl->nRoadbaseID = roadbaseID;
    pRoadbaseCtrl->nRoadbaseType = roadbaseType;
    pRoadbaseCtrl->nAction = action;
    pRoadbaseCtrl->nParam = 0;

    return AddSimpleJob(&reqCmd, sizeof(reqCmd));
}

int RobotSdkImpl::GetTourStation(unsigned short* arrID, unsigned short num, TsTourStationQueryResult& queryResult)
{
    if (NULL == arrID || num > MAX_PAGE_NUM)
        return USR_ERR_SYS_BAD_PARAM;

    TsGetTourStationCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_SELECTED;
    reqCmd.tsQueryCondition.nQueryNum = num;
    memcpy(reqCmd.tsQueryCondition.arrQueryParam, arrID, sizeof(unsigned short) * num);

    TsGetTourStationResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    memcpy(&queryResult, &respCmd.tsQueryResult, sizeof(TsTourStationQueryResult));
    return USR_SUCCESS;
}
int RobotSdkImpl::GetTourLine(unsigned short lineID, TsTourLine& tourLine)
{
    TsGetTourLineCmd reqCmd(m_nSeq++);
    reqCmd.tsQueryCondition.nQueryType = ENM_QUERY_SELECTED;
    reqCmd.tsQueryCondition.nQueryNum = 1;
    reqCmd.tsQueryCondition.arrQueryParam[0] = lineID;

    TsGetTourLineResponseCmd respCmd(0);
    int nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if ( USR_SUCCESS != nRet)
        return nRet;

    if (0 == respCmd.tsQueryResult.nNum)
        return USR_ERR_SYS_NOT_FOUND;

    memcpy(&tourLine, &respCmd.tsQueryResult.arrTourLine[0], sizeof(TsTourLine));
    return USR_SUCCESS;
}

int RobotSdkImpl::UploadTourReport(const TsTourStatus& tourStatus, const char* reportFile, funcCallbackFileTransfer cbFun, unsigned long dwUser, bool singleStation)
{
    if (m_UploadTourReportSession.IsRunning())
        return USR_ERR_SYS_SERVER_BUSY;

    TcUnsSocket unsSocket;
    unsigned short nDataChannel = 0;
    int nRet = CreateDataChannel(unsSocket, nDataChannel);
    if (USR_SUCCESS != nRet)
        return nRet;

    unsigned int nFileLen = 0;
    m_UploadTourReportSession.SetSocket(unsSocket);
    m_UploadTourReportSession.SetReportFile(reportFile, nFileLen);
    m_UploadTourReportSession.SetUploadCallback(cbFun, dwUser);

    TsUploadDownloadTourReportCmd reqCmd(m_nSeq++);
    memcpy(&(reqCmd.tsParam.tourStatus), &tourStatus, sizeof(TsTourStatus));
    reqCmd.tsParam.tourStatus.nFileLen = nFileLen;
    reqCmd.tsParam.nDataChannel = nDataChannel;
    reqCmd.tsParam.bSingleStation = singleStation;

    TsUploadDownloadTourReportResponseCmd respCmd(0);
    nRet = AddJob(&reqCmd, sizeof(reqCmd), &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;
    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    m_UploadTourReportSession.Start();

    return USR_SUCCESS;
}

int RobotSdkImpl::AddSimpleJob(void* inParam, unsigned short inParamLen)
{
    TsSimpleResponseCmd respCmd;
    int nRet = AddJob(inParam, inParamLen, &respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    return USR_SUCCESS;
}

int RobotSdkImpl::AddJob(void* inParam, unsigned short inParamLen, void* outParam, unsigned short outParamSize)
{
    if (ENM_CONNECTED != m_ConnectStatus)
        return USR_ERR_SDK_DISCONNECT;

    LOCK_UNSMUTEX(m_mutex);
    int nRet = m_CmdProxy.SendData((const char*)inParam, inParamLen, m_nTimeOut);
    if ( USR_SUCCESS != nRet)
        return nRet;

    nRet = m_CmdProxy.RecvCommand((char*)outParam, outParamSize, m_nTimeOut);
    if (USR_SUCCESS != nRet)
    {
        if (USR_ERR_NETWORKIO_RECV_TIMEOUT == nRet)
            return USR_ERR_NETWORKIO_RECV_TIMEOUT;

        m_Socket.Close();
        m_ConnectStatus = ENM_DISCONNECT;
        m_nErrCode = nRet;
        return nRet;
    }
    m_nHeartbeatCount = 0;

    TsCommandHead* pReqCmdHead = (TsCommandHead*)inParam;
    TsCommandHead* pRespCmdHead = (TsCommandHead*)outParam;
    if (pRespCmdHead->nCommandID != pReqCmdHead->nCommandID + 1 || pRespCmdHead->nSeq != pReqCmdHead->nSeq)
        return USR_ERR_COMMAND_NOT_EXPECTED;//不是期望的应答

    TsSimpleResponseCmd* pRespCmd = (TsSimpleResponseCmd*)outParam;
    if (USR_SUCCESS != pRespCmd->nResultCode)
        return pRespCmd->nResultCode;

    return USR_SUCCESS;
}

int RobotSdkImpl::Snapshot(unsigned short channelID, unsigned short streamID, TsMediaFrame& mediaFrame, unsigned short timeout)
{
    return RobotSnapshotConsumerMgr::GetInstance()->Snapshot(channelID, streamID, mediaFrame, timeout);
}

int RobotSdkImpl::Snapshot(unsigned short channelID, unsigned short streamID, const char* jpgPath)
{
    RtspMediaSourceMgrV2::GetInstance()->Snapshot(channelID, jpgPath);
}

bool RobotSdkImpl::BeforeThreadStart()
{
    m_ConnectStatus = ENM_CONNECT_IDLE;
    m_bReady = false;
    m_nConnectTime = 0;
    return true;
}


bool RobotSdkImpl::AfterThreadStop()
{
    m_MsgHandler.Stop();
    m_UploadTourReportSession.Stop();
    RobotSnapshotConsumerMgr::GetInstance()->Uninit();
    StopMedia();
    if (ENM_CONNECTED == m_ConnectStatus)
    {
        StopMsgTransmit();
        Logout();
    }
    m_ConnectStatus = ENM_CONNECT_IDLE;

    uns_printf("SDK Close.\n");
    return true;
}

int RobotSdkImpl::Thread()
{
    if (ENM_CONNECTED == m_ConnectStatus)
    {
        StartMedia();

        NotifyRobotReady(m_RobotInfo);

        //订阅消息
        if (!m_MsgHandler.IsRunning())
        {
            Logout();
            HandleConnectStatus(USR_ERR_SDK_DISCONNECT);
            m_ConnectStatus = ENM_DISCONNECT;
            TcUnsTime::Wait(m_nConnectInterval);
            return USR_SUCCESS;
        }

        //消息订阅是否正常
        //if (!m_MsgHandler.IsRunning())
        //{
        //	m_nHeartbeatCount = m_nHeartbeatInterval + 1;		//
        //}

        int nRet = Heartbeat();
        if (USR_SUCCESS != nRet)
        {
            Logout();
            HandleConnectStatus(nRet);
            m_ConnectStatus = ENM_CONNECT_IDLE;
            TcUnsTime::Wait(m_nConnectInterval);
            return USR_SUCCESS;
        }

        TcUnsTime::Wait(500);
        return USR_SUCCESS;
    }
    if (ENM_DISCONNECT == m_ConnectStatus)
    {
        HandleConnectStatus(m_nErrCode);
        m_ConnectStatus = ENM_CONNECT_IDLE;
    }

    //重新登录前，先停止消息线程
    m_MsgHandler.Stop();
    StopMedia();
    m_bReady = false;

    m_nConnectTime++;
    int nRet = Login();
    if (USR_SUCCESS != nRet)
    {
        HandleConnectStatus(nRet);
        TcUnsTime::Wait(m_nConnectInterval);
        return USR_SUCCESS;
    }

    m_ConnectStatus = ENM_CONNECTED;
    //订阅消息
    nRet = StartMsgTransmit();
    if ( USR_SUCCESS != nRet)
    {
        Logout();
        HandleConnectStatus(nRet);
        m_ConnectStatus = ENM_CONNECT_IDLE;
        TcUnsTime::Wait(m_nConnectInterval);
        return USR_SUCCESS;
    }

    HandleConnectStatus(nRet);

    m_nConnectTime = 0;

    TcUnsTime::Wait(100);
    return USR_SUCCESS;
}

int RobotSdkImpl::Heartbeat()
{
    if (m_nHeartbeatCount++ < m_nHeartbeatInterval)	//没有通知时，约30秒发送一次心跳
        return USR_SUCCESS;

    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_HEARTBEAT, m_nSeq++);

    int nRet = AddSimpleJob(&reqCmd, sizeof(TsSimpleRequestCmd));
    if ( USR_SUCCESS != nRet)
    {
        if (USR_ERR_NETWORKIO_SEND_TIMEOUT == nRet || USR_ERR_NETWORKIO_RECV_TIMEOUT == nRet)
        {
            if (m_nHeartbeatInterval >= 10)
            {
                m_nHeartbeatInterval /= 2;
                return USR_SUCCESS;
            }
        }
        uns_printf("Heartbeat %s:%d failed:%d\n", m_AccessAddr.GetIP(), m_AccessAddr.GetPORT(), nRet);
        return nRet;
    }
    m_nHeartbeatInterval = 10;

    //uns_printf("Heartbeat %s:%d success\n", m_AccessAddr.GetIP(), m_AccessAddr.GetPORT());
    m_nHeartbeatCount = 0;
    return USR_SUCCESS;
}

int RobotSdkImpl::StartMsgTransmit()
{
    if (m_MsgHandler.IsRunning())
        return USR_SUCCESS;

    TcUnsSocket unsSocket;
    unsigned short nDataChannel = 0;
    int nRet = CreateDataChannel(unsSocket, nDataChannel);
    if (USR_SUCCESS != nRet)
        return nRet;

    TsStartMsgTransmitCmd reqCmd(m_nSeq++);
    reqCmd.nDataChannel = nDataChannel;
    nRet = AddSimpleJob(&reqCmd, sizeof(reqCmd));
    if (USR_SUCCESS != nRet)
    {
        unsSocket.Close();
        m_MsgHandler.Stop();
        return nRet;
    }

    m_MsgHandler.SetSocket(unsSocket);
    m_MsgHandler.Start();

    return USR_SUCCESS;
}
int RobotSdkImpl::StopMsgTransmit()
{
    if (!m_MsgHandler.IsRunning())
        return USR_SUCCESS;

    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_STOP_MSG_TRANSMIT, m_nSeq++);
    int nRet = AddSimpleJob(&reqCmd, sizeof(reqCmd));
    if (USR_SUCCESS != nRet)
        return nRet;

    m_MsgHandler.Stop();
    return USR_SUCCESS;
}


int RobotSdkImpl::StartMedia()
{
    if (2 == m_nMediaMode)
    {
        RobotMediaProxy* pProxy = RobotMediaProxy::GetInstance();
        if (pProxy->IsOpen())
            return USR_SUCCESS;
        pProxy->SetUnsAddr(m_AccessAddr.GetIP(), m_AccessAddr.GetPORT());
        pProxy->SetUserInfo(m_LoginInfo.sUser, m_LoginInfo.sPwd, m_LoginInfo.sDvsID);
        pProxy->SetTimeout(m_nTimeOut);
        pProxy->StartMediaProxy();
    }
    else
    {
        RobotRemoteConsumerMgr* pMgr = RobotRemoteConsumerMgr::GetInstance();
        if (pMgr->IsRunning())
            return USR_SUCCESS;

        pMgr->SetUnsAddr(m_AccessAddr.GetIP(), m_AccessAddr.GetPORT());
        pMgr->SetUserInfo(m_LoginInfo.sUser, m_LoginInfo.sPwd, m_LoginInfo.sDvsID);
        pMgr->SetRobotInfo(m_RobotInfo.sRobotID, m_RobotInfo.nCameraNum);
        pMgr->SetTimeout(m_nTimeOut);
        pMgr->SetConnectInterval(m_nConnectInterval);
        pMgr->Start();
    }
    return USR_SUCCESS;
}
int RobotSdkImpl::StopMedia()
{
    if (2 == m_nMediaMode)
        RobotMediaProxy::GetInstance()->StopMediaProxy();
    else
        RobotRemoteConsumerMgr::GetInstance()->Stop();
    return USR_SUCCESS;
}

int RobotSdkImpl::Login()
{
    int nRet = m_Socket.Open();
    if ( USR_SUCCESS != nRet)
        return nRet;

    nRet = m_Socket.SetNoDelay(1);

    nRet = m_Socket.Connect(m_AccessAddr.GetIP(), m_AccessAddr.GetPORT(), m_nTimeOut);
    if ( USR_SUCCESS != nRet)
    {
        m_Socket.Close();
        return nRet;
    }
    m_CmdProxy.SetSocket(&m_Socket);

    TsLoginRequestCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(m_LoginInfo);

    TsLoginResponseCmd respCmd(0);
    nRet = CmdCommunicating((const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd));
    if (USR_SUCCESS != nRet)
        return nRet;
    if (USR_SUCCESS != respCmd.nResultCode)
        return respCmd.nResultCode;

    m_nMediaPort = respCmd.nMediaPort;

    uns_printf("Login %s:%d success\n", m_AccessAddr.GetIP(), m_AccessAddr.GetPORT());
    return USR_SUCCESS;
}

int RobotSdkImpl::Logout()
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_LOGOUT, m_nSeq++);

    TsSimpleResponseCmd respCmd;
    int nRet = CmdCommunicating((const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd));
    m_Socket.Close();
    if (USR_SUCCESS != nRet)
    {
        uns_printf("Logout %s:%d nRet:%d\n", m_AccessAddr.GetIP(), m_AccessAddr.GetPORT(), nRet);
        return nRet;
    }
    if (USR_SUCCESS != respCmd.nResultCode)
    {
        uns_printf("Logout %s:%d nRet:%d\n", m_AccessAddr.GetIP(), m_AccessAddr.GetPORT(), nRet);
        return respCmd.nResultCode;
    }
    uns_printf("Logout %s:%d success\n", m_AccessAddr.GetIP(), m_AccessAddr.GetPORT());
    return USR_SUCCESS;
}

int RobotSdkImpl::CmdCommunicating(const char* reqCmd, unsigned short reqCmdLen, char* respCmd, unsigned short respCmdSize)
{
    LOCK_UNSMUTEX(m_mutex);
    int nRet = m_CmdProxy.SendData(reqCmd, reqCmdLen, m_nTimeOut);
    if ( USR_SUCCESS != nRet)
    {
        m_Socket.Close();
        return nRet;
    }

    memset(respCmd, 0, respCmdSize);
    nRet = m_CmdProxy.RecvCommand(respCmd, respCmdSize, m_nTimeOut);
    if ( USR_SUCCESS != nRet)
    {
        m_Socket.Close();
        return nRet;
    }

    return USR_SUCCESS;
}

int RobotSdkImpl::NotifyRobotReady(const TsRobotInfo& robotInfo)
{
    if (m_bReady)
        return USR_SUCCESS;

    TsRobotReadyNotification notification(m_nSeq++);
    notification.SetCmdParam(robotInfo);

    int nRet = Notify(&notification, sizeof(notification));
    if ( USR_SUCCESS != nRet)
        return nRet;

    uns_printf("NotifyRobotReady:%s\n", robotInfo.sRobotID);
    m_bReady = true;
    return USR_SUCCESS;
}

void RobotSdkImpl::HandleConnectStatus(int errCode)
{
    if (NULL == m_funcCallbackConnectStatus)
        return ;

    (*m_funcCallbackConnectStatus)(errCode, m_nConnectTime, m_userHandleConnectStatus);
}

int RobotSdkImpl::CreateDataChannel(TcUnsSocket& unsSocket, unsigned short& dataChannel)
{
    int nRet = unsSocket.Open();
    if ( USR_SUCCESS != nRet)
        return nRet;

    nRet = unsSocket.Connect(m_AccessAddr.GetIP(), m_AccessAddr.GetPORT(), m_nTimeOut);
    if ( USR_SUCCESS != nRet)
    {
        unsSocket.Close();
        return nRet;
    }

    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_CREATE_DATA_CHANNEL, m_nSeq++);

    TcCmdTransmitProxy cmdProxy;
    cmdProxy.SetSocket(&unsSocket);

    TsCreateDataChannelResponseCmd respCmd(0);
    nRet = cmdProxy.SendAndRecvSimple((const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd), m_nTimeOut);
    if ( USR_SUCCESS != nRet)
    {
        unsSocket.Close();
        return nRet;
    }

    dataChannel = respCmd.nDataChannelID;

    return USR_SUCCESS;
}
