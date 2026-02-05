#pragma once
#include "SrodMediaDefine.pb.h"
#include "SrodCallback.h"
#include "SrodPipeVideoDefine.pb.h"

class MediaPlayer
{
public:
    MediaPlayer();
    void OnMediaCB(int handle, int type, int error, void* pInParam, int inLength);
    bool IsRecording();
    bool IsRecordPaused();
    int CameraCtrl(Srod::Media::CameraCtrlParam& param);
    int StartPlay(int handle, Srod::Media::MediaSourceInfo& mediaSource, unsigned long wndId, lpPipeVideoCallback lpCallback, void* pUser);
    int StopPlay();
    int ReStartPlay();
    int StartRecord(Srod::PipeVideo::VideoRecord& record);
    void GetRecordingRecord(Srod::PipeVideo::VideoRecord& record);
    int Snapshot(char* fileName, int& recordTime);
    int PauseRecord(bool pause);
    int StopRecord();
private:
    bool                         m_bPlaying;
    bool                         m_bRecording;
    bool                         m_bRecordPaused;
    int                          m_pvHandle;
    lpPipeVideoCallback          m_pCallback;
    void*                        m_pUser;
    int                          m_handle;
    unsigned long                m_wndId;
    Srod::Media::MediaSourceInfo m_mediaSource;
    Srod::PipeVideo::VideoRecord m_record;
};

