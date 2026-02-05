#ifndef _CLIENT_CONSUMER_MGR_H_
#define _CLIENT_CONSUMER_MGR_H_

#include "ClientConsumer.h"

#define MAX_CLIENT_CONSUMER     10

#include <map>

typedef std::map<int, PClientConsumer> PClientConsumerMap;

class ClientConsumerMgr
{
public:
    static ClientConsumerMgr* GetInstance();
    virtual ~ClientConsumerMgr(void);

    int InitPlayer(ulong playWnd);

    void UninitPlayer(int playID);

    PClientConsumer GetMediaConsumer(int playID);
    PClientConsumer GetBackupConsumer(ushort channelID);
private:
    ClientConsumerMgr(void);

private:
    TcUnsMutex                 m_mutex;
    PClientConsumerMap         m_ConsumerMap;
    ClientConsumer             m_arrConsumer[MAX_CLIENT_CONSUMER];
    ClientConsumer             m_arrBackupCunsumer[MAX_IPC_NUM];
};

#endif //_CLIENT_CONSUMER_MGR_H_