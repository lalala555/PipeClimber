//#ifndef _TC_UPGRADE_SDK_H_
//#define _TC_UPGRADE_SDK_H_
//
//class TcUpgradeSdkImpl;
//
//class __declspec(dllexport) TcUpgradeSdk
//{
//public:
//	TcUpgradeSdk(void);
//	virtual ~TcUpgradeSdk(void);
//
//	/************************************************************************
//	概述：设置节点服务器地址
//	输入：
//		unsIP，服务器IP
//		unsPort，服务端口
//	************************************************************************/
//	void SetUnsAddr(const char* unsIP, const int unsPort);
//	
//	/************************************************************************
//	概述：设置登录用户信息
//	输入：
//		name，用户名
//		pwd，密码
//	************************************************************************/
//	void SetUserInfo(const char* name, const char* pwd);
//
//	/************************************************************************
//	概述：设置连接超时时间
//	输入：
//		timeout，超时时间，单位：毫秒
//	************************************************************************/
//	void SetTimeout(int timeout);
//
//	/************************************************************************
//	概述：设置升级状态消息监听
//	输入：
//		msgListener，升级状态的消息监听者
//	************************************************************************/
////	void SetUpdateStatusCallback(TcMessageListener* msgListener);
//	
//	/************************************************************************
//	概述：启动升级
//	输入：
//		dvsType，升级类型，见TeDvsType
//		upgradeFile，升级文件，带全路径
//		robotID，	机器人ID，升级类型为机器人时生效
//	************************************************************************/
//	int StartUpdate(const char* upgradeFile, unsigned short dvsType, const char* robotID = 0);
//
//	/************************************************************************
//	概述：异常终止升级
//	说明：
//		1、正常升级中，不需要调用该接口；
//		2、升级过程中，调用该接口会终止当前正在进行的升级。
//	************************************************************************/
//	int StopUpdate();
//	
//private:
//	TcUpgradeSdk(const TcUpgradeSdk& p_objTcUpgradeSdk);
//	TcUpgradeSdk& operator=(const TcUpgradeSdk& p_objTcUpgradeSdk);
//
//private:
//	TcUpgradeSdkImpl*		pUpgradeSdkImpl;
//};
//
//#endif //_TC_UPGRADE_SDK_H_