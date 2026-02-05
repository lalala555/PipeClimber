#include "IRobotMediaSource.h"
#include "USRError.h"
#include "IMediaSourceMgrV2.h"

IRobotMediaSource::IRobotMediaSource()
{
    ResetMediaStatus();
}

IRobotMediaSource::~IRobotMediaSource(void)
{
}


void IRobotMediaSource::SetMediaSourceMgr(IMediaSourceMgrV2* mediaSourceMgr)
{
	m_mediaSourceMgr = mediaSourceMgr;
}

int IRobotMediaSource::InitMedia(const TsMediaSourceID& mediaSourceID, const PIMediaConsumer pConsumer)
{
    PIMediaSource pSource = GetMediaSource(mediaSourceID.nChannelID);
    if (NULL == pSource)
        return USR_ERR_SYS_NOT_FOUND;

    if (ENM_MEDIA_SOURCES_STATUS_IDLE == pSource->GetStatus())
        pSource->SetMediaSourceID(mediaSourceID);

    int nRet = pSource->AddConsumer(pConsumer);
    if (USR_SUCCESS != nRet)
        return nRet;

    //启动数据源连接
    pSource->Start();

    return USR_SUCCESS;
}

void IRobotMediaSource::UninitMedia(const TsMediaSourceID& mediaSourceID, const int consumerID)
{
    PIMediaSource pSource = GetMediaSource(mediaSourceID.nChannelID);
    if (NULL == pSource)
        return ;

    pSource->DeleteConsumer(consumerID);
}

bool IRobotMediaSource::CheckMediaStatus(TsRobotMediaStatus& status)
{
    bool bStatusChanged = false;
    PIMediaSource pSource = NULL;
    for (int i = 0; i < m_MediaStatus.nCameraNum; ++i)
    {
        PIMediaSource pSource = GetMediaSource(i + 1);
        if (NULL == pSource)
            continue;

        int nStatus = pSource->GetMediaStatus();
        if (m_MediaStatus.arrStatus[i].nMediaStatus == nStatus)
            continue;

        m_MediaStatus.arrStatus[i].nMediaStatus = nStatus;
        bStatusChanged = true;
    }
    if (bStatusChanged)
        memcpy(&status, &m_MediaStatus, sizeof(TsRobotMediaStatus));

    return bStatusChanged;
}

void IRobotMediaSource::GetMediaStatus(TsRobotMediaStatus& mediaStatus)
{
    memcpy(&mediaStatus, &m_MediaStatus, sizeof(mediaStatus));
}

void IRobotMediaSource::InitMediaStatus(const char* robotID, ushort cameraNum)
{
    strcpy(m_MediaStatus.szRobotID, robotID);
    m_MediaStatus.nCameraNum = cameraNum;

    for (int i = 0; i < cameraNum; ++i)
    {
        m_MediaStatus.arrStatus[i].nChannelID = i + 1;
        m_MediaStatus.arrStatus[i].nMediaStatus = USR_ERR_MEDIA_NO_DATA;
    }
}

void IRobotMediaSource::ResetMediaStatus()
{
    UNS_ZERO(m_MediaStatus);
}


void IRobotMediaSource::UpdateMediaStatus(ushort channelID, int status)
{
    if (channelID > MAX_IPC_NUM)
        return;

    m_MediaStatus.arrStatus[channelID - 1].nMediaStatus = status;
    if (NULL == m_mediaSourceMgr)
        return;

    m_mediaSourceMgr->NotifyMediaStatus(m_MediaStatus);
}

const char* IRobotMediaSource::GetRobotID()const
{
    return m_MediaStatus.szRobotID;
}