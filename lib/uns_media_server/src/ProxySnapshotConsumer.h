#ifndef _PROXY_SNAPSHOT_CONSUMER_H_
#define _PROXY_SNAPSHOT_CONSUMER_H_

#include "IMediaConsumer.h"
#include "UsrDomain.h"
#include "TcUnsMutex.h"

class ProxySnapshotConsumer : public IMediaConsumer
{
public:
    ProxySnapshotConsumer();
    virtual ~ProxySnapshotConsumer(void);

    int Snapshot(TsMediaFrame& mediaFrame, unsigned short timeout /*秒*/);
    int ReleaseSnapshot();

    //消费视频流数据
    void Consume(const TsMediaFrame* pmediaFrame);

private:
    TcUnsMutex			m_mutex;

    TsMediaFrameHead	m_frameHead;
    char*				m_pszDataBuff;
    unsigned int		m_nBuffSize;

    char*				m_pszCacheBuff;

    bool                m_bTestCache;
};
typedef ProxySnapshotConsumer* PProxySnapshotConsumer;

#endif // _PROXY_SNAPSHOT_CONSUMER_H_
