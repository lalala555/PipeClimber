#include "IMediaSourceMgrV2.h"
#include "USRError.h"
#include "TcUnsTime.h"
#include <memory.h>

IMediaSourceMgrV2::IMediaSourceMgrV2(void)
    : TcUnsThread("MediaSourceManager")
    , m_cbMediaStatus(NULL)
    , m_dwUser(0)
    , m_nMediaSensitivity(10)
{
}

IMediaSourceMgrV2::~IMediaSourceMgrV2(void)
{
}

void IMediaSourceMgrV2::SetMediaSensitivity(ushort sencond)
{
    m_nMediaSensitivity = sencond;
}

void IMediaSourceMgrV2::SetCallbackMediaStatus(funcCBMediaStatusV2 cbFun, ulong dwUser)
{
    m_cbMediaStatus = cbFun;
    m_dwUser = dwUser;
}

int IMediaSourceMgrV2::InitMedia(const TsMediaSourceID& mediaSourceID, const PIMediaConsumer pConsumer)
{
    LOCK_UNSMUTEX(m_mutex);
    PIRobotMediaSourceMap::iterator iter = m_MediaSourceMap.find(mediaSourceID.sRobotID);
    if (m_MediaSourceMap.end() == iter)
    {
        PIRobotMediaSource pSource = GetMediaSource(mediaSourceID.sRobotID);
        if (NULL == pSource)
            return USR_ERR_SYS_NOT_FOUND;

        iter = m_MediaSourceMap.insert(m_MediaSourceMap.begin(), std::make_pair(mediaSourceID.sRobotID, pSource));
    }

    int nRet = iter->second->InitMedia(mediaSourceID, pConsumer);
    if (USR_SUCCESS != nRet)
        return nRet;

    //启动数据源检测线程
    TcUnsThread::Start();

    return USR_SUCCESS;
}
void IMediaSourceMgrV2::UninitMedia(const TsMediaSourceID& mediaSourceID, const int consumerID)
{
    LOCK_UNSMUTEX(m_mutex);
    PIRobotMediaSourceMap::iterator iter = m_MediaSourceMap.find(mediaSourceID.sRobotID);
    if (m_MediaSourceMap.end() == iter)
        return ;

    iter->second->UninitMedia(mediaSourceID, consumerID);
    //m_MediaSourceMap.clear();
}

int IMediaSourceMgrV2::GetMediaStatus(const char* robotID, TsRobotMediaStatus& mediaStatus)
{
    LOCK_UNSMUTEX(m_mutex);
    PIRobotMediaSourceMap::iterator iter = m_MediaSourceMap.find(robotID);
    if (m_MediaSourceMap.end() == iter)
        return USR_ERR_SYS_NOT_FOUND;

    iter->second->GetMediaStatus(mediaStatus);
    return USR_SUCCESS;
}

bool IMediaSourceMgrV2::AfterThreadStop()
{
    LOCK_UNSMUTEX(m_mutex);
    PIRobotMediaSourceMap::iterator iter = m_MediaSourceMap.begin();
    for ( ; iter != m_MediaSourceMap.end(); ++iter)
        iter->second->StopMedia();
    m_MediaSourceMap.clear();
    return true;
}

void IMediaSourceMgrV2::DeleteRobot(const char* robotID)
{
    //LOCK_UNSMUTEX(m_mutex);
    PIRobotMediaSourceMap::iterator iter = m_MediaSourceMap.find(robotID);
    if (m_MediaSourceMap.end() == iter)
        return ;

    m_MediaSourceMap.erase(iter);
}

int IMediaSourceMgrV2::Thread()
{
   // CheckMediaStatus();

    CheckMediaSource();

    TcUnsTime::Wait(500);
    return USR_SUCCESS;
}

void IMediaSourceMgrV2::CheckMediaStatus()
{
    TsRobotMediaStatus mediaStatus;
    LOCK_UNSMUTEX(m_mutex);

    PIRobotMediaSourceMap::iterator iter = m_MediaSourceMap.begin();
    for ( ; iter != m_MediaSourceMap.end(); ++iter)
    {
        if (!iter->second->CheckMediaStatus(mediaStatus))
            continue;

        if (NULL == m_cbMediaStatus)
            continue;

        m_cbMediaStatus(&mediaStatus, m_dwUser);
    }
}

void IMediaSourceMgrV2::UpdateMediaStatus(const char* robotID)
{
    if (NULL == m_cbMediaStatus)
        return;

    TsRobotMediaStatus mediaStatus;
    PIRobotMediaSourceMap::iterator iter = m_MediaSourceMap.find(robotID);
    if (m_MediaSourceMap.end() == iter)
        return ;

    iter->second->GetMediaStatus(mediaStatus);
    m_cbMediaStatus(&mediaStatus, m_dwUser);
}

void IMediaSourceMgrV2::NotifyMediaStatus(const TsRobotMediaStatus& mediaStatus)
{
    if (NULL == m_cbMediaStatus)
        return;

    m_cbMediaStatus((TsRobotMediaStatus*)&mediaStatus, m_dwUser);
}
