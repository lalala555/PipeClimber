#ifndef _UPLOAD_TOUR_REPORT_SESSION_H_
#define _UPLOAD_TOUR_REPORT_SESSION_H_

#include "UsrDomain.h"
#include "TcUnsSocket.h"
#include "TcUnsThread.h"
#include "UsrCommonConst.h"
#include <stdio.h>
#include "TcCmdTransmitProxy.h"

class UploadTourReportSession : public TcUnsThread
{
public:
	UploadTourReportSession(void);
	virtual ~UploadTourReportSession(void);

	void SetSocket(const TcUnsSocket& unsSocket);
	int SetReportFile(const char* reportFile, unsigned int& fileLen);
	void SetUploadCallback(funcCallbackFileTransfer cbFun, unsigned long dwUser);

private:
	virtual bool BeforeThreadStart();
	virtual bool AfterThreadStop();
	virtual int Thread();

    int UploadFile();

	void CallbackSendStatus(int status, uint recvLen, uint totalLen);

private:
	UploadTourReportSession(const UploadTourReportSession& p_objUploadTourReportSession);
	UploadTourReportSession& operator=(const UploadTourReportSession& p_objUploadTourReportSession);

private:
	TcUnsMutex					m_mutex;		//资源锁
	TcUnsSocket					m_Socket;		//连接socket
	TcCmdTransmitProxy			m_Proxy;		//发送代理

	funcCallbackFileTransfer	m_cbFunc;		//状态回调
	unsigned long				m_dwUser;		//回调用户数据

	FILE*						m_pf;
	unsigned int				m_nFileLen;		//文件长度
	unsigned int				m_nSendLen;		//已发送的长度
	char*						m_pszBuff;
	uint						m_nBuffSize;
};

#endif //_UPLOAD_TOUR_REPORT_SESSION_H_