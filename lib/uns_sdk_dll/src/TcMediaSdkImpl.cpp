#include "TcMediaSdkImpl.h"
#include "TcLivePreviewImpl.h"
#include "TcRecordRetrievalImpl.h"
#include "USRError.h"
#include "TcCmdTransmitProxy.h"
#include <memory.h>
#include <stdio.h>
#include "TsUnsCommand.h"
#include "CommandConst.h"
#include "BaseLogger.h"
TcMediaSdkImpl::TcMediaSdkImpl()
	:m_nTimeOut(5000)
	,m_nMediaPort(0)
	,m_pszRecvBuff(NULL)
	,m_nRecvBuffSize(0)
	,m_bAlreadySetNoBlockForEpoll(false)
	,m_nRecvDataLen(0)
	,m_nBuffPos(0)
    ,m_nSeq(0)
{
	memset(&m_LoginInfo, 0, sizeof(TsLoginInfo));
	memset(&m_PacketHead, 0, sizeof(TsPacketHead));
}

TcMediaSdkImpl::~TcMediaSdkImpl(void)
{
	if (NULL != m_pszRecvBuff)
	{
		delete [] m_pszRecvBuff;
		m_pszRecvBuff = NULL;
		m_nRecvBuffSize = 0;
	}
}

void TcMediaSdkImpl::SetUnsAddr(const char* unsIP, const int unsPort)
{
	m_AccessAddr.SetIP(unsIP);
	m_AccessAddr.SetPORT(unsPort);
}
void TcMediaSdkImpl::SetLoginUser(const char* userID, const char* pwd)
{
	if (NULL == userID || NULL == pwd)
		return ;

	if (strlen(userID) >= MAX_USER_ID_LEN || strlen(pwd) >= MAX_PWD_LEN)
		return ;

	strcpy(m_LoginInfo.sUser, userID);
	strcpy(m_LoginInfo.sPwd, pwd);
	m_LoginInfo.nDvsType = ENM_MEDIA_CONSUMER;
}

void TcMediaSdkImpl::SetTimeout(int timeout)
{
	m_nTimeOut = timeout;
}

void TcMediaSdkImpl::SetCacheBufferSize(unsigned int buffSize)
{
	if (NULL != m_pszRecvBuff)
	{
		delete [] m_pszRecvBuff;
	}

	m_pszRecvBuff = new char[buffSize];
	m_nRecvBuffSize = buffSize;
}

int TcMediaSdkImpl::StartLivePreview(const char* robotID, unsigned short channelID, unsigned short streamID)
{
	return USR_ERR_SYS_NOT_SUPPORT;
}
void TcMediaSdkImpl::StopLivePreview()
{
}
int TcMediaSdkImpl::StartStorageRetrieval(const TsRetrievalInfo& retrievalInfo, bool skipSpace, unsigned int& recordBeginTime)
{
	return USR_ERR_SYS_NOT_SUPPORT;
}
void TcMediaSdkImpl::StopStorageRetrieval()
{
}

int TcMediaSdkImpl::Open()
{
	TcUnsSocket tcSocket;
	int nRet = Login(tcSocket);
	if (USR_SUCCESS != nRet)
		return nRet;

	//getmediaport
	TcInetAddr tcMediaServerAddr;

	//createDataChannel
	tcMediaServerAddr.SetIP(m_AccessAddr.GetIP());
	tcMediaServerAddr.SetPORT(m_nMediaPort);

	unsigned short nDataChannelID = 0;
	nRet = CreateDataChannel(m_MediaSocket, tcMediaServerAddr, nDataChannelID);
	if ( USR_SUCCESS != nRet )
	{
		Logout(tcSocket);
		return nRet;
	}

	//requestMedia
	m_PacketHead.nPayloadLen = 0;
	m_nRecvDataLen = 0;
	m_nBuffPos = 0;
	nRet = RequestMedia(tcSocket, nDataChannelID);
	if ( USR_SUCCESS != nRet )
	{
		m_MediaSocket.Close();
		Logout(tcSocket);
		return nRet;
	}
    m_MediaSocket.SetRecvBuffSize(CACHE_1M);

	//loginout
	Logout(tcSocket);

	if (NULL == m_pszRecvBuff)
	{
		m_pszRecvBuff = new char[CACHE_1M];
		m_nRecvBuffSize = CACHE_1M;
	}

	return USR_SUCCESS;
}
void TcMediaSdkImpl::Close()
{
	//login
	TcUnsSocket tcSocket;
	int nRet = Login(tcSocket);
	if (USR_SUCCESS != nRet)
	{
		m_MediaSocket.Close();
		return ;
	}

	//CloseMedia
	CloseMedia(tcSocket);
	m_MediaSocket.Close();
	m_nRecvDataLen = 0;
	m_nBuffPos = 0;
	m_PacketHead.nPayloadLen = 0;

	//logout
	Logout(tcSocket);
}

int TcMediaSdkImpl::StartAudio()
{
	return USR_ERR_SYS_NOT_READY;
}
int TcMediaSdkImpl::StopAudio()
{
	return USR_ERR_SYS_NOT_READY;
}

int TcMediaSdkImpl::RetrievalCtrl(TeRetrievalCtrlType retrievalCtrlType, double ctrlParam)
{
	return USR_ERR_SYS_NOT_SUPPORT;
}

int TcMediaSdkImpl::Login(TcUnsSocket& tcSocket)
{
	int nRet = tcSocket.Open();
	if ( USR_SUCCESS != nRet)
		return nRet;

	nRet = tcSocket.Connect(m_AccessAddr.GetIP(), m_AccessAddr.GetPORT(), m_nTimeOut);
	if ( USR_SUCCESS != nRet)
	{
		tcSocket.Close();
		return nRet;
	}

	TsLoginRequestCmd reqCmd(m_nSeq++);
	reqCmd.SetCmdParam(m_LoginInfo);

	TcCmdTransmitProxy cmdProxy;
    cmdProxy.SetSocket(&tcSocket);

    TsLoginResponseCmd respCmd(0);
    nRet = cmdProxy.SendAndRecvSimple((const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd), m_nTimeOut);
	if ( USR_SUCCESS != nRet)
	{
		tcSocket.Close();
		return nRet;
	}

	m_nMediaPort = respCmd.nMediaPort;
	return USR_SUCCESS;
}

int TcMediaSdkImpl::Logout(TcUnsSocket& tcSocket)
{
	TsSimpleRequestCmd reqCmd;
	reqCmd.SetCmdParam(CST_CMD_LOGOUT, m_nSeq++);

	TcCmdTransmitProxy cmdProxy;
    cmdProxy.SetSocket(&tcSocket);

    TsSimpleResponseCmd respCmd;
	int nRet = cmdProxy.SendAndRecvSimple((const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd), m_nTimeOut);
	if ( USR_SUCCESS != nRet)
	{
		tcSocket.Close();
		return nRet;
	}
	return USR_SUCCESS;
}

int TcMediaSdkImpl::CreateDataChannel(TcUnsSocket& mediaSocket, const TcInetAddr& mediaServerAddr, unsigned short& dataChannelID)
{
	int nRet = mediaSocket.Open();
	if ( USR_SUCCESS != nRet)
		return nRet;

	nRet = mediaSocket.Connect(mediaServerAddr.GetIP(), mediaServerAddr.GetPORT(), m_nTimeOut);
	if ( USR_SUCCESS != nRet)
	{
		mediaSocket.Close();
		return nRet;
	}

	TsSimpleRequestCmd reqCmd;
	reqCmd.SetCmdParam(CST_CMD_CREATE_DATA_CHANNEL, m_nSeq++);

	TcCmdTransmitProxy cmdProxy;
    cmdProxy.SetSocket(&mediaSocket);

    TsCreateDataChannelResponseCmd respCmd(0);
	nRet = cmdProxy.SendAndRecvSimple((const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd), m_nTimeOut);
	if ( USR_SUCCESS != nRet)
	{
		mediaSocket.Close();
		return nRet;
	}
    int nRecvBuffSize = m_MediaSocket.GetRecvBuffSize();
	dataChannelID = respCmd.nDataChannelID;
	mediaSocket.SetRecvBuffSize(CACHE_1M);
    int nRecvBuffSize2 = m_MediaSocket.GetRecvBuffSize();

	return USR_SUCCESS;
}

int TcMediaSdkImpl::Read(TsMediaFrame& mediaFrame, bool useEpoll, bool isFirst, int timeout)
{
	if (true == useEpoll && false == m_bAlreadySetNoBlockForEpoll)
	{
		m_MediaSocket.SetNonBlocking(true);
		m_bAlreadySetNoBlockForEpoll = true;
	}

	while(true)
	{
		int nExpectRecvLen = 0;
		int nConsumeLen = 0;
		int nRet = ParsePacketHead(m_pszRecvBuff + m_nBuffPos, m_nRecvDataLen, nConsumeLen);
		m_nBuffPos += nConsumeLen;
		m_nRecvDataLen -= nConsumeLen;

		if (USR_SUCCESS == nRet)
		{
			if ( ENM_PACKET_PAYLOAD_CMD == m_PacketHead.uPayloadType)
			{
				nRet = ParseCmd(m_pszRecvBuff + m_nBuffPos, m_nRecvDataLen, nConsumeLen);
			}
			else
			{
				nRet = ParseFrame(mediaFrame, m_pszRecvBuff + m_nBuffPos, m_nRecvDataLen, nConsumeLen);
			}
			//统一上面两处分支的处理逻辑，减少重复代码
			if (USR_ERR_SYS_NOT_READY != nRet)
			{
				m_nBuffPos += nConsumeLen;
				m_nRecvDataLen -= nConsumeLen;
				m_PacketHead.nPayloadLen = 0;
				return nRet;
			}
			nExpectRecvLen = m_PacketHead.nPayloadLen - m_nRecvDataLen;
		}
		else
		{
			nExpectRecvLen = CST_PACKET_HEAD_LEN - m_nRecvDataLen;
		}

		//recv
		char* pBuff = m_pszRecvBuff + m_nBuffPos + m_nRecvDataLen;
		int nBuffSize = m_nRecvBuffSize - m_nRecvDataLen - m_nBuffPos;

		if (nBuffSize < nExpectRecvLen)//末尾剩余空间不足
		{
			if (m_nRecvBuffSize - m_nRecvDataLen < nExpectRecvLen)//RecvBuff中所有的空闲空间不足
			{
				int reallocLen = m_nRecvDataLen + nExpectRecvLen + 1024;

				//重新分配空间
				char* szFrameBuffer = new char[reallocLen];
				memcpy(szFrameBuffer, pBuff, m_nRecvDataLen);

				//释放原有空间
				delete []m_pszRecvBuff;

				m_pszRecvBuff = szFrameBuffer;
				m_nRecvBuffSize = reallocLen;
			}
			else
			{
				memmove(m_pszRecvBuff, m_pszRecvBuff + m_nBuffPos, m_nRecvDataLen);
			}

			//重新定位写入位置
			m_nBuffPos = 0;
			pBuff = m_pszRecvBuff + m_nBuffPos + m_nRecvDataLen;
			nBuffSize = m_nRecvBuffSize - m_nRecvDataLen - m_nBuffPos;
		}

		int nTotalRecvLen = 0;
		do
		{
            //int nRecvBuffSize = m_MediaSocket.GetRecvBuffSize();
			int actualRecvLen = m_MediaSocket.RecvTcp(pBuff, nBuffSize, timeout, useEpoll);
			if(actualRecvLen < 0 )
				return actualRecvLen;

			m_nRecvDataLen += actualRecvLen;
			nTotalRecvLen += actualRecvLen;
			pBuff += actualRecvLen;
			nBuffSize -= actualRecvLen;
		}while(nTotalRecvLen < nExpectRecvLen);
	}

	return USR_SUCCESS;
}

int TcMediaSdkImpl::ParsePacketHead(char* pszData, int dataLen, int& consumeLen)
{
	consumeLen = 0;
	if (m_PacketHead.nPayloadLen > 0)//已经解析后，不再解析
		return USR_SUCCESS;

	const char cMagicCodeBegin = 0xAA; //魔法码的第一个字节
	int nDataLen = dataLen;
	unsigned short *pMagicCode = NULL;
	while(nDataLen >= CST_PACKET_HEAD_LEN)
	{
		pMagicCode = (unsigned short *)(pszData + consumeLen);
		if (CST_MAGIC_CODE == *pMagicCode)
		{
			memcpy(&m_PacketHead, pszData + consumeLen, CST_PACKET_HEAD_LEN);
			if (m_PacketHead.nPayloadLen > 200000)
			{
				printf("%s line %d, %p \n", __FUNCTION__, __LINE__, this);
			}
			consumeLen += CST_PACKET_HEAD_LEN;
			return USR_SUCCESS;
        }

		consumeLen++;
		nDataLen--;
    }
    if(dataLen > CST_PACKET_HEAD_LEN)
        MediaInfo("%s/%d/%d LiveView ParsePacketHead failed:%d\n", tsMediaSourceID.sRobotID, tsMediaSourceID.nChannelID, tsMediaSourceID.nStreamID);
	return USR_ERR_SYS_NOT_READY;
}

int TcMediaSdkImpl::ParseFrame(TsMediaFrame& mediaFrame, char* pszData, int dataLen, int& consumeLen)
{
	consumeLen = 0;
	if (dataLen < m_PacketHead.nPayloadLen)
		return USR_ERR_SYS_NOT_READY;

	memcpy(&(mediaFrame.tsMediaFrameHead), pszData, CST_MEDIA_FRAME_HEAD_LEN);
	mediaFrame.pszData = pszData + CST_MEDIA_FRAME_HEAD_LEN;

	consumeLen = m_PacketHead.nPayloadLen;
	return USR_SUCCESS;
}

int TcMediaSdkImpl::ParseCmd(char* pszData, int dataLen, int& consumeLen)
{
	consumeLen = 0;
	if (dataLen < m_PacketHead.nPayloadLen)
		return USR_ERR_SYS_NOT_READY;

	consumeLen = m_PacketHead.nPayloadLen;

// 	TsCommandHead* pCmdHead = (TsCommandHead*)pszData;
// 	if (CST_CMD_RETRIEVAL_STATUS == pCmdHead->nCommandID)
// 	{
// 		TsRetrievalStatusCmd* pCmd = (TsRetrievalStatusCmd*)pszData;
// 		return pCmd->nRetrievalStatus;
// 	}
	return USR_SUCCESS;
}

SOCKETHANDLE TcMediaSdkImpl::GetSocketHandle()
{
	return m_MediaSocket.GetSocket();
}
int TcMediaSdkImpl::SetSocketBufferSize(int buffSize)
{
    if (!m_MediaSocket.SetRecvBuffSize(buffSize))
        return USR_ERR_SYS_NOT_READY;
	return USR_SUCCESS;
}
