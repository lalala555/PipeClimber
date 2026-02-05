#include "UnsMutexChecker.h"
#include "TcUnsTime.h"
#include "UnsOutputDebug.h"
#include "USRError.h"
#include "BaseLogger.h"
UnsMutexRecord::UnsMutexRecord(const char* file, int line, INT64 timeMsec)
    : m_strFile(file)
    , m_nLine(line)
    , m_nTimeMsec(timeMsec)
{
}
UnsMutexRecord::~UnsMutexRecord()
{
}
UnsMutexRecord::UnsMutexRecord(const UnsMutexRecord& p_objUnsMutexRecord)
    : m_strFile(p_objUnsMutexRecord.m_strFile)
    , m_nLine(p_objUnsMutexRecord.m_nLine)
    , m_nTimeMsec(p_objUnsMutexRecord.m_nTimeMsec)
{
}
UnsMutexRecord& UnsMutexRecord::operator=(const UnsMutexRecord& p_objUnsMutexRecord)
{
    if (this == &p_objUnsMutexRecord)
        return *this;

    m_strFile = p_objUnsMutexRecord.m_strFile;
    m_nLine = p_objUnsMutexRecord.m_nLine;
    m_nTimeMsec = p_objUnsMutexRecord.m_nTimeMsec;

    return *this;
}


UnsMutexChecker* UnsMutexChecker::GetInstance()
{
    static UnsMutexChecker obj;
    return &obj;
}
UnsMutexChecker::UnsMutexChecker(void)
    : TcUnsThread("UnsMutexChecker")
{
    m_nTimeMsec = TcUnsTime::GetUpTimeMesc();
    m_nSensitivityMsec = 5000;
    TcUnsThread::SetRunInterval(50);
}
UnsMutexChecker::~UnsMutexChecker(void)
{
}

void UnsMutexChecker::SetSensitivity(INT64 sensitivityMsec)
{
    m_nSensitivityMsec = sensitivityMsec;
}

void UnsMutexChecker::AddMutex(TcUnsMutex* mutex, const char* file, int line)
{
    m_mutex.pri_Lock();
    m_mutexRecordMap.insert(std::make_pair((ulong)mutex, UnsMutexRecord(file, line, m_nTimeMsec)));
    m_mutex.pri_Unlock();
    //unsOutputDebugNTime("UnsMutex Lock {%p %s %d}\n", mutex, file, line);
}
void UnsMutexChecker::DeleteMutex(TcUnsMutex* mutex)
{
    m_mutex.pri_Lock();
    m_mutexRecordMap.erase((ulong)mutex);
    m_mutex.pri_Unlock();
    //unsOutputDebugNTime("UnsMutex Unlock {%p}\n", mutex);
}

int UnsMutexChecker::Thread()
{
    UnsMutexRecordMap tmpMutexRecprdMap;
    INT64 nTmpTimeMsec = TcUnsTime::GetUpTimeMesc();

    m_mutex.pri_Lock();
    m_nTimeMsec = nTmpTimeMsec;
    tmpMutexRecprdMap.insert(m_mutexRecordMap.begin(), m_mutexRecordMap.end());
    m_mutex.pri_Unlock();

    UnsMutexRecordMap::iterator iter = tmpMutexRecprdMap.begin();
    int nSize = tmpMutexRecprdMap.size();
    int nIndex = -1;
    for ( ; iter != tmpMutexRecprdMap.end(); ++iter)
    {
        nIndex++;
        INT64 nDeltaTimeMsec = nTmpTimeMsec - iter->second.m_nTimeMsec;
        if (nDeltaTimeMsec < m_nSensitivityMsec)
            continue;

#if defined(__WIN32__) || defined(_WIN32)
        unsOutputDebugNTime("UnsMutex %d/%d at {%s %d} waste:%lld exceed expectation\n", nIndex, nSize, iter->second.m_strFile.c_str(), iter->second.m_nLine, nDeltaTimeMsec);
#else
        int nPos = iter->second.m_strFile.find_last_of(SPLIT_CHAR);
        std::string strTmp(iter->second.m_strFile.substr(nPos + 1));
        LogFileInfo("mutex.log", "UnsMutex %d/%d at {%s %d} waste:%lld exceed expectation\n", nIndex, nSize, strTmp.c_str(), iter->second.m_nLine, nDeltaTimeMsec);
#endif
    }
    return USR_SUCCESS;
}
