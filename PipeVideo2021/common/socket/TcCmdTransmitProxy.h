#ifndef _TC_CMD_TRANSMIT_PROXY_H_
#define _TC_CMD_TRANSMIT_PROXY_H_

#include "TcUnsSocket.h"
#include "TsUnsCommand.h"

class UnsBuffer;
using UnsBuffer_Ptr = std::shared_ptr<UnsBuffer>;

class TcCmdTransmitProxy
{
public:
    TcCmdTransmitProxy(void);
    TcCmdTransmitProxy(bool epoll);
    virtual ~TcCmdTransmitProxy(void);

    void SetSocket(TcUnsSocket*	psocket, bool epoll = false);

    /************************************************************************
    接收命令
    超时时间，毫秒
    ************************************************************************/
    int RecvCommand(char* psBuff, int nSize, const int nTimeout = 100 );

    const TsCommandHead* GetCommandHead();

    int SendSimpleResponse(const uint cmdID, uint seq, const int errorCode);

    int SendData(const char* psData, unsigned int dataLen, const int nTimeOut = 100);
    int RecvData(char* psBuff, const int nSize, const int nExpectDataLen, const int nTimeout);

    int SendAndRecvSimple(const char* reqCmd, unsigned short reqCmdLen, char* respCmd, unsigned short respCmdSize, const int timeOut = 100);
    int SendAndRecv(const char* reqCmd, unsigned short reqCmdLen, char* respCmd, unsigned short respCmdSize, const int timeOut = 100);
    void PrintCmdHex(const char* oper, const void* cmd, int cmdLen);
    int RecvCommandHead(TsCommandHead& cmdHead, const int timeOut = 100);

private:
    int RecvCommandHead(char* psBuff, const int nSize, const int nTimeout);
    int RecvPayload(char* psBuff, const int nSize, const int nTimeout);

public:
    int sendCommand(int p_cmdID, const void* p_in, int p_inLen, const int p_timeout = 100);
    int sendRespCommand(int p_respCmdID, uint p_seq, const void* p_in, int p_inLen, const int p_timeout = 100);
    int sendRespCommandWithHead(int p_respCmdID, uint p_seq, const void* p_in, int p_inLen, const int p_timeout = 100);
    int sendSimpleResponse(const uint p_respCmdID, uint p_seq, const int p_errorCode, const char* p_errDesc = nullptr);
    int recvCommand(void* p_out, int* p_size, const int p_timeout = 100);
    int getPayload(void* p_out, int* size, const int p_timeout = 100);
    TsCommandHead* recvHead();

private:
    TcCmdTransmitProxy(const TcCmdTransmitProxy& p_objTcTcCmdTransmitProxy);
    TcCmdTransmitProxy& operator=(const TcCmdTransmitProxy& p_objTcTcCmdTransmitProxy);

private:
    bool				m_bEpoll;
    TsCommandHead*		m_pCmdHead;
    TcUnsSocket*		m_pSocket;

    uint                m_seq;
    UnsBuffer_Ptr       m_recvBuff;
    TsCommandHead       m_recvHead;
    int                 m_playloadLen;
};

#endif //_TC_CMD_TRANSMIT_PROXY_H_