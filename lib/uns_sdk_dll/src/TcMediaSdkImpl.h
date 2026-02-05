#ifndef _TC_MEDIA_SDK_IMPL_H_
#define _TC_MEDIA_SDK_IMPL_H_

#include "TcInetAddr.h"
#include "UsrDomain.h"
#include "TcUnsSocket.h"
#include "UsrCommonConst.h"
#include "TsUnsCommand.h"

class TcMediaSdkImpl
{
public:
	TcMediaSdkImpl();
	virtual ~TcMediaSdkImpl(void);

	void SetUnsAddr(const char* unsIP, const int unsPort);
	void SetLoginUser(const char* userID, const char* pwd);
	void SetTimeout(int timeout);

	void SetCacheBufferSize(unsigned int buffSize);

	virtual int StartLivePreview(const char* robotID, unsigned short channelID, unsigned short streamID);
	virtual void StopLivePreview();

	virtual int StartStorageRetrieval(const TsRetrievalInfo& retrievalInfo, bool skipSpace, unsigned int& recordBeginTime);
	virtual void StopStorageRetrieval();

	virtual int StartAudio();
	virtual int StopAudio();

	virtual int RetrievalCtrl(TeRetrievalCtrlType retrievalCtrlType, double ctrlParam);

	virtual int Read(TsMediaFrame& mediaFrame, bool useEpoll = false, bool isFirst = true, int timeout = 500);

	virtual SOCKETHANDLE GetSocketHandle();
	virtual int SetSocketBufferSize(int buffSize);

protected:
	int Open();
	void Close();

	int Login(TcUnsSocket& tcSocket);
	int Logout(TcUnsSocket& tcSocket);

	virtual int RequestMedia(TcUnsSocket& tcSocket, unsigned short dataChannelID) = 0;
	virtual int CloseMedia(TcUnsSocket& tcSocket) = 0;

	int CreateDataChannel(TcUnsSocket& tcSocket, const TcInetAddr& mediaServerAddr, unsigned short& dataChannelID);

	int ParsePacketHead(char* pszData, int dataLen, int& consumeLen);
	int ParseFrame(TsMediaFrame& mediaFrame, char* pszData, int dataLen, int& consumeLen);
	int ParseCmd(char* pszData, int dataLen, int& consumeLen);

private:
	TcMediaSdkImpl(const TcMediaSdkImpl& p_objTcMediaSdkImpl);
	TcMediaSdkImpl& operator=(const TcMediaSdkImpl& p_objTcMediaSdkImpl);

protected: 
	TcInetAddr			m_AccessAddr;
	int					m_nTimeOut;
	TsLoginInfo			m_LoginInfo;
    int					m_nMediaPort;		//媒体服务端口，登录时服务器放回

    TsMediaSourceID		tsMediaSourceID;

	TcUnsSocket			m_MediaSocket;
    uint                m_nSeq;

	char*				m_pszRecvBuff;		//数据接收缓存
	int					m_nRecvBuffSize;	//接收缓存的大小


	bool				m_bAlreadySetNoBlockForEpoll;

	TsPacketHead		m_PacketHead;

	int					m_nRecvDataLen;		//接收到的数据长度
	int					m_nBuffPos;			//
};

#endif //_TC_MEDIA_SDK_IMPL_H_