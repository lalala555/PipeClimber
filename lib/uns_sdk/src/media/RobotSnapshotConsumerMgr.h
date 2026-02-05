#ifndef _ROBOT_SNAPSHOT_CONSUMER_MGR_H_
#define _ROBOT_SNAPSHOT_CONSUMER_MGR_H_

#include "UsrDomain.h"
#include "IMediaSourceMgrV2.h"
#include "RobotSnapshotConsumer.h"

class RobotSnapshotConsumerMgr
{
private:
    RobotSnapshotConsumerMgr();
public:
    static RobotSnapshotConsumerMgr* GetInstance();
    virtual ~RobotSnapshotConsumerMgr(void);

    int Init(const char* robotID, short mode);
    void Uninit();

    void SetMediaSourceMgr(PIMediaSourceMgrV2 pMediaSourceMgr);
    int Snapshot(unsigned short channelID, unsigned short streamID, TsMediaFrame& mediaFrame, unsigned short timeout = 2/*√Î*/);

private:
    PIMediaSourceMgrV2			m_pMediaSourceMgr;
    RobotSnapshotConsumer		m_arrConsumer[MAX_IPC_NUM];

    char						m_robotID[ROBOT_ID_LEN];

    short                       m_nMediaMode;
};

typedef RobotSnapshotConsumerMgr* PRobotSnapshotConsumerMgr;

#endif // _ROBOT_SNAPSHOT_CONSUMER_MGR_H_
