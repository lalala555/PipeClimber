// #ifndef _TC_UPGRADE_SDK_IMPL_H_
// #define _TC_UPGRADE_SDK_IMPL_H_
// 
// #include "TcInetAddr.h"
// #include "UsrDomain.h"
// #include "TsUnsCommand.h"
// #include "TcUnsSocket.h"
// #include "TcUnsThread.h"
// #include "TcCmdTransmitProxy.h"
// #include "TsFileSlipHead.h"
// #include <stdio.h>
// 
// class TcUpgradeSdkImpl : public TcUnsThread
// {
// public:
// 	TcUpgradeSdkImpl();
// 	virtual ~TcUpgradeSdkImpl(void);
// 
// 	void SetUnsAddr(const char* unsIP, const int unsPort);
// 	void SetUserInfo(const char* name, const char* pwd);
// 	void SetTimeout(int timeout);
// 
// //	void SetUpdateStatusMsgListener(TcMessageListener* msgListener);
// 
// 	int StartUpdate(const char* upgradeFile, unsigned short dvsType, const char* robotID);
// 
// 	int StopUpdate();
// 
// protected:
// 	int LoadUpgradeFile(const char* upgradeFile);
// 	void UnloadUpgradeFile();
// 
//  	int Login(TcUnsSocket& tcSocket);
//  	int Logout(TcUnsSocket& tcSocket);
//  
//  	int CreateDataChannel(TcUnsSocket& tcSocket, const TcInetAddr& mediaServerAddr, unsigned short& dataChannelID);
// 
// 	int RequestUpgrade(TcUnsSocket& tcSocket, unsigned short dvsType, unsigned short dataChannelID, const char* robotID);
// 	int CloseMedia(TcUnsSocket& tcSocket);
// 
// private:
// 	virtual bool AfterThreadStop();
// 
// 	virtual int Thread();
// 
// 	int RecvUpgradeStatus();
// 	int UploadFile();
// 
// 	int SendFileData(const TsFileSlipHead& fileHead, const char* fileData);
// 	int SendCmd(const char* cmd, unsigned int cmdLine);
// 	int Sendv(iovec* dataList, int listCnt);
// 
// 	void HandleUpgradeStatus();
// 
// private:
// 	TcUpgradeSdkImpl(const TcUpgradeSdkImpl& p_objTcUpgradeSdkImpl);
// 	TcUpgradeSdkImpl& operator=(const TcUpgradeSdkImpl& p_objTcUpgradeSdkImpl);
// 
// private:
//  	TcInetAddr			tcAccessAddr;	//服务器地址
//  	int					nTimeOut;		//超时时间，单位毫秒
//  	TsLoginInfo			tsLoginInfo;	//用户信息
// 	int					nMediaPort;		//媒体端口，登录时返回
// 
// //	TcMessageListener*	pMsgListener;	//升级状态消息监听器
// 
//  	TcUnsSocket			tcMediaSocket;	//传送文件使用的socket
// 	TcCmdTransmitProxy	cmdProxy;
// 
// 	FILE*				pf;				//升级文件句柄
// 	char				sFileName[MAX_FILE_NAME_LEN];		//文件名称
// 	unsigned int		nFileSize;		//升级文件大小
// 	char				sDataBuff[CACHE_1M];
// 	unsigned int		nUploadLen;		//已上传文件的长度
// 
// 	TsPacketHead		tsPacketHead;		//包头
// 	TsFileSlipHead		tsFileSlipHead;		//文件分片头
// 
// 
// 	TsDvsUpgradeStatusCmd tsUpgradeStatusCmd;
// };
// 
// #endif //_TC_UPGRADE_SDK_IMPL_H_