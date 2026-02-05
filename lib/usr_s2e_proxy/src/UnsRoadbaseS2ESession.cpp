#include "UnsRoadbaseS2ESession.h"
#include "USRError.h"
#include "UnsRoadbaseS2EMgr.h"
#include "TcUnsTime.h"
#include "UnsBuffer.h"
#include "TcUnsMutex.h"
#include "BaseLogger.h"
//#include "UnsOutputDebug.h"
#include "BaseLogger.h"
#include "TsUnsCommand.h"

UnsRoadbaseS2ESession::UnsRoadbaseS2ESession(void)
    : m_s2eMgr(NULL)
    , m_s2eStatus(ENM_S2E_DISCONNECT)
    , m_actionType(ENM_S2E_ACTION_IDLE)
    , m_nLastActiveMsec(0)
    , m_nS2ETimeoutMsec(3000)
    , m_nS2EReconnectIntervalMsec(5000)
    , m_unsStatus(ENM_S2E_DISCONNECT)
    , m_nWaitS2EResp(0)
    , m_uAddr(0)
{
}

UnsRoadbaseS2ESession::~UnsRoadbaseS2ESession(void)
{
}

void UnsRoadbaseS2ESession::Init(UnsRoadbaseS2EMgr* s2eMgr, const TsRoadbaseS2E& roadbaseS2E)
{
    if (NULL == s2eMgr)
        return;
    m_s2eMgr = s2eMgr;
    memcpy(&m_roadbaseS2E, &roadbaseS2E, sizeof(roadbaseS2E));
}

int  UnsRoadbaseS2ESession::SetS2E(const TsRoadbaseS2E& roadbaseS2E)
{
    if (0 != strcmp(roadbaseS2E.sIP, m_roadbaseS2E.sIP)
            || roadbaseS2E.nPort != m_roadbaseS2E.nPort
            || roadbaseS2E.nEnable != m_roadbaseS2E.nEnable
            || roadbaseS2E.nProxyEnable != m_roadbaseS2E.nProxyEnable
            || 0 != strcmp(roadbaseS2E.sProxyID, m_roadbaseS2E.sProxyID))
        m_s2eStatus = ENM_S2E_ERROR;

    memcpy(&m_roadbaseS2E, &roadbaseS2E, sizeof(roadbaseS2E));
    return USR_SUCCESS;
}

int  UnsRoadbaseS2ESession::DelS2E()
{
    //置为空闲状态，有管理线程去进行删除操作
    m_s2eStatus = ENM_S2E_IDLE;
    return USR_SUCCESS;
}

int UnsRoadbaseS2ESession::Disconnect()
{
    Disconnect(0);
}

uchar UnsRoadbaseS2ESession::GetS2EStatus()
{
    return m_s2eStatus;
}

int UnsRoadbaseS2ESession::CheckSession(const INT64& currMsec)
{
    switch (m_s2eStatus)
    {
        case ENM_S2E_IDLE:
        {
            return Disconnect(currMsec);
        }
        case ENM_S2E_DISCONNECT:
        {
            return Connect(currMsec);
        }
        case ENM_S2E_USABLE:
        {
            if (m_nWaitS2EResp > 3) //3次没有收到应答，则认为S2E连接断开
                return Disconnect();

            return ReadRoadbaseStatus(currMsec);
        }
        case ENM_S2E_BUSY:
        {
            INT64 nDeltaMsec = currMsec - m_nLastActiveMsec;
            if (nDeltaMsec >= m_nS2ETimeoutMsec)
                m_s2eStatus = ENM_S2E_USABLE;

            break;
        }
        case ENM_S2E_ERROR:
        {
            return Disconnect(currMsec);
        }
        default:
            break;
    }
    return USR_SUCCESS;
}

int UnsRoadbaseS2ESession::Connect(const INT64& currMsec)
{
    if (ENM_S2E_DISCONNECT != m_s2eStatus) ///< 不需要连接
        return USR_ERR_SYS_NOT_READY;

    if (!m_roadbaseS2E.nEnable || !m_roadbaseS2E.nProxyEnable)
        return USR_SUCCESS;

    if (ENM_S2E_ACTION_DISCONNECT == m_actionType)
    {
        INT64 nDeltaMsec = currMsec - m_nLastActiveMsec;
        if (nDeltaMsec < m_nS2EReconnectIntervalMsec && nDeltaMsec > 0) //< 未满足重连连接间隔时间
            return USR_SUCCESS;

        m_actionType = ENM_S2E_ACTION_IDLE;
        m_nLastActiveMsec = 0;
    }

    if (ENM_S2E_ACTION_CONNECT == m_actionType) ///< 已发送连接请求
    {
        INT64 nDeltaMsec = currMsec - m_nLastActiveMsec;
        if (nDeltaMsec < m_nS2ETimeoutMsec && nDeltaMsec > 0) //< 连接未超时
            return USR_SUCCESS;

        LogInfo("[%p] %d %s socket:%d {%s:%d} timeout:%dmsec\n", this, __LINE__, __FUNCTION__,
                m_s2eSocket.GetSocket(), m_s2eSocket.GetTCPDestAddress().GetIP(), m_s2eSocket.GetTCPDestAddress().GetPORT(), m_nS2ETimeoutMsec);
        m_s2eMgr->RmSelect(m_s2eSocket.GetSocket());
        m_s2eSocket.Close(); //< 连接超时
        m_actionType = ENM_S2E_ACTION_IDLE;
        m_nLastActiveMsec = 0;
    }

    int nRet = m_s2eSocket.Open();
    if ( USR_SUCCESS != nRet)
        return nRet;
    m_s2eSocket.SetNonBlocking(true);
    //填充S2E的IP、端口
    nRet = m_s2eSocket.Connect(m_roadbaseS2E.sIP, m_roadbaseS2E.nPort);
    if (USR_SUCCESS != nRet)
    {
        if (EINPROGRESS != m_s2eSocket.GetErrorNo())
        {
            m_s2eSocket.Close();
            return nRet;
        }
        m_s2eMgr->AddToSelectWrite(m_s2eSocket.GetSocket(), this);
        m_actionType = ENM_S2E_ACTION_CONNECT;
        m_nLastActiveMsec = currMsec;
        return USR_SUCCESS;
    }

    m_s2eMgr->ModifyToSelectRead(m_s2eSocket.GetSocket(), this);
    m_s2eStatus = ENM_S2E_USABLE;
    m_actionType = ENM_S2E_ACTION_IDLE;
    m_nLastActiveMsec = 0;
    m_nWaitS2EResp = 0;

    return USR_SUCCESS;
}

int UnsRoadbaseS2ESession::Disconnect(const INT64& currMsec)
{
    LogInfo("[%p] %d %s socket:%d {%s:%d}\n", this, __LINE__, __FUNCTION__,
            m_s2eSocket.GetSocket(), m_s2eSocket.GetTCPDestAddress().GetIP(), m_s2eSocket.GetTCPDestAddress().GetPORT());
    m_s2eMgr->RmSelect(m_s2eSocket.GetSocket());
    m_s2eSocket.Close();
    if (ENM_S2E_IDLE != m_s2eStatus) //< 管理其判断 IDLE 状态时，会删除该S2E会话
        m_s2eStatus = ENM_S2E_DISCONNECT;

    DisconnectUns(currMsec);
    m_nLastActiveMsec = currMsec;
    m_actionType = ENM_S2E_ACTION_DISCONNECT;
    return USR_SUCCESS;
}

int UnsRoadbaseS2ESession::DisconnectUns(const INT64& currMsec)
{
    if (ENM_S2E_DISCONNECT == m_unsStatus)
        return USR_SUCCESS;

    LogInfo("[%p] %d %s socket:%d {%s:%d}\n", this, __LINE__, __FUNCTION__,
            m_unsSocket.GetSocket(), m_unsSocket.GetTCPDestAddress().GetIP(), m_unsSocket.GetTCPDestAddress().GetPORT());
    m_s2eMgr->RmSelect(m_unsSocket.GetSocket());
    m_unsSocket.Close();
    m_unsStatus = ENM_S2E_DISCONNECT;

    m_actionType = ENM_S2E_ACTION_DISCONNECT;
    m_nLastActiveMsec = currMsec;
}

int UnsRoadbaseS2ESession::ReadRoadbaseStatus(const INT64& currMsec)
{
    if (ENM_S2E_USABLE == m_unsStatus)
        return USR_SUCCESS;

    if (ENM_S2E_BUSY == m_unsStatus)
    {
        INT64 nDeltaMsec = currMsec - m_nLastActiveMsec;
        if (nDeltaMsec < m_nS2ETimeoutMsec)
            return USR_SUCCESS;

        m_s2eStatus = ENM_S2E_ERROR;
    }

    if (ENM_S2E_ERROR == m_unsStatus)
        DisconnectUns(currMsec);

    if (ENM_S2E_ACTION_DISCONNECT == m_actionType)
    {
        INT64 nDeltaMsec = currMsec - m_nLastActiveMsec;
        if (nDeltaMsec < m_nS2EReconnectIntervalMsec && nDeltaMsec > 0) //< 未满足重连连接间隔时间
            return USR_SUCCESS;

        m_actionType = ENM_S2E_ACTION_IDLE;
        m_nLastActiveMsec = 0;
    }

    if (ENM_S2E_ACTION_CONNECT == m_actionType) ///< 已发送连接请求
    {
        INT64 nDeltaMsec = currMsec - m_nLastActiveMsec;
        if (nDeltaMsec < m_nS2ETimeoutMsec && nDeltaMsec > 0) //< 连接未超时
            return USR_SUCCESS;

        m_s2eMgr->RmSelect(m_unsSocket.GetSocket());
        m_unsSocket.Close(); //< 连接超时
        m_actionType = ENM_S2E_ACTION_IDLE;
        m_nLastActiveMsec = 0;
    }

    int nRet = m_unsSocket.Open();
    if (USR_SUCCESS != nRet)
        return nRet;
    m_unsSocket.SetNonBlocking(true);

    //填充S2E的IP、端口
    nRet = m_unsSocket.Connect(m_s2eMgr->GetUnsAddr());
    if (USR_SUCCESS != nRet)
    {
        if (EINPROGRESS != m_unsSocket.GetErrorNo())
        {
            m_unsSocket.Close();
            return nRet;
        }
        m_s2eMgr->AddToSelectWrite(m_unsSocket.GetSocket(), this);
        m_actionType = ENM_S2E_ACTION_CONNECT;
        m_nLastActiveMsec = currMsec;
        return USR_SUCCESS;
    }
    ActivateS2EProxy(currMsec);
    return USR_SUCCESS;
}

int UnsRoadbaseS2ESession::ActivateS2EProxy(const INT64& currMsec)
{
    TsActivateRoadbaseS2ECmd reqCmd(0);
    reqCmd.nS2EID = m_roadbaseS2E.nS2EID;
    m_unsSocket.SendTcp((char*)&reqCmd, sizeof(reqCmd), m_nS2ETimeoutMsec);

    m_unsStatus = ENM_S2E_BUSY;
    m_actionType = ENM_S2E_ACTION_CTRL;
    m_s2eMgr->ModifyToSelectRead(m_unsSocket.GetSocket(), this);
    m_nLastActiveMsec = currMsec;

    LogInfo("[%p] %d %s connect to uns{%s:%d} socket:%d\n", this, __LINE__, __FUNCTION__,
            m_unsSocket.GetTCPDestAddress().GetIP(), m_unsSocket.GetTCPDestAddress().GetPORT(), m_unsSocket.GetSocket());
    return USR_SUCCESS;
}

int UnsRoadbaseS2ESession::HandleEvent(TsSocketEventSet& event, const INT64& currMsec)
{
    switch (event.teEvent)
    {
        case ENM_CLOSE:
        {
            if (event.hSocket == m_s2eSocket.GetSocket())
            {
                m_s2eStatus = ENM_S2E_ERROR;
                m_actionType = ENM_S2E_ACTION_IDLE;
            }
            if (event.hSocket == m_unsSocket.GetSocket())
            {
                m_unsStatus = ENM_S2E_ERROR;
                m_actionType = ENM_S2E_ACTION_IDLE;
            }
            return USR_SUCCESS;
        }
        case ENM_HAVEDATA:
        {
            break;//跳出去接收处理数据
        }
        case ENM_WRITEABLE:
        {
            //仅在调用connect()方法后监听可写
            //收到可写事件时，表示S2E连接成功
            if (event.hSocket == m_s2eSocket.GetSocket())
            {
                if (ENM_S2E_DISCONNECT != m_s2eStatus)
                    return USR_SUCCESS;

                m_s2eStatus = ENM_S2E_USABLE;
                m_actionType = ENM_S2E_ACTION_IDLE;
                m_s2eMgr->ModifyToSelectRead(m_s2eSocket.GetSocket(), this);
                m_nWaitS2EResp = 0;

                LogInfo("[%p] %d %s connect to s2e{%s:%d} Success, socket:%d\n", this, __LINE__, __FUNCTION__,
                        m_roadbaseS2E.sIP, m_roadbaseS2E.nPort, m_s2eSocket.GetSocket());
            }
            if (event.hSocket == m_unsSocket.GetSocket())
            {
                if (ENM_S2E_DISCONNECT != m_unsStatus)
                    return USR_SUCCESS;

                ActivateS2EProxy(currMsec);
            }
            return USR_SUCCESS;
        }
        case ENM_NODATA:
        default:
            return USR_SUCCESS;
    }

    bool bRecvFramS2E = true;
    TeS2EStatus* socketStatus = &m_s2eStatus;
    TcUnsSocket* pRecvSocket = &m_s2eSocket;
    TcUnsSocket* pSendSocket = &m_unsSocket;
    if (event.hSocket == m_unsSocket.GetSocket())
    {
        bRecvFramS2E = false;
        socketStatus = &m_unsStatus;
        pRecvSocket = &m_unsSocket;
        pSendSocket = &m_s2eSocket;
    }

    //重置接收缓存，接收所有数据
    m_recvBuff.Reset();
    uchar* buff = m_recvBuff.GetBuff();
    if (NULL == buff)
    {
        m_recvBuff.Alloc(256);
        buff = m_recvBuff.GetBuff();
    }
    uint size = m_recvBuff.GetSize();
    uint nDataLen = 0;
    int nRecvLen = 0;
    while (true)
    {
        nRecvLen = pRecvSocket->RecvTcp((char*)buff, size, 0, true);
        if (USR_SUCCESS > nRecvLen)
            break;

        nDataLen += nRecvLen;
        if (nRecvLen <= size)
            break;

        buff += nRecvLen;
        size -= nRecvLen;
    }
    m_recvBuff.SetDataLen(nDataLen);

    if (event.hSocket == m_unsSocket.GetSocket() && m_actionType == ENM_S2E_ACTION_CTRL)
    {
        TsSimpleResponseCmd* respCmd = (TsSimpleResponseCmd*)m_recvBuff.GetBuff();
        if (USR_SUCCESS != respCmd->nResultCode)
        {
            m_unsStatus = ENM_S2E_ERROR;
            LogInfo("[%p] %d %s ActivateS2E Failed:%d\n", this, __LINE__, __FUNCTION__, respCmd->nResultCode);
        }
        else
        {
            m_unsStatus = ENM_S2E_USABLE;
            m_actionType = ENM_S2E_ACTION_IDLE;
            LogInfo("[%p] %d %s ActivateS2E Success\n", this, __LINE__, __FUNCTION__);
        }

        return USR_SUCCESS;
    }

    if (nDataLen <= 0)
    {
        *socketStatus = ENM_S2E_ERROR;
        LogInfo("[%p] %d %s socket:%d recv from{%s:%d} ret:%d  dataLen:%d\n", this, __LINE__, __FUNCTION__,
                pRecvSocket->GetSocket(), pRecvSocket->GetTCPDestAddress().GetIP(), pRecvSocket->GetTCPDestAddress().GetPORT(), nRecvLen, nDataLen);
        return USR_SUCCESS;
    }

    if (!bRecvFramS2E)
    {
        uchar* pbuff = m_recvBuff.GetBuff();
        uchar cAddr = pbuff[0];
        if (0 == m_uAddr)
            m_uAddr = cAddr;
        else
        {
            if (m_uAddr == cAddr)
                m_nWaitS2EResp++;
        }
    }
    else
    {
        m_uAddr = 0;
        m_nWaitS2EResp = 0;
    }


    buff = m_recvBuff.GetBuff();
    int nSendCnt = 0;
    int nSendLen = 0;
    do
    {
        nSendLen = pSendSocket->SendTcp((char*)buff, nDataLen, m_nS2ETimeoutMsec);
        if (USR_SUCCESS > nSendLen)
            break;

        nDataLen -= nSendLen;
        buff += nSendLen;
        nSendCnt += nSendLen;
    }
    while (nDataLen > 0);
    /*unsOutputDebug("[%p] %d %s recv from{%s:%d %d} send to{%s:%d %d} ret:%d\n", this, __LINE__, __FUNCTION__,
                   pRecvSocket->GetTCPDestAddress().GetIP(), pRecvSocket->GetTCPDestAddress().GetPORT(), m_recvBuff.GetDataLen(),
                   pSendSocket->GetTCPDestAddress().GetIP(), pSendSocket->GetTCPDestAddress().GetPORT(), nSendCnt, nSendLen);*/

    return USR_SUCCESS;
}


