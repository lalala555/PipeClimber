#ifndef _UNS_MUTEX_CHECKER_H_
#define _UNS_MUTEX_CHECKER_H_

#include "TcUnsMutex.h"
#include "UsrCommonConst.h"
#include <string>
#include <map>
#include "TcUnsThread.h"
#include "BaseLogger.h"

class UnsMutexRecord
{
public:
    UnsMutexRecord(const char* file, int line, INT64 timeMsec);
    ~UnsMutexRecord();
    UnsMutexRecord(const UnsMutexRecord& p_objUnsMutexRecord);
    UnsMutexRecord& operator=(const UnsMutexRecord& p_objUnsMutexRecord);

    std::string     m_strFile;
    int             m_nLine;
    INT64           m_nTimeMsec;
};
typedef std::map<ulong, UnsMutexRecord> UnsMutexRecordMap;

class UnsMutexChecker : public TcUnsThread
{
public:
    static UnsMutexChecker* GetInstance();
    ~UnsMutexChecker(void);

    void SetSensitivity(INT64 sensitivityMsec);

    void AddMutex(TcUnsMutex* mutex, const char* file, int line);
    void DeleteMutex(TcUnsMutex* mutex);

    virtual int Thread();
private:
    UnsMutexChecker(void);

private:
    TcUnsMutex              m_mutex;
    UnsMutexRecordMap       m_mutexRecordMap;
    INT64                   m_nTimeMsec;
    INT64                   m_nSensitivityMsec;
};

#endif // _UNS_MUTEX_CHECKER_H_

