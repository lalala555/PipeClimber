#ifndef _CLIENT_STORAGE_RETRIEVAL_MGR_H_
#define _CLIENT_STORAGE_RETRIEVAL_MGR_H_

#include "ClientRobotRetrievalSource.h"

class ClientStorageRetrievalMgr
{
public:
    static ClientStorageRetrievalMgr* GetInstance();
    virtual ~ClientStorageRetrievalMgr(void);

    virtual ClientRobotRetrievalSource* FindUsableRetrieval(const char* robotID);

    ClientRobotRetrievalSource* GetClientRobotRetrievalSource()
    {
        return &m_robotRetrievalSource[0];
    }
private:
    ClientStorageRetrievalMgr(void);

    ClientRobotRetrievalSource      m_robotRetrievalSource[2];//一个用于回放，一个用于备份
};

#endif //_CLIENT_STORAGE_RETRIEVAL_MGR_H_