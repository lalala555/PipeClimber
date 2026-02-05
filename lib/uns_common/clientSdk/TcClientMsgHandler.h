#ifndef _TC_CLIENT_MSG_HANDLER_H_
#define _TC_CLIENT_MSG_HANDLER_H_

#include "TcInetAddr.h"
#include "UsrDomain.h"
#include "TcUnsSocket.h"
#include "TcCmdTransmitProxy.h"
#include "TcUnsThread.h"
#include "TsJob.h"

class TcClientMsgHandler : public TcUnsThread
{
public:
    TcClientMsgHandler(void);
    virtual ~TcClientMsgHandler(void);

    void SetTimeout(int timeout);
    void SetSocket(const TcUnsSocket& unsSocket);
    void SetCallbackHandleMessage(funcCallbackHandleMessage cbFunc, unsigned long dwUser);

private:
    virtual bool BeforeThreadStart();
    virtual bool AfterThreadStop();

    virtual int Thread();
    int HandleCmd();

    int HandleMessage(unsigned int cmdID, void* inParam, unsigned short inParamLen, void* outParam = NULL, unsigned short outParamSize = 0);

private:
    TcClientMsgHandler(const TcClientMsgHandler& p_objTcClientMsgHandler);
    TcClientMsgHandler& operator=(const TcClientMsgHandler& p_objTcClientMsgHandler);

private:
    TcUnsMutex					m_mutex;				//资源锁
    TcUnsSocket					m_Socket;				//连接socket
    int							m_nTimeOut;				//超时时间
    TcCmdTransmitProxy			m_CmdProxy;				//命令收发代理
    unsigned short              m_nHeartbeatCount;      //无心跳的次数统计

    funcCallbackHandleMessage	m_funcCallbackHandleMessage;
    unsigned long				m_userHandleMessage;

    char						m_szMsgBuff[MAX_ROBOT_MSG_LEN * 6];	//消息接收缓存
};

#endif //_TC_CLIENT_MSG_HANDLER_H_