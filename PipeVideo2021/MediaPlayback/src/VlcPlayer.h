#pragma once


//**********先定义ssize_t，否则编译错误
typedef __int64 ssize_t;

#include "SrodCallback.h"
#include "SrodPlaybackDefine.pb.h"
#include "vlc/vlc.h"
#include <list>

using namespace std;

class VlcPlayer
{
public:
    VlcPlayer(unsigned long wndId, lpMediaPlaybackCallback lpCallback, void* pUser);
    ~VlcPlayer();
    int StartPlay(char* fileName);
    int StopPlay();
    int Snapshot(char* fileName, Srod::Playback::SnapshotInfo& snap);
    int PlayCtrl(Srod::Playback::PlaybackCtrlParam ctrl);
private:
    int Open();
    void Close();
    static void EventCallback(const libvlc_event_t* event, void* data);
    void OnCB(const libvlc_event_t* event, void* data);
private:
    int m_handle;
    lpMediaPlaybackCallback m_pCallback;
    void* m_pUser;
    string m_strFileName;
    unsigned long m_wnd;
    Srod::Playback::PlaybackStatus m_status;
    recursive_mutex m_mutex;
private:
    libvlc_instance_t* m_inst;
    libvlc_media_player_t* m_player;
    libvlc_event_manager_t* m_evtMgr;
    list<libvlc_event_e> m_events;
};

