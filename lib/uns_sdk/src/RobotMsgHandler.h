#ifndef _ROBOT_MSG_HANDLER_H_
#define _ROBOT_MSG_HANDLER_H_

#include "TcInetAddr.h"
#include "UsrDomain.h"
#include "TcUnsSocket.h"
#include "TcCmdTransmitProxy.h"
#include "TcUnsThread.h"
#include "TsMessage.h"
#include "TsJob.h"
#include "ThermalDataCollector.h"

#define MAX_MSG_QUEUE_NUM	8		//消息队列大小

class RobotMsgHandler : public TcUnsThread
{
public:
    RobotMsgHandler(void);
    virtual ~RobotMsgHandler(void);

    void SetTimeout(int timeout);
    void SetCallbackHandleMessage(funcCallbackHandleMessage cbFunc, unsigned long dwUser);

    void SetSocket(const TcUnsSocket& unsSocket);

private:
    virtual bool BeforeThreadStart();
    virtual bool AfterThreadStop();
    virtual int Thread();
    int HandleCmd();

    int HandleMessage(unsigned int cmdID, void* inParam, unsigned short inParamLen, void* outParam = NULL, unsigned short outParamSize = 0);
    int HandleGetMediaSummaryInfo(const char* robotID, TsMediaSummaryInfo& summaryInfo);

private:
    RobotMsgHandler(const RobotMsgHandler& p_objRobotMsgHandler);
    RobotMsgHandler& operator=(const RobotMsgHandler& p_objRobotMsgHandler);

private:
    TcUnsMutex					m_mutex;				//资源锁
    TcUnsSocket					m_Socket;				//连接socket
    int							m_nTimeOut;				//超时时间
    TcCmdTransmitProxy			m_CmdProxy;				//命令收发代理
    unsigned short              m_nHeartbeatCount;      //无心跳的次数统计

    funcCallbackHandleMessage	m_funcCallbackHandleMessage;
    unsigned long				m_userHandleMessage;

    char						m_szMsgBuff[MAX_ROBOT_MSG_LEN];	//消息接收缓存
};

#endif //_ROBOT_MSG_HANDLER_H_