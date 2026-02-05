#include "SrodLicenseApi.h"
#include "SrodError.pb.h"
#include "Playback.h"
#include "PBSerializer.h"

SROD_C_API int SROD_Playback_Init(unsigned long p_wndId, lpMediaPlaybackCallback p_lpCallback, void* p_pUser)
{
    Playback::InitInstance();
    return Playback::GetInstance()->InitPlayer(p_wndId, p_lpCallback, p_pUser);
}

SROD_C_API void SROD_Playback_UnInit()
{
    if (Playback::GetInstance() == nullptr)
        return;
    Playback::GetInstance()->UninitPlayer();

}

SROD_C_API int SROD_Playback_StartPlayback(char* p_fileName)
{
    if (Playback::GetInstance() == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    int ret = Playback::GetInstance()->StartPlay(p_fileName);
    return ret;

}

SROD_C_API int SROD_Playback_StopPlayback()
{
    if (Playback::GetInstance() == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    int ret = Playback::GetInstance()->StopPlay();
    return ret;
}

SROD_C_API int SROD_Playback_Snapshot(char* p_fileName, void* p_pOutParam, int* p_outLength)
{
    if (Playback::GetInstance() == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    Srod::Playback::SnapshotInfo snap;
    int ret = Playback::GetInstance()->Snapshot(p_fileName, snap);
    ret = PBSerializer<Srod::Playback::SnapshotInfo>::SerializeToArray(snap, p_pOutParam, p_outLength);
    return ret;
}

SROD_C_API int SROD_Playback_PlaybackCtrl(void* p_pInParam, int p_inLength)
{
    if (Playback::GetInstance() == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::Playback::PlaybackCtrlParam ctrl;
    ret = PBSerializer<Srod::Playback::PlaybackCtrlParam>::ParseFromArray(ctrl, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    ret = Playback::GetInstance()->PlayCtrl(ctrl);
    return ret;
}


