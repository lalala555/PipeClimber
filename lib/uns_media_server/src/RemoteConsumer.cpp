#include "RemoteConsumer.h"
#include "USRError.h"
#include "TcUnsTime.h"
#include <stdio.h>
#include "TsUnsCommand.h"
#include "BaseLogger.h"
#include <string.h>
#include "IMediaSource.h"

RemoteConsumer::RemoteConsumer()
{
    tsPacketHead.SetPacketParam(ENM_PACKET_PAYLOAD_MEDIA, 0);
    m_szCacheBuff = NULL;
    m_nCacheSize = 0;
    m_nCacheDataLen = 0;
	m_nRecvDataLen = 0;
    m_nCachePos = 0;
	m_nBuffPos = 0;
	m_pszRecvBuff = NULL;
}

RemoteConsumer::~RemoteConsumer(void)
{
    if (NULL != m_szCacheBuff)
    {
        delete[] m_szCacheBuff;
        m_szCacheBuff = NULL;
    }
    m_nCacheSize = 0;
    ResetCacheBuff();
}

RemoteConsumer::RemoteConsumer(const RemoteConsumer& p_objRemoteConsumer)
{
    tcSocket = p_objRemoteConsumer.tcSocket;
    tsPacketHead = p_objRemoteConsumer.tsPacketHead;
}

RemoteConsumer& RemoteConsumer::operator =(const RemoteConsumer& p_objRemoteConsumer)
{
    if (this == &p_objRemoteConsumer)
        return *this;

    tcSocket = p_objRemoteConsumer.tcSocket;
    tsPacketHead = p_objRemoteConsumer.tsPacketHead;

    return *this;
}

int RemoteConsumer::SetSocket(const TcUnsSocket& connectSocket)
{
    tcSocket = connectSocket;
    //int nSendBuffSize1 = tcSocket.GetSendBuffSize();

    bool bRet = tcSocket.SetSendBuffSize(CACHE_1M);
    if (!bRet)
        return USR_ERR_SYS_NOT_READY;

    //int nSendBuffSize2 = tcSocket.GetSendBuffSize();

    //char szTime[32] = {0};
    //printf("%s RemoteConsumer %s/%d/%d nSendBuffSize1:%d  nSendBuffSize2:%d\n",
    //    TcUnsTime::GetCurrentDataTime(szTime), tsMediaSourceID.sRobotID, tsMediaSourceID.nChannelID, tsMediaSourceID.nStreamID, nSendBuffSize1, nSendBuffSize2);

    tcSocket.SetNonBlocking(true);
    tcSocket.SetNoDelay(1);
    IMediaConsumer::Ready();
    return USR_SUCCESS;
}

TcUnsSocket& RemoteConsumer::GetSocket()
{
    return tcSocket;
}

void RemoteConsumer::Reset()
{
    StopTalkback();
    tcSocket.Close();
    ResetCacheBuff();
    IMediaConsumer::Reset();
}

void RemoteConsumer::Consume(const TsMediaFrame* pmediaFrame)
{
    if (NULL == pmediaFrame)
        return ;

    //如果消费者已经是error了就直接返回
    if (teState != ENM_CONSUMER_READY)
        return ;

    SendCacheData();
    if (m_nCacheDataLen > 0)
    {
        if (!bFirstFlag)
            MediaInfo("%s drop frame: %u seq:%u\n", m_szAbbr, pmediaFrame->tsMediaFrameHead.nDataLength, pmediaFrame->tsMediaFrameHead.nSequenceId);

        //丢帧后重新找I帧
        bFirstFlag = true;
        return;
    }

    //如果是音频，且不消费音频则直接返回
    //if (!bConsumeAudioFlag && ENM_STREAM_TYPE_AUDIO == pmediaFrame->tsMediaFrameHead.nStreamType)
    //    return ;

    if (bFirstFlag)
    {
        sprintf(m_szAbbr, "%s/%d/%d_%s_%d", tsMediaSourceID.sRobotID, tsMediaSourceID.nChannelID, tsMediaSourceID.nStreamID, tcSocket.GetTCPDestAddress().GetIP(), nConsumerID);
        if (pmediaFrame->tsMediaFrameHead.nFrameType != ENM_FRAME_TYPE_I)
            return ;

        bFirstFlag = false;
        if (0 == m_nCacheSize)
            m_nCacheSize = (pmediaFrame->tsMediaFrameHead.nDataLength / 1024 + 10) * 1024;
        MediaInfo("%s First Consume: %u seq:%u\n", m_szAbbr, pmediaFrame->tsMediaFrameHead.nDataLength, pmediaFrame->tsMediaFrameHead.nSequenceId);
    }

    unsigned int nTotalDataLen = sizeof(tsPacketHead) + CST_MEDIA_FRAME_HEAD_LEN + pmediaFrame->tsMediaFrameHead.nDataLength;
    tsPacketHead.nPayloadLen = CST_MEDIA_FRAME_HEAD_LEN + pmediaFrame->tsMediaFrameHead.nDataLength;

    const TsMediaFrameHead* pFrameHead = &(pmediaFrame->tsMediaFrameHead);
    if (tsPacketHead.nPayloadLen > 524288)
        MediaInfo("%s %s/%d/%d Consume packet payloadLen:%u FrameLen:%\n", __FUNCTION__, tsMediaSourceID.sRobotID, tsMediaSourceID.nChannelID, tsMediaSourceID.nStreamID, tsPacketHead.nPayloadLen, pFrameHead->nDataLength);

    const int CST_Data_Slip = 3;
    struct iovec iov[CST_Data_Slip];
    iov[0].iov_base = &tsPacketHead;
    iov[0].iov_len = sizeof(tsPacketHead);

    iov[1].iov_base = (void*) & (pmediaFrame->tsMediaFrameHead);
    iov[1].iov_len = CST_MEDIA_FRAME_HEAD_LEN;

    iov[2].iov_base = pmediaFrame->pszData;
    iov[2].iov_len = pmediaFrame->tsMediaFrameHead.nDataLength;

    bool bCache = false;
    for (int i = 0; i < CST_Data_Slip; ++i)
    {
        char* data = (char*)(iov[i].iov_base);
        int dataLen = iov[i].iov_len;
        if (bCache)
        {
            CacheData(data, dataLen);
            continue;
        }
        int nSendLen = tcSocket.SendTcp(data, dataLen, 10);
        if (nSendLen < 0)
        {
            int nErrorNo = tcSocket.GetErrorNo();

            MediaInfo("%s socket error:%d\n", m_szAbbr, nErrorNo);
            teState = ENM_CONSUMER_ERROR;
            tcSocket.Close();
            return;
        }
        if (nSendLen >= dataLen)
            continue;

        bCache = true;
        InitCacheBuff(nTotalDataLen);
        CacheData(data + nSendLen, dataLen - nSendLen);
    }
}

void RemoteConsumer::InitCacheBuff(uint dataLen)
{
    if (dataLen > m_nCacheSize)
    {
        if (NULL != m_szCacheBuff)
            delete[] m_szCacheBuff;

        m_szCacheBuff = NULL;
        m_nCacheSize = dataLen;
    }

    if (NULL != m_szCacheBuff)
        return;
    
    m_szCacheBuff = new char[m_nCacheSize];
    m_nCacheDataLen = 0;
    m_nCachePos = 0;
}

void RemoteConsumer::CacheData(const char* data, int dataLen)
{
    //int nLeftSize = m_nCacheSize - m_nCachePos - m_nCacheDataLen;
    //assert(nLeftSize > dataLen);
    memcpy(m_szCacheBuff + m_nCachePos + m_nCacheDataLen, data, dataLen);
    m_nCacheDataLen += dataLen;
}

void RemoteConsumer::ResetCacheBuff()
{
    m_nCacheDataLen = 0;
    m_nCachePos = 0;
}

int RemoteConsumer::SendCacheData()
{
    if (0 >= m_nCacheDataLen)
        return USR_SUCCESS;

    char* data = m_szCacheBuff + m_nCachePos;
    
    int nSentLen = tcSocket.SendTcp(m_szCacheBuff + m_nCachePos, m_nCacheDataLen, 10);
    if (nSentLen < 0)
    {
        int nErrorNo = tcSocket.GetErrorNo();

        MediaInfo("%s socket sentLen:%d error:%d\n", m_szAbbr, nSentLen, nErrorNo);
        teState = ENM_CONSUMER_ERROR;
        tcSocket.Close();
        return USR_ERR_NETWORKIO_SEND_FAILED;
    }
    m_nCacheDataLen -= nSentLen;
    if (0 == m_nCacheDataLen)
        m_nCachePos = 0;
    else
        m_nCachePos += nSentLen;
    return USR_SUCCESS;
}


int RemoteConsumer::StartTalkback()
{
    if (NULL == m_pMediaSource)
        return USR_ERR_SYS_NOT_READY;

    int nRet = m_pMediaSource->StartTalkback(nConsumerID);
    if (USR_SUCCESS != nRet)
        return nRet;

    if (NULL == m_proxyThread)
        m_proxyThread = new ProxyThread(CallbackTalkback, (ulong)this, m_szAbbr);

    bool bRet = m_proxyThread->Start();
    if (!bRet)
    {
        m_pMediaSource->StopTalkback(nConsumerID);
        return USR_ERR_THREAD_START_FAILED;
    }
	if (NULL == m_pszRecvBuff)
	{
		m_pszRecvBuff = new char[1400];
		m_nRecvBuffSize = 1400;
	}
    return USR_SUCCESS;
}
int RemoteConsumer::StopTalkback()
{
    if (NULL != m_proxyThread)
        m_proxyThread->Stop();

    if (NULL == m_pMediaSource)
        return USR_SUCCESS;

    return m_pMediaSource->StopTalkback(nConsumerID);
}

int RemoteConsumer::CallbackTalkback(ulong dwUser)
{
    if (0 == dwUser)
        return USR_ERR_SYS_NULL_POINTER;

    RemoteConsumer* pConsumer = (RemoteConsumer*)dwUser;
    return pConsumer->Talkback();
}
int RemoteConsumer::Talkback()
{
    if (NULL == m_pMediaSource)
        return USR_SUCCESS;

    TsMediaFrame audioFrame;
    int nRet = Read(audioFrame, false, 40);
    if (nRet != USR_SUCCESS)
    {
		if (USR_ERR_NETWORKIO_RECV_TIMEOUT != nRet)
		{
			MediaInfo("%s %d read failed  ret:%d DataBufSize:%d MediaFrameHead:%d\n", __FUNCTION__, __LINE__, nRet, audioFrame.nDataBufSize, audioFrame.tsMediaFrameHead.nDataLength);
			return nRet;
		}
        
        return USR_SUCCESS;
    }
	//uns_printf("%s %d read USR_SUCCESS  DataBufSize:%d MediaFrameHead:%d\n", __FUNCTION__, __LINE__, audioFrame.nDataBufSize, audioFrame.tsMediaFrameHead.nDataLength);
    m_pMediaSource->BackChannel(&audioFrame);
    return USR_SUCCESS;
}

int RemoteConsumer::Read(TsMediaFrame& audioFrame, bool useEpoll, int timeout)
{
    if (true == useEpoll)
        tcSocket.SetNonBlocking(true);

    while (true)
    {
        int nExpectRecvLen = 0;
        int nConsumeLen = 0;
        int nRet = ParsePacketHead(m_pszRecvBuff + m_nBuffPos, m_nRecvDataLen, nConsumeLen);
        m_nBuffPos += nConsumeLen;
        m_nRecvDataLen -= nConsumeLen;

        if (USR_SUCCESS == nRet)
        {
            if (ENM_PACKET_PAYLOAD_CMD == m_PacketHead.uPayloadType)
                nRet = USR_ERR_SYS_NOT_SUPPORT;///ParseCmd(m_pszRecvBuff + m_nBuffPos, m_nRecvDataLen, nConsumeLen);
            else
                nRet = ParseFrame(audioFrame, m_pszRecvBuff + m_nBuffPos, m_nRecvDataLen, nConsumeLen);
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
            nExpectRecvLen = CST_PACKET_HEAD_LEN - m_nRecvDataLen;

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
                if (NULL != m_pszRecvBuff)
                    delete[]m_pszRecvBuff;

                m_pszRecvBuff = szFrameBuffer;
                m_nRecvBuffSize = reallocLen;
            }
            else
                memmove(m_pszRecvBuff, m_pszRecvBuff + m_nBuffPos, m_nRecvDataLen);

            //重新定位写入位置
            m_nBuffPos = 0;
            pBuff = m_pszRecvBuff + m_nBuffPos + m_nRecvDataLen;
            nBuffSize = m_nRecvBuffSize - m_nRecvDataLen - m_nBuffPos;
        }

        int nTotalRecvLen = 0;
        do
        {
            int actualRecvLen = tcSocket.RecvTcp(pBuff, nBuffSize, timeout, useEpoll);
            if (actualRecvLen < 0)
                return actualRecvLen;

            m_nRecvDataLen += actualRecvLen;
            nTotalRecvLen += actualRecvLen;
            pBuff += actualRecvLen;
            nBuffSize -= actualRecvLen;
        }
        while (nTotalRecvLen < nExpectRecvLen);
    }

    return USR_SUCCESS;
}

int RemoteConsumer::ParsePacketHead(char* pszData, int dataLen, int& consumeLen)
{
    consumeLen = 0;
    if (m_PacketHead.nPayloadLen > 0)//已经解析后，不再解析
        return USR_SUCCESS;

    const char cMagicCodeBegin = 0xAA; //魔法码的第一个字节
    int nDataLen = dataLen;
    unsigned short* pMagicCode = NULL;
    while (nDataLen >= CST_PACKET_HEAD_LEN)
    {
        pMagicCode = (unsigned short*)(pszData + consumeLen);
        if (CST_MAGIC_CODE == *pMagicCode)
        {
            memcpy(&m_PacketHead, pszData + consumeLen, CST_PACKET_HEAD_LEN);
            consumeLen += CST_PACKET_HEAD_LEN;
            return USR_SUCCESS;
        }

        consumeLen++;
        nDataLen--;
    }

    return USR_ERR_SYS_NOT_READY;
}

int RemoteConsumer::ParseFrame(TsMediaFrame& mediaFrame, char* pszData, int dataLen, int& consumeLen)
{
    consumeLen = 0;
    if (dataLen < m_PacketHead.nPayloadLen)
        return USR_ERR_SYS_NOT_READY;

    memcpy(&(mediaFrame.tsMediaFrameHead), pszData, CST_MEDIA_FRAME_HEAD_LEN);
    mediaFrame.pszData = pszData + CST_MEDIA_FRAME_HEAD_LEN;

    consumeLen = m_PacketHead.nPayloadLen;
    return USR_SUCCESS;
}


