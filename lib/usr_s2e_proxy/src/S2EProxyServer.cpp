#include "S2EProxyServer.h"
#include "USRError.h"
#include "TsUnsCommand.h"
#include <string.h>
#include <stdio.h>
#include "BaseLogger.h"
#include "TcUnsTime.h"
#include "UsrDomain.h"
#include "CommandConst.h"
#include "S2EProxyConfigXml.h"
//#include "UnsOutputDebug.h"
#include "BaseLogger.h"
#include "UnsSerializationTool.h"

S2EProxyServer::S2EProxyServer(void)
    : TcUnsThread("S2EProxyServer")
    , m_nTimeout(5000)
    , m_nConnectInterval(5000)
    , m_bConnected(false)
    , m_bReady(false)
    , m_nSeq(0)
{
    UNS_ZERO(m_LoginInfo);
}

S2EProxyServer::~S2EProxyServer(void)
{
}

int S2EProxyServer::Init()
{
    S2EProxyConfigXml configXml;
    int nRet = configXml.LoadFile("./config/config.xml");
    if ( USR_SUCCESS != nRet)
        return nRet;

    nRet = configXml.GetAccess(m_AccessAddr, m_LoginInfo, m_nConnectInterval);
    if ( USR_SUCCESS != nRet)
        return nRet;

    m_LoginInfo.nDvsType = ENM_S2E_PROXY;

    m_nTimeout = m_LoginInfo.nTimeout;

    m_unsBuff.Alloc(1024);
    return USR_SUCCESS;
}
void S2EProxyServer::Uninit()
{
    m_s2eMgr.Stop();
    m_s2eMgr.Uninit();
}

bool S2EProxyServer::BeforeThreadStart()
{
    m_bConnected = false;
    m_bReady = false;
    return true;
}

bool S2EProxyServer::AfterThreadStop()
{
    if (m_bConnected)
        Logout();

    uns_printf("S2EProxyServer Close.\n");
    return true;
}

int S2EProxyServer::Thread()
{
    if (!m_bConnected)
    {
        int nRet = Login();
        if (USR_SUCCESS != nRet)
        {
            TcUnsTime::Wait(m_nConnectInterval);
            return USR_SUCCESS;
        }
        m_bConnected = true;
        m_s2eMgr.Init(m_AccessAddr);
    }
    if (!m_bReady)
    {
        int nRet = GetProxyS2E();
        if (USR_SUCCESS != nRet)
        {
            m_Socket.Close();
            m_bConnected = false;
            TcUnsTime::Wait(m_nConnectInterval);
            return USR_SUCCESS;
        }
        m_bReady = true;
    }

    int nRet = m_CmdProxy.RecvCommand((char*)m_unsBuff.GetBuff(), m_unsBuff.GetSize(), m_nTimeout);
    if (USR_SUCCESS != nRet)
    {
        if (USR_ERR_NETWORKIO_RECV_TIMEOUT != nRet)
        {
            LogInfo("%s %d RecvCommand failed, nRet=%d\n", __FUNCTION__, __LINE__, nRet);
            m_Socket.Close();
            TcUnsTime::Wait(100);
            m_bConnected = false;
            m_bReady = false;
        }
        return USR_SUCCESS;
    }

    nRet = HandleCmd();
    if ( USR_SUCCESS != nRet)
    {
        m_Socket.Close();
        TcUnsTime::Wait(100);
        m_bConnected = false;
        m_bReady = false;
    }
    return USR_SUCCESS;
}

int S2EProxyServer::Login()
{
    int nRet = m_Socket.Open();
    if ( USR_SUCCESS != nRet)
        return nRet;

    nRet = m_Socket.SetNoDelay(1);

    nRet = m_Socket.Connect(m_AccessAddr.GetIP(), m_AccessAddr.GetPORT(), m_nTimeout);
    if ( USR_SUCCESS != nRet)
    {
        m_Socket.Close();
        return nRet;
    }
    m_CmdProxy.SetSocket(&m_Socket);

    TsLoginRequestCmd reqCmd(m_nSeq++);
    reqCmd.SetCmdParam(m_LoginInfo);

    TsLoginResponseCmd respCmd(0);
    nRet = m_CmdProxy.SendAndRecv((const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd), m_nTimeout);
    if (USR_SUCCESS != nRet)
    {
        m_Socket.Close();
        return nRet;
    }

    if (USR_SUCCESS != respCmd.nResultCode)
    {
        m_Socket.Close();
        return respCmd.nResultCode;
    }
    LogInfo("%s %d Login %s:%d success\n", __FUNCTION__, __LINE__, m_AccessAddr.GetIP(), m_AccessAddr.GetPORT());
    return USR_SUCCESS;
}

int S2EProxyServer::Logout()
{
    TsSimpleRequestCmd reqCmd;
    reqCmd.SetCmdParam(CST_CMD_LOGOUT, m_nSeq++);

    TsSimpleResponseCmd respCmd;
    m_CmdProxy.SendAndRecvSimple((const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd), m_nTimeout);
    m_Socket.Close();

    uns_printf("Logout %s:%d success\n", m_AccessAddr.GetIP(), m_AccessAddr.GetPORT());
    return USR_SUCCESS;
}

int S2EProxyServer::GetProxyS2E()
{
    int nQueryPos = 0;
    do
    {
        TsGetRoadbaseS2ECmd reqCmd(m_nSeq++);
        TsQueryCondition* queryCondition = &(reqCmd.tsQueryCondition);
        queryCondition->nQueryType = ENM_QUERY_LIST;
        queryCondition->nQueryNum = 2;
        queryCondition->arrQueryParam[0] = nQueryPos;
        char* pPos = (char*)&queryCondition->arrQueryParam[1];
        strcpy(pPos, m_LoginInfo.sDvsID);

        TsGetRoadbaseS2EResponseCmd respCmd(0);
        int nRet = m_CmdProxy.SendAndRecv((char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd), m_nTimeout);
        if (USR_SUCCESS != nRet)
            return nRet;

        if (USR_SUCCESS != respCmd.nResultCode)
            return respCmd.nResultCode;

        TsRoadbaseS2EQueryResult* queryResult = &(respCmd.queryResult);
        for (int i = 0; i < queryResult->nNum; ++i)
        {
            TsRoadbaseS2E* s2e = &(queryResult->arrS2E[i]);
            if (NULL == s2e)
                continue;
            if (!s2e->nEnable || !s2e->nProxyEnable)
                continue;

            m_s2eMgr.AddRoadbaseS2E(queryResult->arrS2E[i]);
        }

        nQueryPos += respCmd.queryResult.nNum;
        if (nQueryPos >= respCmd.queryResult.nTotalNum)
            break;
    }
    while (true);

    LogInfo("%s %d s2e num:%d\n", __FUNCTION__, __LINE__, nQueryPos);
    return USR_SUCCESS;
}

int S2EProxyServer::HandleCmd()
{
    bool bSendResp = true;
    int nRet = USR_ERR_COMMAND_UNKNOWN;
    const TsCommandHead* pCmdHead = (const TsCommandHead*)m_unsBuff.GetBuff();
    switch (pCmdHead->nCommandID)
    {
        case CST_CMD_ADD_ROADBASE_S2E:
        {
            TsAddRoadbaseS2ECmd* pCmd = (TsAddRoadbaseS2ECmd*)m_unsBuff.GetBuff();
            nRet = m_s2eMgr.AddRoadbaseS2E(pCmd->tsRoadbaseS2E);
        }
        break;
        case CST_CMD_SET_ROADBASE_S2E:
        {
            TsSetRoadbaseS2ECmd* pCmd = (TsSetRoadbaseS2ECmd*)m_unsBuff.GetBuff();
            TsRoadbaseS2E* s2e = &(pCmd->tsRoadbaseS2E);
            if (!s2e->nEnable || !s2e->nProxyEnable)
                nRet = m_s2eMgr.DelRoadbaseS2E(s2e->nS2EID);
            else
                nRet = m_s2eMgr.SetRoadbaseS2E(pCmd->tsRoadbaseS2E);
        }
        break;
        case CST_CMD_DEL_ROADBASE_S2E:
        {
            TsDeleteRoadbaseS2ECmd* pCmd = (TsDeleteRoadbaseS2ECmd*)m_unsBuff.GetBuff();
            nRet = m_s2eMgr.DelRoadbaseS2E(pCmd->nS2EID);
        }
        break;
        case CST_CMD_HEARTBEAT:
            nRet = USR_SUCCESS;
            break;
        default:
            nRet = USR_ERR_COMMAND_UNKNOWN;
    }
    m_CmdProxy.SendSimpleResponse(pCmdHead->nCommandID + 1, pCmdHead->nSeq, nRet);
    if (pCmdHead->nCommandID != CST_CMD_HEARTBEAT)
        LogInfo("%s %d 0x%x %s end, ret:%d\n", __FUNCTION__, __LINE__, pCmdHead->nCommandID, UnsStringCmd(pCmdHead->nCommandID), nRet);

    return USR_SUCCESS;
}

