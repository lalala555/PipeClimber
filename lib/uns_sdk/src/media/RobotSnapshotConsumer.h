#ifndef _ROBOT_SNAPSHOT_CONSUMER_H_
#define _ROBOT_SNAPSHOT_CONSUMER_H_

#include "IMediaConsumer.h"
#include "UsrDomain.h"
#include "TcUnsMutex.h"

class RobotSnapshotConsumer : public IMediaConsumer
{
public:
    RobotSnapshotConsumer();
    virtual ~RobotSnapshotConsumer(void);

    int Snapshot(TsMediaFrame& mediaFrame, unsigned short timeout /*秒*/);

    //消费视频流数据
    void Consume(const TsMediaFrame* pmediaFrame);

private:
    enum TeSnapshotStatus
    {
        SNAPSHOT_IDLE = 0,
        SNAPSHOT_BEGIN,
        SNAPSHOT_END
    };
private:
    TcUnsMutex			m_mutex;
    TeSnapshotStatus	m_snapshotStatus;

    TsMediaFrameHead	m_frameHead;
    char*				m_pszDataBuff;
    unsigned int		m_nBuffSize;
};
typedef RobotSnapshotConsumer* PRobotSnapshotConsumer;

#endif // _ROBOT_SNAPSHOT_CONSUMER_H_
