#ifndef _DOWNLOAD_TOUR_REPORT_SESSION_H_
#define _DOWNLOAD_TOUR_REPORT_SESSION_H_

#include "UsrDomain.h"
#include "TcUnsSocket.h"
#include "TcUnsThread.h"
#include "UsrCommonConst.h"
#include <stdio.h>
#include "TcCmdTransmitProxy.h"

class DownloadTourReportSession : public TcUnsThread
{
public:
    DownloadTourReportSession(void);
    virtual ~DownloadTourReportSession(void);

    void SetSocket(const TcUnsSocket& unsSocket);
    int SetReportFile(const char* reportFile, uint fileLen, const char* savePath);
    void SetUploadCallback(funcCallbackFileTransfer cbFun, unsigned long dwUser);

private:
    virtual bool BeforeThreadStart();
    virtual bool AfterThreadStop();
    virtual int Thread();

    void CallbackSendStatus(int status, uint recvLen, uint totalLen);

private:
    DownloadTourReportSession(const DownloadTourReportSession& p_objDownloadTourReportSession);
    DownloadTourReportSession& operator=(const DownloadTourReportSession& p_objDownloadTourReportSession);

private:
    TcUnsMutex					m_mutex;		//资源锁
    TcUnsSocket					m_Socket;		//连接socket

    funcCallbackFileTransfer	m_cbFunc;		//状态回调
    unsigned long				m_dwUser;		//回调用户数据

    FILE*						m_pf;
    unsigned int				m_nFileLen;		//文件长度
    unsigned int				m_nRecvLen;		//已发送的长度
    char*						m_pszBuff;
    uint						m_nBuffSize;
    int                         m_nRecvTimeoutCount;
};

#endif //_DOWNLOAD_TOUR_REPORT_SESSION_H_