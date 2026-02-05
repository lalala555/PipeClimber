#include "SrodPlayerApi.h"
#include "MediaFactory.h"
#include "IMediaPlayer.h"
#include "../MediaPlayer/src/SrodMediaInfo.h"

void SROD_Player_Enable_Hardware_Acceleration(int p_enable)
{
    IMediaPlayer::m_enableHardwareAcceleration = p_enable;
}

long long SROD_Player_Init(int p_deviceType, long long p_playWnd)
{
    IMediaPlayer* player = MediaFactory::createPlayer();
    player->setDeviceType(p_deviceType);
    player->setPlayWnd(p_playWnd);
    return (long long)player;
}

void SROD_Preview_Init(long long p_playHandle, long long p_playWnd)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    if (player)
        player->setPreWnd(p_playWnd);
}

SROD_C_API void SROD_Preview_UnInit(long long p_playHandle)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    if (player)
        player->closePre();
}

SROD_C_API void SROD_RearCamera_Show(long long p_playHandle, bool flag)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    if (player)
        player->RearCameraShow(flag);
}

void SROD_Player_Uninit(long long p_playHandle)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    if (player)
    {
        player->close();
        delete player;
    }

}

void SROD_Player_SetCBPlayStatus(long long p_playHandle, lpMediaStatusCallback p_cbStatus, void* p_user)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    player->setCBPlayStatus(p_cbStatus, p_user);
}

void SROD_Player_SetStretch(long long p_playHandle, int p_bStretch)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    player->setStretch(p_bStretch);
}

void SROD_Player_ResizeWindow(long long p_playHandle, int p_width, int p_height)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    player->resizeWindow(p_width, p_height);
}

int SROD_Player_AudioOn(long long p_playHandle)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    return player->audioOn();
}

int SROD_Player_AudioOff(long long p_playHandle)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    return player->audioOff();
}

int SROD_Player_SetOSD(long long p_playHandle, void* p_videoOSD, int p_len)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    return player->setOSD(p_videoOSD, p_len);
}

int SROD_Player_SetOSDWindow(long long p_playHandle, int p_width, int p_height)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    return player->setWindow(p_width, p_height);
}

int SROD_Player_ModifyOSD(long long p_playHandle, int p_osdType, const char* p_osdName, const char* p_newText)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    return player->modifyOSD(p_osdType, p_osdName, p_newText);
}

int SROD_Player_DisableOSD(long long p_playHandle, int p_osdType, int p_disable)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    return player->disableOSD(p_osdType, p_disable);
}

int SROD_Player_StartRecord(long long p_playHandle, const char* p_file, int width, int height, lpRecordStatusCallback p_cbFunc, void* p_dwUser)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    return player->startRecord(p_file, width, height, p_cbFunc, p_dwUser);
}

int SROD_Player_PauseRecord(long long p_playHandle, int p_pause)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    return player->pauseRecord(p_pause);
}

int SROD_Player_StopRecord(long long p_playHandle, int p_forceStop)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    return player->stopRecord(p_forceStop);
}

int SROD_Player_Snapshot(long long p_playHandle, const char* p_file)
{
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    return player->snapshot(p_file);
}

int SROD_Player_GetDuration(const char* p_file, long long* p_duration, unsigned char* p_data)
{
    return SrodMediaInfo::GetMediaDuration(p_file, p_duration, p_data);
}
int SROD_Player_GetSize(const char* p_file, int & width, int & height)
{
    return SrodMediaInfo::GetSize(p_file, width, height);
}

SROD_C_API int SROD_HWMedia_Init(const char* p_file, long long* p_duration, unsigned char* p_data)
{
    /*if (nullptr == strstr(p_url, "rtsp"))
    {
        char szStreamUri[128] = { 0 };
        int nRet = GetStreamUri(p_url, p_user, p_pwd, p_streamID, szStreamUri);
        if (Srod::Error::SROD_ERR_SUCCESS != nRet)
            return nRet;
        m_strUri = std::string(szStreamUri);
    }
    else
        m_strUri = std::string(p_url);
    m_user = std::string(p_user);
    m_pwd = std::string(p_pwd);

    m_bFirst = true;
    m_rtspSession = std::make_shared<RtspSession>();
    m_rtspSession->setURL(m_strUri.c_str(), p_user, p_pwd);
    IMediaPlayer::consumeFrameCallback
    m_rtspSession->setFrameCallback(RtspMediaSource::callbackConnected, RtspMediaSource::callbackFrame, nullptr, this);
    m_rtspSession->setChannelID(1);*/
    return 0;
}
