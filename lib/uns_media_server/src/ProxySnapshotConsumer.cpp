#include "ProxySnapshotConsumer.h"
#include "USRError.h"
#include "TcUnsTime.h"
#include <memory.h>
#include "BaseLogger.h"
#include "UnsSerializationTool.h"

ProxySnapshotConsumer::ProxySnapshotConsumer()
    : m_pszDataBuff(NULL)
    , m_nBuffSize(0)
    , m_pszCacheBuff(NULL)
    , m_bTestCache(true)
{
    UNS_ZERO(m_frameHead);
}

ProxySnapshotConsumer::~ProxySnapshotConsumer(void)
{
    if (NULL != m_pszDataBuff)
        delete [] m_pszDataBuff;
}

int ProxySnapshotConsumer::Snapshot(TsMediaFrame& mediaFrame, unsigned short timeout /*秒*/)
{
    {
        LOCK_UNSMUTEX(m_mutex);
        if (NULL == m_pszDataBuff)
        {
            m_pszDataBuff = new char[CACHE_512K];
            m_nBuffSize = CACHE_512K;
        }

        if (m_frameHead.nDataLength > 0)
        {
            memcpy(&mediaFrame.tsMediaFrameHead, &m_frameHead, CST_MEDIA_FRAME_HEAD_LEN);
            mediaFrame.pszData = m_pszDataBuff;
            uns_printf("%s/%d/%d DataLen:%u\n", tsMediaSourceID.sRobotID, tsMediaSourceID.nChannelID, tsMediaSourceID.nStreamID, mediaFrame.tsMediaFrameHead.nDataLength);
            return USR_SUCCESS;
        }

        if (NULL == m_pszCacheBuff)
            m_pszCacheBuff = m_pszDataBuff;
    }

    unsigned short nCount = timeout * 1000 / 100 + 1; //秒转毫秒，每次等待100毫秒
    while (true)
    {
        if (0 == nCount--)
            break;

        TcUnsTime::Wait(100);

        LOCK_UNSMUTEX(m_mutex);
        if (0 >= m_frameHead.nDataLength)
            continue;

        memcpy(&mediaFrame.tsMediaFrameHead, &m_frameHead, CST_MEDIA_FRAME_HEAD_LEN);
        mediaFrame.pszData = m_pszDataBuff;

        m_pszCacheBuff = NULL;
        uns_printf("%s/%d/%d DataLen:%u\n", tsMediaSourceID.sRobotID, tsMediaSourceID.nChannelID, tsMediaSourceID.nStreamID, mediaFrame.tsMediaFrameHead.nDataLength);
        return USR_SUCCESS;
    }

    uns_printf("%s/%d/%d %s\n", tsMediaSourceID.sRobotID, tsMediaSourceID.nChannelID, tsMediaSourceID.nStreamID, UnsStringError(USR_ERR_SYS_HANDLE_FAILED));
    return USR_ERR_SYS_HANDLE_FAILED;
}

int ProxySnapshotConsumer::ReleaseSnapshot()
{
    LOCK_UNSMUTEX(m_mutex);
    UNS_ZERO(m_frameHead);
    m_pszCacheBuff = m_pszDataBuff;
    m_bTestCache = true;
    return USR_SUCCESS;
}

void ProxySnapshotConsumer::Consume(const TsMediaFrame* pmediaFrame)
{
    if (NULL == pmediaFrame)
        return ;

    //如果消费者已经是error了就直接返回
    if (teState != ENM_CONSUMER_READY)
        return ;

    if (pmediaFrame->tsMediaFrameHead.nFrameType != ENM_FRAME_TYPE_I)
        return ;

    LOCK_UNSMUTEX(m_mutex);
    if (NULL == m_pszCacheBuff)
        return ;

    if (m_nBuffSize < pmediaFrame->tsMediaFrameHead.nDataLength)
        return ;

    memcpy(&m_frameHead, &pmediaFrame->tsMediaFrameHead, CST_MEDIA_FRAME_HEAD_LEN);
    memcpy(m_pszDataBuff, pmediaFrame->pszData, m_frameHead.nDataLength);

    if (m_bTestCache)
    {
        uns_printf("%s/%d/%d DataLen:%u\n", tsMediaSourceID.sRobotID, tsMediaSourceID.nChannelID, tsMediaSourceID.nStreamID, pmediaFrame->tsMediaFrameHead.nDataLength);
        m_bTestCache = false;
    }
}



