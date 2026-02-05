#include "ClientStorageRetrievalMgr.h"

ClientStorageRetrievalMgr* ClientStorageRetrievalMgr::GetInstance()
{
    static ClientStorageRetrievalMgr obj;
    return &obj;
}

ClientStorageRetrievalMgr::ClientStorageRetrievalMgr(void)
{
}
ClientStorageRetrievalMgr::~ClientStorageRetrievalMgr(void)
{
}

ClientRobotRetrievalSource* ClientStorageRetrievalMgr::FindUsableRetrieval(const char* robotID)
{
    ClientRobotRetrievalSource* pRetrieval = NULL;
    for (int i = 0; i < 2; ++i)
    {
        if (m_robotRetrievalSource[i].IsWorking())
            continue;

        pRetrieval = &m_robotRetrievalSource[i];
        pRetrieval->SetRobotID(robotID);
        break;
    }
    return pRetrieval;
}

