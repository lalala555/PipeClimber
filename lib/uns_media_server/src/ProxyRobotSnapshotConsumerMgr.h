#ifndef _PROXY_ROBOT_SNAPSHOT_CONSUMER_MGR_H_
#define _PROXY_ROBOT_SNAPSHOT_CONSUMER_MGR_H_

#include "ProxyRobotSnapshotConsumer.h"
#include "TcUnsMutex.h"
#include <vector>

typedef ProxyRobotSnapshotConsumer*                 PProxyRobotSnapshotConsumer;
typedef std::vector<PProxyRobotSnapshotConsumer>    PProxyRobotSnapshotConsumerVec;

class ProxyRobotSnapshotConsumerMgr
{
public:
    static ProxyRobotSnapshotConsumerMgr* GetInstance();
    virtual ~ProxyRobotSnapshotConsumerMgr(void);

    void SetMediaSourceMgr(PIMediaSourceMgrV2 mediaSourceMgr);

    int StartRobotSnapshot(const char* robotID, ushort channelNum);
    int StopRobotSnapshot(const char* robotID);

    int Snapshot(const TsMediaSourceID& mediaSourceID, TsMediaFrame& mediaFrame);
    int ReleaseSnapshot(const TsMediaSourceID& mediaSourceID);

private:
    ProxyRobotSnapshotConsumerMgr(void);
    ProxyRobotSnapshotConsumerMgr(const ProxyRobotSnapshotConsumerMgr& p_objProxyRobotSnapshotConsumerMgr);
    ProxyRobotSnapshotConsumerMgr& operator=(const ProxyRobotSnapshotConsumerMgr& p_objProxyRobotSnapshotConsumerMgr);

private:
    TcUnsMutex                          m_mutex;
    PIMediaSourceMgrV2                  m_mediaSourceMgr;
    PProxyRobotSnapshotConsumerVec      m_proxyRobotConsumerVec;
    PProxyRobotSnapshotConsumerVec      m_idleProxyRobotConsumerVec;
};

#endif //_PROXY_ROBOT_SNAPSHOT_CONSUMER_MGR_H_