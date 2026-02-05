#include "RobotSnapshotConsumer.h"
#include "USRError.h"
#include "TcUnsTime.h"
#include <memory.h>

RobotSnapshotConsumer::RobotSnapshotConsumer()
    : m_pszDataBuff(NULL)
    , m_nBuffSize(0)
    , m_snapshotStatus(SNAPSHOT_IDLE)
{
}

RobotSnapshotConsumer::~RobotSnapshotConsumer(void)
{
    if (NULL != m_pszDataBuff)
    {
        delete [] m_pszDataBuff;
        m_pszDataBuff = NULL;
    }
}

int RobotSnapshotConsumer::Snapshot(TsMediaFrame& mediaFrame, unsigned short timeout /*秒*/)
{
    {
        LOCK_UNSMUTEX(m_mutex);
        if (SNAPSHOT_IDLE != m_snapshotStatus)
            return USR_ERR_SYS_SERVER_BUSY;

        m_snapshotStatus = SNAPSHOT_BEGIN;
    }
    memset(&mediaFrame, 0, sizeof(mediaFrame));

    unsigned short nCount = timeout * 1000 / 100 + 1; //秒转毫秒，每次等待100毫秒
    while (true)
    {
        if (0 == nCount--)
            break;

        TcUnsTime::Wait(100);

        LOCK_UNSMUTEX(m_mutex);
        if (SNAPSHOT_END != m_snapshotStatus)
            continue;

        memcpy(&mediaFrame.tsMediaFrameHead, &m_frameHead, CST_MEDIA_FRAME_HEAD_LEN);
        mediaFrame.pszData = m_pszDataBuff;
        m_snapshotStatus = SNAPSHOT_IDLE;
        return USR_SUCCESS;
    }

    LOCK_UNSMUTEX(m_mutex);
    m_snapshotStatus = SNAPSHOT_IDLE;
    return USR_ERR_SYS_HANDLE_FAILED;
}

void RobotSnapshotConsumer::Consume(const TsMediaFrame* pmediaFrame)
{
    if (NULL == pmediaFrame)
        return ;

    //如果消费者已经是error了就直接返回
    if (teState != ENM_CONSUMER_READY)
        return ;

    if (pmediaFrame->tsMediaFrameHead.nFrameType != ENM_FRAME_TYPE_I)
        return ;

    LOCK_UNSMUTEX(m_mutex);
    if (SNAPSHOT_BEGIN != m_snapshotStatus)
        return ;

    memcpy(&m_frameHead, &pmediaFrame->tsMediaFrameHead, CST_MEDIA_FRAME_HEAD_LEN);
    if (m_nBuffSize < m_frameHead.nDataLength)
    {
        if (0 > m_nBuffSize)
            delete [] m_pszDataBuff;

        //这里分配空间按100k的整数倍进行分配
        m_nBuffSize = ((m_frameHead.nDataLength / 1024 + 1) / 100 + 1) * 100 * 1024;
        m_pszDataBuff = new char[m_nBuffSize];
    }
    memcpy(m_pszDataBuff, pmediaFrame->pszData, m_frameHead.nDataLength);

    m_snapshotStatus = SNAPSHOT_END;
}



