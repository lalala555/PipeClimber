#include "UploadTourReportSession.h"
#include "USRError.h"
#include <memory.h>
#include "TcUnsTime.h"

UploadTourReportSession::UploadTourReportSession(void)
	:TcUnsThread("UploadTourReportSession")
	,m_cbFunc(NULL)
	,m_dwUser(0)
	,m_pf(NULL)
	,m_pszBuff(NULL)
	,m_nSendLen(0)
	,m_nBuffSize(FILE_BUFF_SIZE * 50)
{
}

UploadTourReportSession::~UploadTourReportSession(void)
{
	if (NULL != m_pszBuff)
	{
		delete [] m_pszBuff;
		m_pszBuff = NULL;
	}
}

void UploadTourReportSession::SetSocket(const TcUnsSocket& unsSocket)
{
	m_Socket = unsSocket;
	m_Socket.SetSendBuffSize(m_nBuffSize);
	m_Proxy.SetSocket(&m_Socket);
}
int UploadTourReportSession::SetReportFile(const char* reportFile, unsigned int& fileLen)
{
	if (NULL != m_pf)
		fclose(m_pf);

	m_pf = fopen(reportFile, "rb");
	if (NULL == m_pf)
		return USR_ERR_FILE_OPEN_FAILED;

	fseek(m_pf, 0, SEEK_END);
	m_nFileLen = ftell(m_pf);
	fileLen = m_nFileLen;
	fseek(m_pf, 0, SEEK_SET);

	if (NULL == m_pszBuff)
		m_pszBuff = new char[m_nBuffSize];

	m_nSendLen = 0;

	return USR_SUCCESS;
}
void UploadTourReportSession::SetUploadCallback(funcCallbackFileTransfer cbFun, unsigned long dwUser)
{
	m_cbFunc = cbFun;
	m_dwUser = dwUser;
}

bool UploadTourReportSession::BeforeThreadStart()
{
	return TcUnsThread::BeforeThreadStart();
}
bool UploadTourReportSession::AfterThreadStop()
{
	if (NULL != m_pf)
	{
		fclose(m_pf);
		m_pf = NULL;
	}

	m_Socket.Close();
	return TcUnsThread::AfterThreadStop();
}
int UploadTourReportSession::Thread()
{
    int nRet = UploadFile();
    if ( USR_SUCCESS != nRet)
    {
        if (NULL != m_pf)
        {
            fclose(m_pf);
            m_pf = NULL;
        }
        CallbackSendStatus(nRet, m_nSendLen, m_nFileLen);
    	return nRet;
    }

	//更新发送状态
	if (m_nSendLen >= m_nFileLen)
	{
        if (NULL != m_pf)
        {
            fclose(m_pf);
            m_pf = NULL;
        }
        CallbackSendStatus(USR_SUCCESS, m_nSendLen, m_nFileLen);
		return USR_ERR_THREAD_STOP;
	}

    CallbackSendStatus(USR_SUCCESS, m_nSendLen, m_nFileLen);
	TcUnsTime::Wait(5);
	return USR_SUCCESS;
}

int UploadTourReportSession::UploadFile()
{
    //计算文件剩余长度
    unsigned int nLeftLen = m_nFileLen - m_nSendLen;

    //计算从文件读取数据的长度
    unsigned int nReadCount = nLeftLen > m_nBuffSize ? m_nBuffSize : nLeftLen;
    unsigned int nReadLen = fread(m_pszBuff, 1, nReadCount, m_pf);
    if (nReadLen == 0 || nReadLen > nReadCount)
    {
        return USR_ERR_FILE_READ_FAILED;
    }

    //发送读取的数据
    int nRet = m_Proxy.SendData(m_pszBuff, nReadLen, 5000);
    if ( USR_SUCCESS != nRet)
    {
        return nRet;
    }
    m_nSendLen += nReadLen;

    return USR_SUCCESS;
}

void UploadTourReportSession::CallbackSendStatus(int status, uint recvLen, uint totalLen)
{
	if (NULL == m_cbFunc)
		return ;

	m_cbFunc(status, recvLen, totalLen, m_dwUser);
}