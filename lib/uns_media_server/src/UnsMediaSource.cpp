#include "UnsMediaSource.h"
#include "USRError.h"
#include "CommandConst.h"
#include "UnsOutputDebug.h"
#include "TcUnsTime.h"
#include "BaseLogger.h"

UnsMediaSource::UnsMediaSource()
    : m_bConnected(false)
    , m_rtmpSender(NULL)
    , m_bEnableTimestampCorrect(true)
    , m_timeout(40)
{
}

UnsMediaSource::~UnsMediaSource(void)
{
    if (NULL != m_pszRecvBuff)
    {
        delete [] m_pszRecvBuff;
        m_pszRecvBuff = NULL;
        m_nRecvBuffSize = 0;
    }
    if (NULL != m_rtmpSender)
    {
        delete m_rtmpSender;
        m_rtmpSender = NULL;
    }
}

void UnsMediaSource::SetDataChannel(const TcUnsSocket& mediaSocket)
{
    if (RETRIEVAL_MODE_BACKUP == GetBackupMode())
        m_timeout = 10;
    m_MediaSocket = mediaSocket;
    m_bConnected = true;
}

int UnsMediaSource::ConnectIPC()
{
    if (!m_bConnected)
        return USR_ERR_NETWORKIO_CONNECT_FAILED;

    m_MediaSocket.SetRecvBuffSize(CACHE_1M);
    if (NULL == m_pszRecvBuff)
    {
        m_pszRecvBuff = new char[CACHE_1M];
        m_nRecvBuffSize = CACHE_1M;
    }
    m_nRecvDataLen = 0;
    m_nBuffPos = 0;

    if (m_bEnableRtmp)
    {
        if (NULL == m_rtmpSender)
            m_rtmpSender = new UnsRtmpSender();
        else
            m_rtmpSender->RTMP264_Close();

        m_rtmpSender->RTMP264_Connect(m_MediaSourceID);
    }

    return USR_SUCCESS;
}

int UnsMediaSource::DisconnectIPC()
{
    m_MediaSocket.Close();
    m_nRecvDataLen = 0;
    m_nBuffPos = 0;
    m_PacketHead.nPayloadLen = 0;
    m_bConnected = false;
    if (NULL != m_rtmpSender)
        m_rtmpSender->RTMP264_Close();
    IMediaSource::DisconnectIPC();
    return USR_SUCCESS;
}

short UnsMediaSource::GetBackupMode()
{
    return 0;
}

int UnsMediaSource::ReadMediaData()
{
    int nRet = Read(false, m_timeout);
    if (nRet != USR_SUCCESS)
    {
        if (USR_ERR_NETWORKIO_RECV_TIMEOUT != nRet)
            return nRet;
        return USR_SUCCESS;
    }
    // 	if (ENM_FRAME_TYPE_I == m_MediaFrame.tsMediaFrameHead.nFrameType)
    // 		uns_printf("%s Recv Frame:%u\n", GetThreadName(), m_MediaFrame.tsMediaFrameHead.nDataLength);

    TsMediaFrameHead* pHead = &(m_MediaFrame.tsMediaFrameHead);

    //#if !defined(_WIN32)
    //	INT64 currTime = TcUnsTime::GetMilliseconds();
    //	pHead->nTimestamp = currTime;
    //	pHead->nTimestamp = currTime;
    //#endif

    //    if (m_bEnableTimestampCorrect && ENM_STREAM_TYPE_VIDEO == pHead->nStreamType)
    //        pHead->nTimestamp = m_TimestampCorrect.calculateTimestamp(pHead->nFrameRate, pHead->nTimestamp);

    if (NULL != m_rtmpSender)
        m_rtmpSender->RTMP264_Send(&m_MediaFrame);

    ConsumerMediaFrame(&m_MediaFrame);
    return USR_SUCCESS;
}

int UnsMediaSource::Read(bool useEpoll, int timeout)
{
    if (true == useEpoll && false == m_bAlreadySetNoBlockForEpoll)
    {
        m_MediaSocket.SetNonBlocking(true);
        m_bAlreadySetNoBlockForEpoll = true;
    }

    while (true)
    {
        int nExpectRecvLen = 0;
        int nConsumeLen = 0;
        int nRet = ParsePacketHead(m_pszRecvBuff + m_nBuffPos, m_nRecvDataLen, nConsumeLen);
        m_nBuffPos += nConsumeLen;
        m_nRecvDataLen -= nConsumeLen;

        if (USR_SUCCESS == nRet)
        {
            if ( ENM_PACKET_PAYLOAD_CMD == m_PacketHead.uPayloadType)
                nRet = ParseCmd(m_pszRecvBuff + m_nBuffPos, m_nRecvDataLen, nConsumeLen);
            else
                nRet = ParseFrame(m_MediaFrame, m_pszRecvBuff + m_nBuffPos, m_nRecvDataLen, nConsumeLen);
            //统一上面两处分支的处理逻辑，减少重复代码
            if (USR_ERR_SYS_NOT_READY != nRet)
            {
                m_nBuffPos += nConsumeLen;
                m_nRecvDataLen -= nConsumeLen;
                m_PacketHead.nPayloadLen = 0;
                //char szTime[32] = {0};
                //unsOutputDebugMsec("%s recvFrame:%lld\n", __FUNCTION__, m_MediaFrame.tsMediaFrameHead.nTimestamp,
                //    TcUnsTime::longTime2String(m_MediaFrame.tsMediaFrameHead.nTimestamp, szTime));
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
                MediaInfo("[%s] BuffSize:%d RecvDataLen:%d ExpectRecvLen:%d reallocLen:%d\n", GetThreadName(), m_nRecvBuffSize, m_nRecvDataLen, nExpectRecvLen, reallocLen);
                return USR_ERR_SYS_BAD_LENGTH;
                //重新分配空间
                char* szFrameBuffer = new char[reallocLen];
                memcpy(szFrameBuffer, pBuff, m_nRecvDataLen);

                //释放原有空间
                if (NULL != m_pszRecvBuff)
                    delete []m_pszRecvBuff;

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
            int actualRecvLen = m_MediaSocket.RecvTcp(pBuff, nBuffSize, timeout, useEpoll);
            if (actualRecvLen < 0 )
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

int UnsMediaSource::ParsePacketHead(char* pszData, int dataLen, int& consumeLen)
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
            if (m_PacketHead.nPayloadLen >= CACHE_1M)
                MediaInfo("[%s] packetPayload:%u\n", GetThreadName(), m_PacketHead.nPayloadLen);
            return USR_SUCCESS;
        }

        consumeLen++;
        nDataLen--;
    }

    return USR_ERR_SYS_NOT_READY;
}

int UnsMediaSource::ParseFrame(TsMediaFrame& mediaFrame, char* pszData, int dataLen, int& consumeLen)
{
    consumeLen = 0;
    if (dataLen < m_PacketHead.nPayloadLen)
        return USR_ERR_SYS_NOT_READY;

    memcpy(&(mediaFrame.tsMediaFrameHead), pszData, CST_MEDIA_FRAME_HEAD_LEN);
    mediaFrame.pszData = pszData + CST_MEDIA_FRAME_HEAD_LEN;

    consumeLen = m_PacketHead.nPayloadLen;
    //MediaInfo("[%s] frameLen:%u seq:%u\n", GetThreadName(), mediaFrame.tsMediaFrameHead.nDataLength, mediaFrame.tsMediaFrameHead.nSequenceId);
    return USR_SUCCESS;
}

int UnsMediaSource::ParseCmd(char* pszData, int dataLen, int& consumeLen)
{
    consumeLen = 0;
    if (dataLen < m_PacketHead.nPayloadLen)
        return USR_ERR_SYS_NOT_READY;

    consumeLen = m_PacketHead.nPayloadLen;

    //TsCommandHead* pCmdHead = (TsCommandHead*)pszData;
    //if (CST_CMD_RETRIEVAL_STATUS == pCmdHead->nCommandID)
    //{
    //	TsRetrievalStatusCmd* pCmd = (TsRetrievalStatusCmd*)pszData;
    //	return pCmd->nRetrievalStatus;
    //}
    return USR_SUCCESS;
}

void UnsMediaSource::BackChannel(const TsMediaFrame* frame)
{
    if (NULL == frame)
        return;

    TsPacketHead packetHead;
    packetHead.SetPacketParam(ENM_PACKET_PAYLOAD_MEDIA, CST_MEDIA_FRAME_HEAD_LEN + frame->tsMediaFrameHead.nDataLength);

    const int CST_Data_Slip = 3;
    struct iovec iov[CST_Data_Slip];
    iov[0].iov_base = &packetHead;
    iov[0].iov_len = sizeof(packetHead);

    iov[1].iov_base = (void*) & (frame->tsMediaFrameHead);
    iov[1].iov_len = CST_MEDIA_FRAME_HEAD_LEN;

    iov[2].iov_base = frame->pszData;
    iov[2].iov_len = frame->tsMediaFrameHead.nDataLength;

    int nRet = Sendv(iov, CST_Data_Slip);
    if (USR_SUCCESS != nRet)
    {
        //这里需要处理一次未发送完所有数据的情况，第一阶段不处理
        //teState = ENM_CONSUMER_ERROR;
        //tcSocket.Close();
    }
}
int UnsMediaSource::Sendv(iovec* dataList, int listCnt)
{
    //SOCKETHANDLE nSocket = m_MediaSocket.GetSocket();
    void* pszData = NULL;
    int nDataLen = 0;
    int nTotalSendLen = 0;
    int nSendLen = 0;
    for (int i = 0; i < listCnt; ++i)
    {
        pszData = dataList[i].iov_base;
        nDataLen = dataList[i].iov_len;
        nTotalSendLen = 0;

        do
        {
            //当发送队列满时，每次写入数据偏少，这里可能耗时较长
            nSendLen = m_MediaSocket.SendTcp((char*)pszData + nTotalSendLen, nDataLen - nTotalSendLen, 10);
            if (nSendLen < 0)
            {
                int nErrorNo = getLastError();
                //MediaInfo("%s socket error:%d\n", m_szAbbr, nErrorNo);
                return USR_ERR_NETWORKIO_SEND_FAILED;
            }

            nTotalSendLen += nSendLen;
        }
        while (nTotalSendLen < nDataLen);
    }

    return USR_SUCCESS;
}