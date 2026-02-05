#include "ClientChannelStorageRetrieval.h"
#include "USRError.h"
#include "UsrCommonConst.h"
#include "TsUnsCommand.h"
#include "TcUnsTime.h"
#include "UnsOutputDebug.h"
#include "UnsVersionTool.h"
#include "UnsSerializationTool.h"

#define RECV_BUFFER_SIZE		        1048576          //(1024 * 1024)

ClientChannelStorageRetrieval::ClientChannelStorageRetrieval(void)
    :m_nLocateTime(0)
    ,m_pszRecvBuff(NULL)
    ,m_nDataLen(0)
    ,m_bHavePacketHead(false)
{
    UNS_ZERO(m_PacketHead);
    UNS_ZERO(m_FrameHead);
    UNS_ZERO(m_szCmdBuff);
}

ClientChannelStorageRetrieval::~ClientChannelStorageRetrieval(void)
{
}

void ClientChannelStorageRetrieval::SetSocket(const TcUnsSocket& unsSocket)
{
    m_MediaSocket = unsSocket;
    m_MediaSocket.SetRecvBuffSize(RECV_BUFFER_SIZE);
    UNS_ZERO(m_PacketHead);
    UNS_ZERO(m_FrameHead);
    UNS_ZERO(m_szCmdBuff);
    m_nLastRecvFrame = TcUnsTime::GetMilliseconds();
}

void ClientChannelStorageRetrieval::CloseSource()
{
    ChannelStorageRetrieval::CloseSource();
    m_MediaSocket.Close();
    m_pszRecvBuff = 0;
    m_nDataLen = 0;
    m_nLocateTime = 0;
}

void ClientChannelStorageRetrieval::ReleaseConsumer()
{
    if (NULL == m_Consumer)
        return ;

    m_Consumer->StopConsume();
    m_Consumer = NULL;
}

int ClientChannelStorageRetrieval::DoLocateTime(const INT64 locateTime, INT64& frameTimestamp)
{
    m_nLocateTime = frameTimestamp;
    char szTime[32] = {0};
    uint nTime = (uint)(m_nLocateTime / 1000);
    //printf("\n\nDoLocateTime:%lld %s\n", frameTimestamp, TcUnsTime::longTime2String(szTime, nTime));
    return USR_SUCCESS;
}

void ClientChannelStorageRetrieval::HandleBlankSpace()
{
    if (NULL == m_Consumer)
        return ;

    if (m_nHandleBlankSpaceCount > 0)
        return;

    m_nHandleBlankSpaceCount++;

    m_Consumer->StopConsume();
    unsOutputDebug("************** %s %d ************\n", __FUNCTION__, __LINE__);
}

int ClientChannelStorageRetrieval::RetrievalFrame()
{
    int nRet = Read(20);
    if ( USR_SUCCESS != nRet)
    {
        if (USR_ERR_NETWORKIO_RECV_TIMEOUT != nRet)
        {
            unsOutputDebug("%s %d %s/%d, %s\n", __FUNCTION__, __LINE__, m_sRobotID, m_nChannelID, UnsStringError(nRet));
            m_nCacheErrCode = nRet;
            return nRet;
        }

        TcUnsTime::Wait(10);
        //unsOutputDebug("*****************************%s %d****************************************\n", __FUNCTION__, __LINE__);
    }

    return USR_SUCCESS;
}

int ClientChannelStorageRetrieval::Read(int timeout)
{
    int nRet = RecvPacketHead(timeout);
    if(USR_SUCCESS != nRet)
        return nRet;

    if (ENM_PACKET_PAYLOAD_CMD == m_PacketHead.uPayloadType)
    {
        return RecvCmd(timeout);
    }
    
    //ENM_PACKET_PAYLOAD_MEDIA
    return RecvFrame(timeout);
}

int ClientChannelStorageRetrieval::RecvPacketHead(int timeout)
{
    if (m_bHavePacketHead)
        return USR_SUCCESS;

    if (NULL == m_pszRecvBuff)
    {
        m_pszRecvBuff = (char*)&m_PacketHead;
        m_nDataLen = 0;
    }

    int nRet = RecvData(m_pszRecvBuff + m_nDataLen, CST_PACKET_HEAD_LEN - m_nDataLen, timeout);
    if ( USR_SUCCESS != nRet)
        return nRet;

    if (CST_MAGIC_CODE != m_PacketHead.uMagicCode)
        return USR_ERR_COMMAND_NOT_EXPECTED;

    m_bHavePacketHead = true;
    m_pszRecvBuff = NULL;
    //unsOutputDebug("%s/%d RecvPacketHead payloadLen=%d\n", m_sRobotID, m_nChannelID, m_PacketHead.nPayloadLen);

    return USR_SUCCESS;
}

int ClientChannelStorageRetrieval::RecvFrame(int timeout)
{
    if (NULL == m_pszRecvBuff)
    {
        m_pszRecvBuff = m_CacheBuff.GetWriteBuff(m_PacketHead.nPayloadLen);
        if (NULL == m_pszRecvBuff)
        {
            //unsOutputDebug("##########################%s %d#################################\n", __FUNCTION__, __LINE__);
            TcUnsTime::Wait(timeout);
            return USR_SUCCESS;
        }
        m_nDataLen = 0;
    }

    int nRet = RecvPayload(m_pszRecvBuff, timeout);
    if ( USR_SUCCESS != nRet )
    {
        return nRet;
    }

    //TsMediaFrameHead* pFrameHead = (TsMediaFrameHead*)m_pszRecvBuff;
    //if (pFrameHead->nDataLength > 200000)
    //unsOutputDebug("[   recv] seq:%d FrameLen:%d timestamp:%lld\n", ++m_nTestCount, pFrameHead->nDataLength, pFrameHead->nTimestamp);

    nRet = CheckLocateTime();
    if ( USR_SUCCESS == nRet)
        m_CacheBuff.UpdateWritePos(m_nDataLen);

    m_pszRecvBuff = NULL;
    m_bHavePacketHead = false;

    if (USR_SUCCESS != m_nCacheErrCode)
        m_nCacheErrCode = USR_SUCCESS;

    return USR_SUCCESS;
}
int ClientChannelStorageRetrieval::RecvCmd(int timeout)
{
    if (NULL == m_pszRecvBuff)
    {
        m_pszRecvBuff = m_szCmdBuff;
        m_nDataLen = 0;
    }

    int nRet = RecvPayload(m_pszRecvBuff, timeout);
    if ( USR_SUCCESS != nRet)
    	return nRet;

    m_bHavePacketHead = false;
    m_pszRecvBuff = NULL;

    TsCommandHead* pHead = (TsCommandHead*)m_szCmdBuff;
    switch(pHead->nCommandID)
    {
    case CST_CMD_RETRIEVAL_STATUS:
        {
            TsRetrievalStatusNotification* notification = (TsRetrievalStatusNotification*)m_szCmdBuff;

            if (notification->tsRetrievalStatus.nStatus != m_nCacheErrCode)
                m_nCacheErrCode = notification->tsRetrievalStatus.nStatus;
        }
        break;
    default:
        break;
    }

    return USR_SUCCESS;
}

int ClientChannelStorageRetrieval::RecvPayload(char* recvBuff, int timeout)
{
    int nExpectDataLen = m_PacketHead.nPayloadLen;
    int nRet = RecvData(recvBuff + m_nDataLen, nExpectDataLen - m_nDataLen, timeout);
    if ( USR_SUCCESS != nRet)
        return nRet;

    return USR_SUCCESS;
}

int ClientChannelStorageRetrieval::RecvData(char* psBuff, const int nExpectDataLen, int timeout)
{
    int nRecvLen = 0;
    while ( nRecvLen < nExpectDataLen )
    {
        int nRecv = m_MediaSocket.RecvTcp(psBuff + nRecvLen, nExpectDataLen - nRecvLen, timeout);
        if (nRecv < USR_SUCCESS)
        {
            if (USR_ERR_NETWORKIO_RECV_TIMEOUT != nRecv)
            {
                unsOutputDebug("%s %d, %s/%d RecvData:%d %s\n", __FUNCTION__, __LINE__, m_sRobotID, m_nChannelID, nRecv, UnsStringError(nRecv));
            }
            return nRecv;
        }

        nRecvLen += nRecv;
        m_nDataLen += nRecv;
    }

    return USR_SUCCESS;
}

int ClientChannelStorageRetrieval::CheckLocateTime()
{
    if (0 == m_nLocateTime || ENM_PACKET_PAYLOAD_CMD == m_PacketHead.uPayloadType)
        return USR_SUCCESS;

    TsMediaFrameHead* pFrameHead = (TsMediaFrameHead*)m_pszRecvBuff;
    if (m_nLocateTime != pFrameHead->nTimestamp)
        return USR_ERR_SYS_NOT_READY;

    m_nLocateTime = 0;
    return USR_SUCCESS;
}
