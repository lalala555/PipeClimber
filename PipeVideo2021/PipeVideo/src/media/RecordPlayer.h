#pragma once
#include "SrodCallback.h"
#include "SrodPipeVideoDefine.pb.h"
#include "SrodPlaybackDefine.pb.h"
#include <mutex>

using namespace std;

class RecordPlayer
{
public:
    RecordPlayer();
    int InitPlayback(unsigned long wndId, lpPipeVideoCallback lpCallback, void* pUser);
    void UninitPlayback();
    int StartPlayback(Srod::PipeVideo::VideoRecord record);
    int StopPlayback();
    int Snapshot(char* fileName, Srod::Playback::SnapshotInfo& snap);
    int PlaybackCtrl(Srod::Playback::PlaybackCtrlParam ctrl);
    int OnPlaybackCB(int handle, int type, int error, void* pInParam, int inLength);
    int GetPlayingRecord(Srod::PipeVideo::VideoRecord& record);
private:
    unsigned long                  m_WinID;
    lpPipeVideoCallback            m_pCallback;
    void*                          m_pUser;
    Srod::PipeVideo::VideoRecord   m_record;
    Srod::Playback::PlaybackStatus m_status;
    recursive_mutex                m_mutex;
};

