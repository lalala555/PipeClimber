#include "TcCmdTransmitProxy.h"
#include "USRError.h"
#include <memory.h>
#include <stdio.h>
#include "CommandConst.h"
#include "TsUnsCommand.h"
#include "UnsSerializationTool.h"
#include "UnsBuffer.h"
#include "UsrDomain.pb.h"

TcCmdTransmitProxy::TcCmdTransmitProxy(void)
    : m_pCmdHead(NULL)
    , m_pSocket(NULL)
    , m_bEpoll(false)
    , m_recvBuff(nullptr)
    , m_seq(0)
{
}

TcCmdTransmitProxy::TcCmdTransmitProxy(bool epoll)
    : m_pCmdHead(NULL)
    , m_pSocket(NULL)
    , m_bEpoll(epoll)
{
}

TcCmdTransmitProxy::~TcCmdTransmitProxy(void)
{
}

void TcCmdTransmitProxy::SetSocket(TcUnsSocket*	psocket, bool epoll)
{
    m_pSocket = psocket;
    m_bEpoll = epoll;
    if (NULL != psocket)
        m_pSocket->SetNonBlocking(epoll);
}

int TcCmdTransmitProxy::sendCommand(int p_cmdID, const void* p_in, int p_inLen, const int p_timeout)
{
    TsCommandHead head;
    head.uMagicCode = CST_MAGIC_CODE;
    head.nCommandID = p_cmdID;
    head.nSeq = m_seq++;
    head.nPayloadLen = p_inLen;

    int nRet = SendData((const char*)&head, CST_CMD_HEAD_LEN, p_timeout);
    if ( USR_SUCCESS != nRet)
        return nRet;
    nRet = SendData((const char*)p_in, p_inLen, p_timeout);
    if (USR_SUCCESS != nRet)
        return nRet;
    return USR_SUCCESS;
}
int TcCmdTransmitProxy::sendRespCommand(int p_cmdID, uint p_seq, const void* p_in, int p_inLen, const int p_timeout)
{
    TsCommandHead head;
    head.uMagicCode = CST_MAGIC_CODE;
    head.nCommandID = p_cmdID;
    head.nSeq = p_seq;
    head.nPayloadLen = p_inLen;

    int nRet = SendData((const char*)&head, CST_CMD_HEAD_LEN, p_timeout);
    if (USR_SUCCESS != nRet)
        return nRet;
    nRet = SendData((const char*)p_in, p_inLen, p_timeout);
    if (USR_SUCCESS != nRet)
        return nRet;
    return USR_SUCCESS;
}
int TcCmdTransmitProxy::sendRespCommandWithHead(int p_cmdID, uint p_seq, const void* p_in, int p_inLen, const int p_timeout)
{
    TsCommandHead* head = (TsCommandHead*)p_in;
    head->InitHead(p_cmdID, p_seq, p_inLen - CST_CMD_HEAD_LEN);

    return SendData((const char*)p_in, p_inLen, p_timeout);
}

int TcCmdTransmitProxy::sendSimpleResponse(const uint p_respCmdID, uint p_seq, const int p_errorCode, const char* p_errDesc /*= nullptr*/)
{
    usr::CommonMsg respMsg;
    respMsg.set_ret(p_errorCode);
    respMsg.set_sparam(p_errDesc ? p_errDesc : UnsStringError(p_errorCode));
    std::string str;
    respMsg.SerializeToString(&str);
    return sendRespCommand(p_respCmdID, p_seq, str.c_str(), respMsg.ByteSizeLong());
}

int TcCmdTransmitProxy::recvCommand(void* p_out, int* p_size, const int p_timeout)
{
    memset(&m_recvHead, 0, CST_CMD_HEAD_LEN);

    int nRet = RecvData((char*)&m_recvHead, CST_CMD_HEAD_LEN, CST_CMD_HEAD_LEN, p_timeout);
    if ( USR_SUCCESS != nRet)
        return nRet;

    m_playloadLen = m_recvHead.nPayloadLen;
    if (0 < m_playloadLen)
        return getPayload(p_out, p_size, p_timeout);

    return USR_SUCCESS;
}

int TcCmdTransmitProxy::getPayload(void* p_out, int* p_size, int p_timeout)
{
    if (0 >= m_playloadLen)
        return USR_ERR_SYS_QUEUE_EMPTY;

    if (*p_size < m_playloadLen)
    {
        *p_size = m_playloadLen;
        return USR_ERR_SYS_NOT_ENOUGH_MEMORY;
    }

    int nRet = RecvData((char*)p_out, *p_size, m_playloadLen, p_timeout);
    if (USR_SUCCESS != nRet)
        return nRet;

    *p_size = m_playloadLen;
    m_playloadLen = 0;
    return USR_SUCCESS;
}

TsCommandHead* TcCmdTransmitProxy::recvHead()
{
    return &m_recvHead;
}

int TcCmdTransmitProxy::RecvCommand(char* psBuff, const int nSize, const int nTimeout)
{
    if (NULL == m_pSocket)
        return USR_ERR_SYS_NULL_POINTER;

    int nRet = RecvCommandHead(psBuff, nSize, nTimeout);
    if (USR_SUCCESS != nRet)
        return nRet;

    nRet = RecvPayload(psBuff + CST_CMD_HEAD_LEN, nSize - CST_CMD_HEAD_LEN, nTimeout);
    if ( USR_SUCCESS != nRet )
    {
        printf("RecvCommandHead 0x%04x from %s payloadLen:%d, nRet:%d %s\n", m_pCmdHead->nCommandID, m_pSocket->GetTCPDestAddress().GetIP(), m_pCmdHead->nPayloadLen, nRet, UnsStringError(nRet));
        return nRet;
    }

    return USR_SUCCESS;
}

const TsCommandHead* TcCmdTransmitProxy::GetCommandHead()
{
    return m_pCmdHead;
}

int TcCmdTransmitProxy::RecvCommandHead(char* psBuff, const int nSize, const int nTimeout)
{
    int nDataLen = 0;
    unsigned short* pMagicCode = NULL;
    do
    {
        int nRet = RecvData(psBuff + nDataLen, nSize - nDataLen, CST_CMD_HEAD_LEN - nDataLen, nTimeout);
        if ( USR_SUCCESS != nRet)
            return nRet;
        nDataLen = CST_CMD_HEAD_LEN;

        pMagicCode = (unsigned short*)psBuff;
        if (CST_MAGIC_CODE == *pMagicCode)
        {
            m_pCmdHead = (TsCommandHead*)psBuff;
            break;
        }

        int nPos = 1;
        for ( ; nPos < nDataLen; ++nPos)
        {
            if (nPos == nDataLen - 1)
            {
                //检查最后一位是不是魔法码的第一个字节
                unsigned char cMagicCodeBegin = 0xAA;
                if ( *(psBuff + nPos) == cMagicCodeBegin )
                {
                    memcpy(psBuff, &cMagicCodeBegin, sizeof(cMagicCodeBegin));
                    nDataLen = 1; //CST_CMD_HEAD_LEN - nPos
                }
                else
                    nDataLen = 0;
                break;
            }

            pMagicCode = (unsigned short*)(psBuff + nPos);
            if (CST_MAGIC_CODE != *pMagicCode)
                continue;

            nDataLen = CST_CMD_HEAD_LEN - nPos;
            memcpy(psBuff, psBuff + nPos, nDataLen);
            break;
        }
    }
    while (true);

    return USR_SUCCESS;
}

int TcCmdTransmitProxy::RecvPayload(char* psBuff, const int nSize, const int nTimeout)
{
    int nExpectDataLen = m_pCmdHead->nPayloadLen;
    int nRet = RecvData(psBuff, nSize, nExpectDataLen, nTimeout);
    if ( USR_SUCCESS != nRet)
        return nRet;

    return USR_SUCCESS;
}

int TcCmdTransmitProxy::RecvData(char* psBuff, const int nSize, const int nExpectDataLen, const int nTimeout)
{
    if (nSize < nExpectDataLen)
        return USR_ERR_SYS_NOT_ENOUGH_MEMORY;

    int nRecvLen = 0;
    while ( nRecvLen < nExpectDataLen )
    {
        int nRecv = m_pSocket->RecvTcp(psBuff + nRecvLen, nExpectDataLen - nRecvLen, nTimeout, m_bEpoll);
        if (nRecv < USR_SUCCESS)
        {
            //if (USR_ERR_NETWORKIO_RECV_TIMEOUT != nRecv)
            //printf("%p socket:%d %s data expect:%d received:%d error:%d", this, m_pSocket->GetSocket(), __FUNCTION__, nExpectDataLen, nRecvLen, m_pSocket->GetErrorNo());

            return nRecv;
        }

        nRecvLen += nRecv;
    }
    //PrintCmdHex(__FUNCTION__, psBuff, nExpectDataLen);

    return USR_SUCCESS;
}

int TcCmdTransmitProxy::SendSimpleResponse(const unsigned int cmdID, uint seq, const int errorCode)
{
    if (NULL == m_pSocket)
        return USR_ERR_SYS_NULL_POINTER;

    TsSimpleResponseCmd respCmd;
    respCmd.SetCmdParam(cmdID, seq, errorCode);

    const char* pData = (const char*)&respCmd;
    unsigned int nPos = 0;
    unsigned int nDataLen = sizeof(respCmd);
    while (nDataLen > 0)
    {
        int nSendLen = m_pSocket->SendTcp(pData + nPos, nDataLen, 100);
        if (nDataLen != nSendLen)
            return USR_ERR_NETWORKIO_SEND_FAILED;

        nPos += nSendLen;
        nDataLen -= nSendLen;
    }
    //PrintCmdHex(__FUNCTION__, pData, sizeof(respCmd));
    return USR_SUCCESS;
}

int TcCmdTransmitProxy::SendData(const char* psData, unsigned int dataLen, const int nTimeOut)
{
    if (NULL == m_pSocket)
        return USR_ERR_SYS_NULL_POINTER;

    unsigned int nPos = 0;
    unsigned int nDataLen = dataLen;
    while (nDataLen > 0)
    {
        int nSendLen = m_pSocket->SendTcp(psData + nPos, nDataLen, nTimeOut);
        if (0 > nSendLen)
            return USR_ERR_NETWORKIO_SEND_FAILED;

        nPos += nSendLen;
        nDataLen -= nSendLen;
    }
    //PrintCmdHex(__FUNCTION__, psData, dataLen);

    return USR_SUCCESS;
}

int TcCmdTransmitProxy::SendAndRecvSimple(const char* reqCmd, unsigned short reqCmdLen, char* respCmd, unsigned short respCmdSize, const int timeOut)
{
    int nRet = SendAndRecv(reqCmd, reqCmdLen, respCmd, respCmdSize, timeOut);
    if (USR_SUCCESS != nRet)
        return nRet;

    TsSimpleResponseCmd* pRespCmd = (TsSimpleResponseCmd*)respCmd;
    if (USR_SUCCESS != pRespCmd->nResultCode)
        return pRespCmd->nResultCode;

    return USR_SUCCESS;
}

int TcCmdTransmitProxy::SendAndRecv(const char* reqCmd, unsigned short reqCmdLen, char* respCmd, unsigned short respCmdSize, const int timeOut)
{
    int nRet = SendData(reqCmd, reqCmdLen, timeOut);
    if ( USR_SUCCESS != nRet)
        return nRet;

    memset(respCmd, 0, respCmdSize);
    nRet = RecvCommand(respCmd, respCmdSize, timeOut);
    if ( USR_SUCCESS != nRet)
        return nRet;

    TsCommandHead* pReqCmdHead = (TsCommandHead*)reqCmd;
    TsCommandHead* pRespCmdHead = (TsCommandHead*)respCmd;
    if (pRespCmdHead->nCommandID != pReqCmdHead->nCommandID + 1 || pRespCmdHead->nSeq != pReqCmdHead->nSeq)
        return USR_ERR_COMMAND_NOT_EXPECTED;//不是期望的应答

    return USR_SUCCESS;
}

int TcCmdTransmitProxy::RecvCommandHead(TsCommandHead& cmdHead, const int timeOut)
{
    int nRet = RecvCommandHead((char*)&cmdHead, sizeof(TsCommandHead), timeOut);
    if (USR_SUCCESS != nRet)
        return nRet;

    return USR_SUCCESS;
}

void TcCmdTransmitProxy::PrintCmdHex(const char* oper, const void* data, int dataLen)
{
    char szDataHex[2048] = { 0 };
    int nPos = 0;
    if (m_pSocket != NULL)
        nPos += sprintf(szDataHex + nPos, "%p socket:%d %s data Len:%d: ", this, m_pSocket->GetSocket(), oper, dataLen);
    else
        nPos += sprintf(szDataHex + nPos, "%p  %s data Len:%d: ", this,  oper, dataLen);
    uchar* pCmd = (uchar*)data;
    for (int i = 0; i < dataLen; ++i)
    {
        uchar c = pCmd[i];
        nPos += sprintf(szDataHex + nPos, "%02x ", c);
        if (nPos >= 2048 - 3)
            break;
    }
    szDataHex[nPos] = '\n';
    printf("%s\n", szDataHex);
}