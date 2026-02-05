#ifndef _STORAGE_RETRIEVAL_MGR_H_
#define _STORAGE_RETRIEVAL_MGR_H_

#include "RobotStorageRetrieval.h"

class StorageRetrievalMgr
{
public:
    StorageRetrievalMgr(void);
    virtual ~StorageRetrievalMgr(void);

public:
    virtual PRobotStorageRetrieval FindUsableRetrieval(const char* robotID) = 0;

private:
    StorageRetrievalMgr(const StorageRetrievalMgr& p_objStorageRetrievalMgr);
    StorageRetrievalMgr& operator=(const StorageRetrievalMgr& p_objStorageRetrievalMgr);
};

#endif //_STORAGE_RETRIEVAL_MGR_H_