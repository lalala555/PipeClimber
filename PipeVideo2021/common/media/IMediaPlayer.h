#ifndef _IMEDIAPLAYER_H_
#define _IMEDIAPLAYER_H_

#include "SrodCallback.h"
#include <iostream>

class IMediaPlayer
{
public:
    IMediaPlayer(void) {}
    virtual ~IMediaPlayer(void) {}

    virtual void setPlayWnd(long long p_playWnd) = 0;
    virtual void setPreWnd(long long p_playWnd) = 0;
    virtual void setDeviceType(int p_type) = 0;
    virtual void setCBPlayStatus(lpMediaStatusCallback p_cbStatus, void* p_dwUser) = 0;
    virtual void setStretch(bool p_bStretch) = 0;
    virtual void resizeWindow(int p_width, int p_height) = 0;
    virtual int audioOn() = 0;
    virtual int audioOff() = 0;

    virtual int setOSD(void* p_videoOSD, int p_len) = 0;
    virtual int modifyOSD(int p_osdType, const char* p_osdName, const char* p_newText) = 0;
    virtual int disableOSD(int p_osdType, int p_disable) = 0;

    virtual int startRecord(const char* p_file, int width, int height, lpRecordStatusCallback p_cbFunc, void* p_dwUser) = 0;
    virtual int pauseRecord(int p_pause) = 0;
    virtual int stopRecord(bool p_forceStop) = 0;

    virtual int snapshot(const char* p_file) = 0;
    virtual int setWindow(int p_width, int p_height) = 0;

    virtual void close() = 0;
    virtual void closePre() = 0;
    virtual void RearCameraShow(bool flag) = 0;

    static void __stdcall consumeFrameCallback(void* p_srodFrame, void* dwUser)
    {
        if (nullptr == dwUser)
            return;
        IMediaPlayer* player = (IMediaPlayer*)dwUser;
        if (player)
            player->consumeFrame(p_srodFrame);
    }

    static void __stdcall NoVideoCallback(int p_vidoe, int p_audio, void* dwUser)
    {
        if (nullptr == dwUser)
            return;
        IMediaPlayer* player = (IMediaPlayer*)dwUser;
        if (player)
            player->noData(p_vidoe, p_audio);
    }
private:
    virtual void consumeFrame(void* p_srodFrame) = 0;
    virtual void noData(int p_vidoe, int p_audio) = 0;

private:
    IMediaPlayer(const IMediaPlayer& p_objIMediaPlayer) = delete;
    IMediaPlayer& operator=(const IMediaPlayer& p_objIMediaPlayer) = delete;

public:
    static bool m_enableHardwareAcceleration;
};

#endif //_IMEDIAPLAYER_H_