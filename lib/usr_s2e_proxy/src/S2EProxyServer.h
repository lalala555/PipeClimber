#ifndef _S2E_PROXY_SERVER_H_
#define _S2E_PROXY_SERVER_H_

#include "TcInetAddr.h"
#include "UsrDomain.h"
#include "TcUnsSocket.h"
#include "TcCmdTransmitProxy.h"
#include "TcUnsThread.h"
#include "UnsRoadbaseS2EMgr.h"

class S2EProxyServer : public TcUnsThread
{
public:
    S2EProxyServer(void);
    virtual ~S2EProxyServer(void);

    int Init();
    void Uninit();

    void SetTimeout(int timeout);
    void SetConnectInterval(int interval);

private:
    virtual bool BeforeThreadStart();
    virtual bool AfterThreadStop();
    virtual int Thread();

    int Login();
    int Logout();
    int GetProxyS2E();

    int HandleCmd();

private:
    S2EProxyServer(const S2EProxyServer& p_objS2EProxyServer);
    S2EProxyServer& operator=(const S2EProxyServer& p_objS2EProxyServer);

private:
    TcUnsSocket					m_Socket;				    //连接socket
    TcInetAddr					m_AccessAddr;			    //服务器地址
    uint						m_nTimeout;				    //超时时间
    uint						m_nConnectInterval;		    //重连间隔
    TsLoginInfo					m_LoginInfo;			    //登录信息

    TcCmdTransmitProxy			m_CmdProxy;				//命令收发代理
    bool        				m_bConnected;		    //连接标记
    bool						m_bReady;				//就绪标记
    uint                        m_nSeq;                 //会话序号

    UnsBuffer                   m_unsBuff;              //消息缓存

    UnsRoadbaseS2EMgr           m_s2eMgr;               //路基转换器管理类
};

#endif //_S2E_PROXY_SERVER_H_