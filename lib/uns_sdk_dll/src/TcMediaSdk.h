#ifndef _TC_MEDIA_SDK_H_
#define _TC_MEDIA_SDK_H_

#include "SocketConst.h"
#include "UsrDomain.h"

class TcMediaSdkImpl;

class __declspec(dllexport) TcMediaSdk
{
public:
	TcMediaSdk(const TeMediaSdkType sdkType);
	virtual ~TcMediaSdk(void);

	/************************************************************************
	概述：设置节点服务器地址
	输入：
		unsIP，服务器IP
		unsPort，服务端口
	************************************************************************/
	void SetUnsAddr(const char* unsIP, const int unsPort);
	
	/************************************************************************
	概述：设置登录用户信息
	输入：
		name，用户名
		pwd，密码
	************************************************************************/
	void SetLoginUser(const char* name, const char* pwd);

	/************************************************************************
	概述：设置连接超时时间
	输入：
		timeout，超时时间，单位：毫秒
	************************************************************************/
	void SetTimeout(int timeout);

	/************************************************************************
	概述：设置接收缓存
	输入：
		buffSize，缓存大小，实时预览默认1M，录像回放默认2M
	说明：
		在open之前调用
	************************************************************************/
	void SetCacheBufferSize(unsigned int buffSize);
	
	/************************************************************************
	概述：设置流媒体通道
	输入：
		robotID，机器人ID
		channelID，视频通道ID
		streamID，流ID，0表示主码流， 1表示字码流
	************************************************************************/
	int StartLivePreview(const char* robotID, unsigned short channelID, unsigned short streamID);
	void StopLivePreview();

	int StartStorageRetrieval(const TsRetrievalInfo& retrievalInfo, bool skipSpace, unsigned int& recordBeginTime);
	void StopStorageRetrieval();

	int StartAudio();
	int StopAudio();

	/************************************************************************
	概述：录像回放控制
	输入：
		retrievalType，控制类型
		param，数据发送速度,取值说明如下：
               +--------------------------------+------------------+
			   |       retrievalType取值        |   param值的意义  |
			   +--------------------------------+------------------+
			   | ENM_RETRIEVAL_NEXT_FRAME       | 回放速度         |
			   +--------------------------------+------------------+
			   | ENM_RETRIEVAL_NEXT_I_FRAME     | 回放速度         |
			   +--------------------------------+------------------+
			   | ENM_RETRIEVAL_PREVIOUS_I_FRAME | 回放速度         |
			   +--------------------------------+------------------+
			   | ENM_RETRIEVAL_LOCATE           | 时间点，精确到秒 |
			   +--------------------------------+------------------+
               | ENM_RETRIEVAL_PAUSE            | 无               |
               +--------------------------------+------------------+
			   回放速度：慢播(0.0< && <1.0)、快进( >1.0)、快退(<0.0)、正常播放(==1.0)，单帧播放(==0.0)
	************************************************************************/
	int RetrievalCtrl(TeRetrievalCtrlType retrievalCtrlType, double ctrlParam = 0.0);

	int Read(TsMediaFrame& mediaFrame, bool useEpoll = false, bool isFirst = true, int timeout = 500);


	SOCKETHANDLE GetSocketHandle();
	int SetSocketBufferSize(int buffSize);


private:
	TcMediaSdk(const TcMediaSdk& p_objTcMediaSdk);
	TcMediaSdk& operator=(const TcMediaSdk& p_objTcMediaSdk);

private:
	TcMediaSdkImpl*		pMediaSdkImpl;
};

#endif //_TC_MEDIA_SDK_H_