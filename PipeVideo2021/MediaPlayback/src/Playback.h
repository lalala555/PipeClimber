#pragma once
#include "SrodCallback.h"
#include "SrodPlaybackDefine.pb.h"
#include "VlcPlayer.h"

class Playback
{
public:
    Playback();
    static Playback* InitInstance();
    static Playback* GetInstance();
    int InitPlayer(unsigned long wndId, lpMediaPlaybackCallback lpCallback, void* pUser);
    void UninitPlayer();
    int StartPlay(char* fileName);
    int StopPlay();
    int Snapshot(char* fileName, Srod::Playback::SnapshotInfo& snap);
    int PlayCtrl(Srod::Playback::PlaybackCtrlParam ctrl);
private:
    static Playback* m_instance;
    VlcPlayer* m_Player;

};

