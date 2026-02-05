#ifndef _PROXY_ROBOT_SNAPSHOT_CONSUMER_H_
#define _PROXY_ROBOT_SNAPSHOT_CONSUMER_H_

#include "ProxySnapshotConsumer.h"
#include "IMediaSourceMgrV2.h"

class ProxyRobotSnapshotConsumer
{
public:
    ProxyRobotSnapshotConsumer(void);
    virtual ~ProxyRobotSnapshotConsumer(void);

    void SetMediaSourceMgr(PIMediaSourceMgrV2 mediaSourceMgr);

    void SetRobotID(const char* robotID, ushort channelNum);
    char* GetRobotID();
    void Reset();

    int StartSnapshotConsume();
    void StopSnapshotConsume();

    int Snapshot(ushort channelID, ushort streamID, TsMediaFrame& mediaFrame);
    int ReleaseSnapshot(ushort channelID, ushort streamID);

private:
    ProxyRobotSnapshotConsumer(const ProxyRobotSnapshotConsumer& p_objProxyRobotSnapshotConsumer);
    ProxyRobotSnapshotConsumer& operator=(const ProxyRobotSnapshotConsumer& p_objProxyRobotSnapshotConsumer);

private:
    PIMediaSourceMgrV2          m_mediaSourceMgr;

    char                        m_szRobotID[ROBOT_ID_LEN];
    short                       m_nChannelNum;

    ProxySnapshotConsumer       m_arrConsumer[MAX_IPC_NUM];
};

#endif //_PROXY_ROBOT_SNAPSHOT_CONSUMER_H_