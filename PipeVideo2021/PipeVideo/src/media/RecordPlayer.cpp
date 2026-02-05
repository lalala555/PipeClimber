#include "RecordPlayer.h"
#include "SrodError.pb.h"
#include "SrodCallBackType.pb.h"
#include "SrodPlaybackApi.h"
#include "PBSerializer.h"

int CALLBACK MediaPlaybackCallback(
    void* pUser,
    int handle,
    int type,
    int error,
    void* pInParam,
    int inLength,
    void* pOutParam,
    int* outLength
)
{
    RecordPlayer* pPlayer = (RecordPlayer*)pUser;
    pPlayer->OnPlaybackCB(handle, type, error, pInParam, inLength);
    return 0;
}

RecordPlayer::RecordPlayer()
{
    m_pCallback = nullptr;
    m_pUser = nullptr;
    m_status.Clear();

}

int RecordPlayer::InitPlayback(unsigned long wndId, lpPipeVideoCallback lpCallback, void* pUser)
{
    m_pCallback = lpCallback;
    m_pUser = pUser;
    return SROD_Playback_Init(wndId, MediaPlaybackCallback, this);
}

void RecordPlayer::UninitPlayback()
{
    SROD_Playback_UnInit();
}

int RecordPlayer::StartPlayback(Srod::PipeVideo::VideoRecord record)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    ret = SROD_Playback_StartPlayback((char*)record.file_name().c_str());
    m_record = record;
    return ret;
}

int RecordPlayer::StopPlayback()
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    ret = SROD_Playback_StopPlayback();
    m_status.Clear();
    m_record.Clear();
    return ret;
}

int RecordPlayer::Snapshot(char* fileName, Srod::Playback::SnapshotInfo& snap)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    char buf[1024];
    int length = 1024;
    ret = SROD_Playback_Snapshot(fileName, buf, &length);
    ret = PBSerializer<Srod::Playback::SnapshotInfo>::ParseFromArray(snap, buf, length);
    return ret;
}

int RecordPlayer::PlaybackCtrl(Srod::Playback::PlaybackCtrlParam ctrl)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    char buf[1024];
    int length = 1024;
    ret = PBSerializer<Srod::Playback::PlaybackCtrlParam>::SerializeToArray(ctrl, buf, &length);

    ret = SROD_Playback_PlaybackCtrl(buf, length);

    return ret;
}

int RecordPlayer::OnPlaybackCB(int handle, int type, int error, void* pInParam, int inLength)
{
    switch (type)
    {
    case Srod::CallBackType::CB_PLAYBACK_END:
        break;
    case Srod::CallBackType::CB_PLAYBACK_STATUS:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            PBSerializer<Srod::Playback::PlaybackStatus>::ParseFromArray(m_status, pInParam, inLength);
        }
        break;
    default:
        break;
    }

    if (m_pCallback)
        m_pCallback(m_pUser, 0, type, error, pInParam, inLength, nullptr, nullptr);

    return 0;
}

int RecordPlayer::GetPlayingRecord(Srod::PipeVideo::VideoRecord& record)
{
    record = m_record;
    return 0;
}

