#include "VlcPlayer.h"
#include "SrodCallback.h"
#include "SrodError.pb.h"
#include "SrodCallbackType.pb.h"
#include <algorithm>
#include <thread>
#include <opencv2/opencv.hpp>
#include "OSHelper.h"
#include "StringHelper.h"

VlcPlayer::VlcPlayer(unsigned long wndId, lpMediaPlaybackCallback lpCallback, void* pUser)
{
    m_handle = -1;
    m_pCallback = lpCallback;
    m_pUser = pUser;
    m_inst = nullptr;
    m_player = nullptr;
    m_evtMgr = nullptr;
    m_wnd = wndId;

    /*<< "--intf=dummy"
    << "--no-osd"
    << "--no-loop"
    << "--no-video-title-show"
    << "--no-snapshot-preview"
    << "--no-ts-trust-pcr"
    << "--file-caching=1000"*/
    m_events.push_back(libvlc_MediaPlayerPlaying);
    m_events.push_back(libvlc_MediaPlayerPaused);
    m_events.push_back(libvlc_MediaPlayerStopped);
    m_events.push_back(libvlc_MediaPlayerEndReached);
    m_events.push_back(libvlc_MediaPlayerTimeChanged);
    m_events.push_back(libvlc_MediaPlayerPositionChanged);
    m_events.push_back(libvlc_MediaPlayerLengthChanged);
    m_events.push_back(libvlc_MediaPlayerSnapshotTaken);

    const char* argv[] = { "--no-snapshot-preview" };

    m_inst = libvlc_new(1, (const char* const*)argv);
    m_player = libvlc_media_player_new(m_inst);
    m_evtMgr = libvlc_media_player_event_manager(m_player);
    for (auto it = m_events.begin(); it != m_events.end(); it++)
        libvlc_event_attach(m_evtMgr, *it, EventCallback, this);
}

VlcPlayer::~VlcPlayer()
{
    for (auto it = m_events.begin(); it != m_events.end(); it++)
        libvlc_event_detach(m_evtMgr, *it, EventCallback, this);
    m_events.clear();
    m_evtMgr = nullptr;

    if (m_player != nullptr)
    {
        libvlc_media_player_stop(m_player);
        libvlc_media_player_release(m_player);
        m_player = nullptr;
    }

    if (m_inst != nullptr)
    {
        libvlc_release(m_inst);
        m_inst = nullptr;
    }

    m_status.Clear();
}

int VlcPlayer::StartPlay(char* fileName)
{
    m_strFileName = fileName;
    if (!OSHelper::IsFileExists(StringHelper::UTF8ToGB(m_strFileName)))
        return Srod::Error::SROD_ERR_NOT_FOUND;
    libvlc_media_t* pMedia = libvlc_media_new_path(m_inst, m_strFileName.c_str());
    libvlc_media_player_set_media(m_player, pMedia);
    libvlc_media_player_set_hwnd(m_player, (void*)m_wnd);
    libvlc_media_release(pMedia);
    //libvlc_time_t length = libvlc_media_player_get_length(m_player);
    return libvlc_media_player_play(m_player);
}

int VlcPlayer::StopPlay()
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    libvlc_media_player_stop(m_player);
    return ret;
}

int VlcPlayer::Snapshot(char* fileName, Srod::Playback::SnapshotInfo& snap)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;

    cv::VideoCapture srcFile(StringHelper::UTF8ToGB(m_strFileName));
    bool ok = srcFile.isOpened();
    if (!ok)
        return Srod::Error::SROD_ERR_FAILED;
    cv::Mat frame;
    libvlc_time_t time = libvlc_media_player_get_time(m_player);
    srcFile.set(cv::VideoCaptureProperties::CAP_PROP_POS_MSEC, (double)time);
    if (srcFile.read(frame))
        cv::imwrite(StringHelper::UTF8ToGB(fileName), frame);
    snap.set_play_time((int)time);

    return ret;
}

int VlcPlayer::PlayCtrl(Srod::Playback::PlaybackCtrlParam ctrl)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    float sd = 0.0;
    switch (ctrl.type())
    {
    case Srod::Playback::PLAYBACK_CTRL_TYPE::PAUSE:
        libvlc_media_player_set_pause(m_player, true);
        break;
    case Srod::Playback::PLAYBACK_CTRL_TYPE::RESUME:
        libvlc_media_player_play(m_player);
        // libvlc_media_player_set_pause(m_player, false);
        break;
    case Srod::Playback::PLAYBACK_CTRL_TYPE::SET_RATE:
        libvlc_media_player_set_rate(m_player, (float)ctrl.param() / 1000.0);
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_status.set_rate(ctrl.param());
        }
        break;
    case Srod::Playback::PLAYBACK_CTRL_TYPE::FRAME_FORWARD:
        libvlc_media_player_next_frame(m_player);
        break;
    case Srod::Playback::PLAYBACK_CTRL_TYPE::SET_POSITION:
        libvlc_media_player_set_position(m_player, (float)ctrl.param() / 1000.0);
        break;
    case Srod::Playback::PLAYBACK_CTRL_TYPE::SET_TIME:
        // sd = ctrl.param();
        libvlc_media_player_set_time(m_player, ctrl.param());
        // libvlc_media_player_play(m_player);

        break;
    default:
        ret = Srod::Error::SROD_ERR_NOT_IMPLEMENTED;
        break;
    }

    return ret;
}

void VlcPlayer::EventCallback(const libvlc_event_t* event, void* data)
{
    VlcPlayer* pPlayer = (VlcPlayer*)data;
    pPlayer->OnCB(event, data);
}

void VlcPlayer::OnCB(const libvlc_event_t* event, void* data)
{
    bool bCB = false;
    bool bEnd = false;
    long long nowTs = std::chrono::time_point_cast<std::chrono::milliseconds>(std::chrono::system_clock::now()).time_since_epoch().count();
    char buf[32] = { 0 };
    switch (event->type)
    {
    case libvlc_MediaPlayerPlaying:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_status.set_state(Srod::Playback::PLAYBACK_STATE::PLAYING);
        }
        bCB = true;
        break;
    case libvlc_MediaPlayerPaused:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_status.set_state(Srod::Playback::PLAYBACK_STATE::PAUSED);
            bCB = true;
        }
        break;
    case libvlc_MediaPlayerStopped:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_status.set_state(Srod::Playback::PLAYBACK_STATE::STOPPED);
            bCB = true;
        }
        break;
    case libvlc_MediaPlayerEndReached:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_status.set_state(Srod::Playback::PLAYBACK_STATE::STOPPED);
            bCB = true;
            bEnd = true;
        }
        break;
    case libvlc_MediaPlayerTimeChanged:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_status.set_play_time((int)libvlc_media_player_get_time(m_player));
            bCB = true;
        }
        break;
    case libvlc_MediaPlayerPositionChanged:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_status.set_position(libvlc_media_player_get_position(m_player));
            bCB = true;
        }
        break;
    case libvlc_MediaPlayerLengthChanged:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_status.set_length((int)libvlc_media_player_get_length(m_player));
            bCB = true;
        }
        break;
    case libvlc_MediaPlayerSnapshotTaken:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_status.set_play_time((int)libvlc_media_player_get_time(m_player));
            break;
        }
    default:
        break;
    }

    if (!bCB)
        return;
    if (m_pCallback != nullptr && bCB)
    {
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            char buf[1024] = { 0 };
            int size = m_status.ByteSizeLong();
            m_status.SerializeToArray(buf, 1024);
            m_pCallback(m_pUser, m_handle, Srod::CallBackType::CB_PLAYBACK_STATUS, Srod::Error::SROD_ERR_SUCCESS, buf, size, nullptr, nullptr);
        }
    }
    if (m_pCallback != nullptr && bEnd)
        m_pCallback(m_pUser, m_handle, Srod::CallBackType::CB_PLAYBACK_END, Srod::Error::SROD_ERR_SUCCESS, nullptr, 0, nullptr, nullptr);
}
