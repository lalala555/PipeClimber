#include "MediaPlayer.h"
#include "SrodCallBackType.pb.h"
#include "SrodError.pb.h"

int CALLBACK MediaCallback(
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
    MediaPlayer* pPlayer = (MediaPlayer*)pUser;
    pPlayer->OnMediaCB(handle, type, error, pInParam, inLength);
    return 0;
}

MediaPlayer::MediaPlayer()
{
    m_bPlaying = false;
    m_bRecording = false;
    m_bRecordPaused = false;
    m_pvHandle = -1;
    m_pCallback = nullptr;
    m_pUser = nullptr;
    m_wndId = 0;
    m_handle = -1;
}

void MediaPlayer::OnMediaCB(int handle, int type, int error, void* pInParam, int inLength)
{
    switch (type)
    {
    case Srod::CallBackType::CB_NETWORK_DISCONNECT:
        break;
    default:
        break;
    }

    if (m_pCallback)
        m_pCallback(m_pUser, m_pvHandle, type, error, pInParam, inLength, nullptr, nullptr);
}

bool MediaPlayer::IsRecording()
{
    return m_bRecording;
}

bool MediaPlayer::IsRecordPaused()
{
    return m_bRecordPaused;
}

int MediaPlayer::CameraCtrl(Srod::Media::CameraCtrlParam& param)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    return ret;
}

int MediaPlayer::StartPlay(int handle, Srod::Media::MediaSourceInfo& mediaSource, unsigned long wndId, lpPipeVideoCallback lpCallback, void* pUser)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    m_pvHandle = handle;
    m_wndId = wndId;
    m_pCallback = lpCallback;
    m_pUser = pUser;
    m_mediaSource = mediaSource;

    //调用媒体库接口

    m_bPlaying = true;

    return ret;
}

int MediaPlayer::StopPlay()
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    if (!m_bPlaying)
        return ret;

    //调用媒体库接口

    m_bPlaying = false;
    m_bRecording = false;
    m_bRecordPaused = false;
    m_pvHandle = -1;
    m_handle = -1;

    return ret;
}

int MediaPlayer::ReStartPlay()
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;

    StopPlay();

    //调用媒体库接口

    return ret;
}

int MediaPlayer::StartRecord(Srod::PipeVideo::VideoRecord& record)
{
    m_record = record;
    int ret = Srod::Error::SROD_ERR_SUCCESS;

    //调用媒体库接口

    m_bRecording = true;

    return ret;
}

void MediaPlayer::GetRecordingRecord(Srod::PipeVideo::VideoRecord& record)
{
    record = m_record;
}

int MediaPlayer::Snapshot(char* fileName, int& recordTime)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;

    if (!m_bRecording)
        recordTime = 0;

    //调用媒体库接口

    return ret;
}

int MediaPlayer::PauseRecord(bool pause)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;

    if (!m_bRecording)
        return ret;

    //调用媒体库接口

    m_bRecordPaused = pause;
    return ret;
}

int MediaPlayer::StopRecord()
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;

    if (!m_bRecording)
        return ret;

    //调用媒体库接口

    m_bRecording = false;
    m_bRecordPaused = false;
    return ret;
}

