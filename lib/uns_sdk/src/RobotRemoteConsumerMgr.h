#ifndef _ROBOT_REMOTE_CONSUMER_MGR_H_
#define _ROBOT_REMOTE_CONSUMER_MGR_H_

#include "TcUnsThread.h"
#include "UsrDomain.h"
#include "IMediaSourceMgrV2.h"
#include "TcUnsSocket.h"
#include "RemoteConsumer.h"
#include "TcCmdTransmitProxy.h"

class RobotRemoteConsumerMgr : public TcUnsThread
{
private:
    RobotRemoteConsumerMgr();
public:
    static RobotRemoteConsumerMgr* GetInstance();
    virtual ~RobotRemoteConsumerMgr(void);

    void SetUnsAddr(const char* unsIP, const int unsPort);
    void SetUserInfo(const char* userID, const char* pwd, const char* robotID);
    void SetRobotInfo(const char* robotID, unsigned short cameraNum);
    void SetTimeout(int timeout);
    void SetConnectInterval(int interval);

    void SetMediaSourceMgr(PIMediaSourceMgrV2 pMediaSourceMgr);

    int StartTalkback(int channelID);
    int StopTalkback(int channelID);
private:
    virtual bool BeforeThreadStart();
    virtual bool AfterThreadStop();
    virtual int Thread();

    int Login();
    int Logout();

    int CreateDataChannel(TcUnsSocket& mediaSocket, const TcInetAddr& mediaServerAddr, unsigned short& dataChannelID);
    int StartLivePreview(const TsMediaSourceID& mediaSourceID, unsigned short dataChannelID);
    int StopLivePreview(const TsMediaSourceID& mediaSourceID);

    int CmdCommunicating(TcUnsSocket& p_socket, const char* reqCmd, unsigned short reqCmdLen, char* respCmd, unsigned short respCmdSize);

private:
    TcInetAddr			m_AccessAddr;			//服务器地址
    int					m_nTimeOut;				//超时时间
    int					m_nConnectInterval;		//重连间隔
    TsLoginInfo			m_LoginInfo;			//登录信息
    char			    m_sRobotID[ROBOT_ID_LEN];   //机器人ID
    unsigned short      m_nCameraNum;
    TcInetAddr			m_MediaAddr;			//流媒体地址
    uint                m_nSeq;                 //通信序列号

    TcUnsSocket			m_Socket;				//连接socket
    bool				m_bLogin;				//是否已登录
    TcCmdTransmitProxy	m_CmdProxy;				//消息发送代理

    //PIMediaSourceMgr	m_pMediaSourceMgr;
    PIMediaSourceMgrV2  m_pMediaSourceMgr;
    RemoteConsumer		m_arrConsumer[MAX_IPC_NUM];
};

typedef RobotRemoteConsumerMgr* PRobotRemoteConsumerMgr;

#endif // _ROBOT_REMOTE_CONSUMER_MGR_H_
