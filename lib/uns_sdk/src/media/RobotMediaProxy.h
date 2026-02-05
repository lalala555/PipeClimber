#ifndef _ROBOT_MEDIA_PROXY_H_
#define _ROBOT_MEDIA_PROXY_H_

#include "TcUnsMutex.h"
#include "UsrDomain.h"
#include "TcUnsSocket.h"
#include "TcCmdTransmitProxy.h"

class RobotMediaProxy
{
private:
    RobotMediaProxy();
public:
    static RobotMediaProxy* GetInstance();
    virtual ~RobotMediaProxy(void);

    void SetUnsAddr(const char* unsIP, const int unsPort);
    void SetUserInfo(const char* userID, const char* pwd, const char* robotID);
    void SetTimeout(int timeout);
    void SetMediaChannel(const TsMediaChannelInfo& channelInfo);
    int Snapshot(ushort channelID, ushort streamID, TsMediaFrame& mediaFrame, unsigned short timeout);
    int StartMediaProxy();
    int StopMediaProxy();
    bool IsOpen();
private:
    int Login();
    int Logout();

private:
    TcInetAddr			m_AccessAddr;			//服务器地址
    int					m_nTimeOut;				//超时时间
    int					m_nConnectInterval;		//重连间隔
    TsLoginInfo			m_LoginInfo;			//登录信息
    TcInetAddr			m_MediaAddr;			//流媒体地址
    uint                m_nSeq;                 //通信序列号

    TcUnsSocket			m_Socket;				//连接socket
    TcCmdTransmitProxy	m_CmdProxy;				//消息发送代理


    TsMediaChannelInfo  m_MediaChannelInfo;
    char*				m_pszFrameData;
    uint				m_nBuffSize;
    TcUnsMutex			m_mutex;
    bool                m_bOpen;
};

typedef RobotMediaProxy* PRobotMediaProxy;

#endif // _ROBOT_MEDIA_PROXY_H_
