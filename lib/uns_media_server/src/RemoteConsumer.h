#ifndef _REMOTE_CONSUMER_H_
#define _REMOTE_CONSUMER_H_

#include "TcUnsSocket.h"
#include "IMediaConsumer.h"
#include "UsrDomain.h"
#include "TsUnsCommand.h"
#include "ProxyThread.h"

class RemoteConsumer : public IMediaConsumer
{
public:
	RemoteConsumer();
	virtual ~RemoteConsumer(void);

	RemoteConsumer(const RemoteConsumer& p_objRemoteConsumer);
	RemoteConsumer& operator=(const RemoteConsumer& p_objRemoteConsumer);

	//设置Transfer，如果Transfer为空则返回失败
	int SetSocket(const TcUnsSocket& connectSocket);
    TcUnsSocket& GetSocket();

    int StartTalkback();
    int StopTalkback();

	virtual void Reset();

	//检测超时的无效消费者
    //bool IsConsumeTimeOut(/*const INT64& p_nSystemTime*/);
	
	//消费视频流数据
	void Consume(const TsMediaFrame* pmediaFrame);

private:
    void InitCacheBuff(uint dataLen);
    void CacheData(const char* data, int dataLen);
    void ResetCacheBuff();
    int SendCacheData();

private:
    static int CallbackTalkback(ulong dwUser);
    int Talkback();


    int Read(TsMediaFrame& audioFrame, bool useEpoll, int timeout);
    int ParsePacketHead(char* pszData, int dataLen, int& consumeLen);
    int ParseFrame(TsMediaFrame& mediaFrame, char* pszData, int dataLen, int& consumeLen);


private:
	TcUnsSocket			tcSocket;	//用于发流和接收控制命令的Transfer
	TsPacketHead		tsPacketHead;
    char                m_szAbbr[64];//缩写

    char*               m_szCacheBuff;      //数据没有发送完的缓存
    int                 m_nCacheSize;       //数据缓存大小
    int                 m_nCacheDataLen;    //缓存数据长度
    int                 m_nCachePos;        //缓存数据起始位

    PProxyThread        m_proxyThread;  //对讲数据接收线程
    TsPacketHead		m_PacketHead;
    char*				m_pszRecvBuff;		//数据接收缓存
    int					m_nRecvBuffSize;	//接收缓存的大小
    int					m_nRecvDataLen;		//接收到的数据长度
    int					m_nBuffPos;			//
};
typedef RemoteConsumer* PRemoteConsumer;

#endif // _REMOTE_CONSUMER_H_
