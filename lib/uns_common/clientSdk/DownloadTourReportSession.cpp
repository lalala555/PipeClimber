#include "DownloadTourReportSession.h"
#include "USRError.h"
#include <memory.h>
#include "TcUnsTime.h"

DownloadTourReportSession::DownloadTourReportSession(void)
    : TcUnsThread("DownloadTourReportSession")
    , m_cbFunc(NULL)
    , m_dwUser(0)
    , m_pf(NULL)
    , m_pszBuff(NULL)
    , m_nRecvLen(0)
    , m_nBuffSize(FILE_BUFF_SIZE * 50)
{
}

DownloadTourReportSession::~DownloadTourReportSession(void)
{
    if (NULL != m_pszBuff)
    {
        delete [] m_pszBuff;
        m_pszBuff = NULL;
    }
}

void DownloadTourReportSession::SetSocket(const TcUnsSocket& unsSocket)
{
    m_Socket = unsSocket;
    m_Socket.SetSendBuffSize(m_nBuffSize);
}
int DownloadTourReportSession::SetReportFile(const char* reportFile, unsigned int fileLen, const char* savePath)
{
    if (NULL == reportFile || NULL == savePath)
        return USR_ERR_DVS_NOT_READY;

    if (NULL != m_pf)
        fclose(m_pf);

    char pathFile[MAX_FILE_PATH_LEN] = {0};
    sprintf(pathFile, "%s\\%s", savePath, reportFile);

    m_pf = fopen(pathFile, "wb");
    if (NULL == m_pf)
        return USR_ERR_FILE_OPEN_FAILED;

    m_nFileLen = fileLen;
    if (NULL == m_pszBuff)
        m_pszBuff = new char[m_nBuffSize];

    m_nRecvLen = 0;

    return USR_SUCCESS;
}
void DownloadTourReportSession::SetUploadCallback(funcCallbackFileTransfer cbFun, unsigned long dwUser)
{
    m_cbFunc = cbFun;
    m_dwUser = dwUser;
}

bool DownloadTourReportSession::BeforeThreadStart()
{
    m_nRecvTimeoutCount = 0;
    return TcUnsThread::BeforeThreadStart();
}
bool DownloadTourReportSession::AfterThreadStop()
{
    if (NULL != m_pf)
    {
        fclose(m_pf);
        m_pf = NULL;
    }
//	缓存空间在析构是释放，避免内存碎片
// 	if (NULL != m_pszBuff)
// 	{
// 		delete [] m_pszBuff;
// 		m_pszBuff = NULL;
// 	}
    m_Socket.Close();
    return TcUnsThread::AfterThreadStop();
}
int DownloadTourReportSession::Thread()
{
    //接收数据
    int nRecvLen = m_Socket.RecvTcp(m_pszBuff, m_nBuffSize, 5000);
    if (USR_SUCCESS > nRecvLen)
    {
        if (USR_ERR_NETWORKIO_RECV_TIMEOUT == nRecvLen)
        {
            if (m_nRecvTimeoutCount > 3)
            {
                CallbackSendStatus(USR_ERR_NETWORKIO_RECV_TIMEOUT, m_nRecvLen, m_nFileLen);
                return USR_ERR_NETWORKIO_RECV_TIMEOUT;
            }

            m_nRecvTimeoutCount++;
            return USR_SUCCESS;
        }

        CallbackSendStatus(nRecvLen, m_nRecvLen, m_nFileLen);
        return nRecvLen;
    }

    //写文件
    fwrite(m_pszBuff, 1, nRecvLen, m_pf);
    m_nRecvLen += nRecvLen;

    //反馈接收进度
    CallbackSendStatus(USR_SUCCESS, m_nRecvLen, m_nFileLen);

    //判断是否接收完成
    if (m_nRecvLen >= m_nFileLen)
    {
        if (NULL != m_pf)
        {
            fclose(m_pf);
            m_pf = NULL;
        }

        return USR_ERR_THREAD_STOP;
    }

    TcUnsTime::Wait(5);
    return USR_SUCCESS;
}

void DownloadTourReportSession::CallbackSendStatus(int status, uint recvLen, uint totalLen)
{
    if (NULL == m_cbFunc)
        return ;

    m_cbFunc(status, recvLen, totalLen, m_dwUser);
}