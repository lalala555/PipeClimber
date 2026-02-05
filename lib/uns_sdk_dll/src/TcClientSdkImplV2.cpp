#include "TcClientSdkImplV2.h"
#include "USRError.h"
#include "TsUnsCommand.h"
#include <string.h>
#include "CommandConst.h"
#include "TcUnsTime.h"
#include "UnsOutputDebug.h"
#include "UnsVersionTool.h"
#include "UnsMutexChecker.h"

TcClientSdkImplV2::TcClientSdkImplV2(void)
	:ClientSdkSession(ENM_DVS_CLIENT)
	,m_nConnectInterval(5000)
	,m_nConnectTime(0)
	,m_funcCallbackConnectStatus(NULL)
	,m_userHandleConnectStatus(0)
    ,m_SessionThread(NULL)
{
    m_SessionThread = new ProxyThread(SessionThread, (ulong)this, "ClientSdkSession");
}

TcClientSdkImplV2::~TcClientSdkImplV2(void)
{
    if (NULL != m_SessionThread)
    {
        m_SessionThread->Stop();
        delete m_SessionThread;
        m_SessionThread = NULL;
    }
}

void TcClientSdkImplV2::SetConnectInterval(int interval)
{
	m_nConnectInterval = interval;
}

void TcClientSdkImplV2::SetCallbackConnectStatus(funcCallbackConnectStatus cbFunc, unsigned long dwUser)
{
	m_funcCallbackConnectStatus = cbFunc;
	m_userHandleConnectStatus = dwUser;
}

int TcClientSdkImplV2::Open()
{
    int nRet = ClientSdkSession::Open();
    if (USR_SUCCESS != nRet)
    {
        return nRet;
    }
    m_nConnectTime = 0;

	if (!m_SessionThread->Start())
    {
        ClientSdkSession::Close();
		return USR_ERR_THREAD_START_FAILED;
	}
    unsOutputDebug("sdk Thread:%u Start!\n", m_SessionThread->GetThreadID());

    UnsMutexChecker::GetInstance()->Start();
	return USR_SUCCESS;
}
void TcClientSdkImplV2::Close()
{
    m_SessionThread->Stop();
    ClientSdkSession::Close();
    unsOutputDebug("sdk Thread:%u Stop!\n", m_SessionThread->GetThreadID());
    m_nConnectTime = 0;
}

int TcClientSdkImplV2::SessionThread(ulong dwUser)
{
    TcClientSdkImplV2* pSdkImpl = (TcClientSdkImplV2*)dwUser;
    return pSdkImpl->SessionThread();
}
int TcClientSdkImplV2::SessionThread()
{
    if (IsConnected())
    {
        //消息订阅是否正常
        // 		if (!m_MsgHandler.IsRunning())
        // 		{
        // 			m_nHeartbeatCount = 31;		//
        // 		}

        int nRet = Heartbeat();
        if (USR_SUCCESS != nRet)
        {
            ClientSdkSession::Close();
            HandleConnectStatus(nRet);
            TcUnsTime::Wait(m_nConnectInterval);
            return USR_SUCCESS;
        }

        //订阅消息
        StartMsgTransmit();

        TcUnsTime::Wait(1000);
        return USR_SUCCESS;
    }
    if (ENM_DISCONNECT == m_ConnectStatus)
    {
        HandleConnectStatus(m_nErrCode);
        m_ConnectStatus = ENM_CONNECT_IDLE;
    }

    //重新登录前，先停止消息线程
    StopMsgTransmit();

    m_nConnectTime++;
    int nRet = ClientSdkSession::Open();
    if (USR_SUCCESS != nRet)
    {
        HandleConnectStatus(nRet);
        TcUnsTime::Wait(m_nConnectInterval);
        return USR_SUCCESS;
    }

    HandleConnectStatus(nRet);
    m_nConnectTime = 0;

    TcUnsTime::Wait(100);
    return USR_SUCCESS;
}

void TcClientSdkImplV2::HandleConnectStatus(int errCode)
{
	if (NULL == m_funcCallbackConnectStatus)
		return ;

	(*m_funcCallbackConnectStatus)(errCode, m_nConnectTime, m_userHandleConnectStatus);
}

