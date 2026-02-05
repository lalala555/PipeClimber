#include "UsrMediaSdk.h"
#include "TcMediaSdk.h"
#include "USRError.h"
#include "TcUnsThread.h"
#include "USRPlayer.h"
#include "TcUnsTime.h"
#include "TcUnsSocket.h"
#include "UnsVersionTool.h"
#include "ClientConsumer.h"
#include "BaseLogger.h"
#include "ClientStorageRetrievalMgr.h"
#include "ClientConsumerMgr.h"
#include "ClientMediaSourceMgr.h"
#include "UnsVersion.h"
#include "WinAudioCapture.h"
#include "UnsSerializationTool.h"

void USR_Player_Enable_Hardware_Acceleration(char enable)
{
    SDLRender::EnableHardwareAcceleration(enable);
}

int USR_Player_Init(ulong playWnd)
{
    MediaInfo("%s: %u\n", __FUNCTION__, playWnd);

    RecodeVersion("./log/version.log", ENM_DVS_SDK, CLIENT_SDK_VERSION, __DATE__);
    ClientConsumerMgr* pConsumerMgr = ClientConsumerMgr::GetInstance();
    return pConsumerMgr->InitPlayer(playWnd);
}

void USR_Player_SetCBPlayStatus(int playID, funcCBPlayStatus cbFun, ulong dwUser)
{
    MediaInfo("%s: %d %p %u\n", __FUNCTION__, playID, cbFun, dwUser);
    ClientConsumerMgr* pConsumerMgr = ClientConsumerMgr::GetInstance();
    PClientConsumer pConsumer = (PClientConsumer)pConsumerMgr->GetMediaConsumer(playID);
    if (NULL == pConsumer)
        return;

    pConsumer->SetCBPlayStatus(cbFun, dwUser);
}

void USR_Player_Uninit(int playID)
{
    MediaInfo("%s: %d\n", __FUNCTION__, playID);
    ClientConsumerMgr::GetInstance()->UninitPlayer(playID);
}

void USR_Player_SetStretch(int playerID, char p_bStretch)
{
    MediaInfo("%s: %u %d\n", __FUNCTION__, playerID, p_bStretch);
    ClientConsumerMgr* pConsumerMgr = ClientConsumerMgr::GetInstance();
    PClientConsumer pConsumer = (PClientConsumer)pConsumerMgr->GetMediaConsumer(playerID);
    if (NULL == pConsumer)
        return ;

    USRPlayer* pPlayer = pConsumer->GetPlayer();
    pPlayer->SetStretch(p_bStretch);
}

void USR_Player_ResizeWindow(int playerID, int width, int height)
{
    MediaInfo("%s: %u %d %d\n", __FUNCTION__, playerID, width, height);
    ClientConsumerMgr* pConsumerMgr = ClientConsumerMgr::GetInstance();
    PClientConsumer pConsumer = (PClientConsumer)pConsumerMgr->GetMediaConsumer(playerID);
    if (NULL == pConsumer)
        return ;

    USRPlayer* pPlayer = pConsumer->GetPlayer();
    pPlayer->ResizeWindow(width, height);
}

int USR_Player_Snapshot(int playerID, const char* filename, SrodFilterFont* filterfont, SrodFilterText* filtertext, int size)
{
    MediaInfo("%s: %u %s\n", __FUNCTION__, playerID, filename);
    ClientConsumerMgr* pConsumerMgr = ClientConsumerMgr::GetInstance();
    PClientConsumer pConsumer = (PClientConsumer)pConsumerMgr->GetMediaConsumer(playerID);
    if (NULL == pConsumer)
        return USR_ERR_SYS_NOT_READY;
    USRPlayer* pPlayer = pConsumer->GetPlayer();
    pPlayer->SetImageFilters(filterfont, filtertext, size);
    return pPlayer->LocalSnapshot(filename);
}

int USR_Player_Decode(int playerID, unsigned char* data, int dataLen, unsigned short encodeType)
{
    MediaInfo("%s: %u %p %d %d\n", __FUNCTION__, playerID, data, dataLen, encodeType);
    ClientConsumerMgr* pConsumerMgr = ClientConsumerMgr::GetInstance();
    PClientConsumer pConsumer = (PClientConsumer)pConsumerMgr->GetMediaConsumer(playerID);
    if (NULL == pConsumer)
        return USR_ERR_SYS_NOT_READY;

    USRPlayer* pPlayer = pConsumer->GetPlayer();
    return pPlayer->Play(data, dataLen, encodeType);
}

int USR_LiveMedia_SetRobotInfo(const char* robotID, int cameraNum)
{
    MediaInfo("%s:%s %d\n", __FUNCTION__, robotID, cameraNum);
    ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();
    pSourceMgr->SetRobotInfo(robotID, cameraNum);

    return USR_SUCCESS;
}
void USR_LiveMedia_SetMediaStatus(const TsRobotMediaStatus* mediaStats)
{
    const TsChannelMediaStatus* arrStatus = mediaStats->arrStatus;
    MediaInfo("%s: %p %s %d{%d, %d, %d, %d}\n", __FUNCTION__, mediaStats, mediaStats->szRobotID, mediaStats->nCameraNum,
              arrStatus[0].nMediaStatus, arrStatus[1].nMediaStatus, arrStatus[2].nMediaStatus, arrStatus[3].nMediaStatus);

    ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();
    pSourceMgr->SetMediaStatus(*mediaStats);
}

void USR_LiveMedia_SetMediaSensitivity(ushort seconds)
{
    MediaInfo("%s: %u s\n", __FUNCTION__, seconds);
    ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();
    pSourceMgr->SetMediaSensitivity(seconds);
}
void USR_LiveMedia_SetStreamKeeping(char keepingFlag)
{
    MediaInfo("%s: %d\n", __FUNCTION__, keepingFlag);
    ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();
    pSourceMgr->SetStreamKeeping(keepingFlag);
}
void USR_LiveMedia_SetCBMediaStatus(funcCBMediaStatusV2 cbFunc, ulong dwUser)
{
    MediaInfo("%s: %p 0x%x\n", __FUNCTION__, cbFunc, dwUser);
    ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();
    pSourceMgr->SetCallbackMediaStatus(cbFunc, dwUser);
}
void USR_LiveMedia_SetUnsAddr(const char* unsIP, const int unsPort)
{
    MediaInfo("%s:%s %d\n", __FUNCTION__, unsIP, unsPort);
    ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();
    pSourceMgr->SetUnsAddr(unsIP, unsPort);
}
void USR_LiveMedia_SetLoginUser(const char* name, const char* pwd)
{
    MediaInfo("%s:%s %s\n", __FUNCTION__, name, pwd);
    ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();
    pSourceMgr->SetLoginUser(name, pwd);
}
void USR_LiveMedia_SetTimeout(int timeout)
{
    MediaInfo("%s: %d\n", __FUNCTION__, timeout);
    ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();
    pSourceMgr->SetTimeout(timeout);
}
void USR_LiveMedia_SetConnectInterval(int interval)
{
    MediaInfo("%s: %d\n", __FUNCTION__, interval);
    ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();
    pSourceMgr->SetConnectInterval(interval);
}
int USR_LiveMedia_OpenStream(int channelID, int streamID, int playID)
{
    MediaInfo("%s:%d %d %d\n", __FUNCTION__, channelID, streamID, playID);
    PClientConsumer pConsumer = ClientConsumerMgr::GetInstance()->GetMediaConsumer(playID);
    if (NULL == pConsumer)
        return USR_ERR_SYS_NULL_POINTER;

    ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();

    TsMediaSourceID mediaSourceID;
    UNS_ZERO(mediaSourceID);
    strcpy(mediaSourceID.sRobotID, pSourceMgr->GetRobotID());
    mediaSourceID.nChannelID = channelID;
    mediaSourceID.nStreamID = streamID;

    pConsumer->SetMediaSourceID(mediaSourceID);

    return pSourceMgr->InitMedia(mediaSourceID, pConsumer);
}
int USR_LiveMedia_CloseStream(int channelID, int streamID, int playID)
{
    MediaInfo("%s:%d %d %d\n", __FUNCTION__, channelID, streamID, playID);
    ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();
    ClientConsumerMgr* pConsumerMgr = ClientConsumerMgr::GetInstance();

    TsMediaSourceID mediaSourceID;
    UNS_ZERO(mediaSourceID);
    strcpy(mediaSourceID.sRobotID, pSourceMgr->GetRobotID());
    mediaSourceID.nChannelID = channelID;
    mediaSourceID.nStreamID = streamID;

    PClientConsumer pConsumer = pConsumerMgr->GetMediaConsumer(playID);
    if (NULL == pConsumer)
        return USR_ERR_SYS_NULL_POINTER;

    pSourceMgr->UninitMedia(mediaSourceID, pConsumer->GetConsumerID());

    pConsumer->ClosePlayer();

    return USR_SUCCESS;
}

int USR_LiveMedia_AudioOn(int channelID, int streamID, int playID)
{
    MediaInfo("%s:%d %d %d\n", __FUNCTION__, channelID, streamID, playID);
    PClientConsumer pConsumer = ClientConsumerMgr::GetInstance()->GetMediaConsumer(playID);
    if (NULL == pConsumer)
        return USR_ERR_SYS_NULL_POINTER;

    return pConsumer->AudioOn();
}
int USR_LiveMedia_AudioOff(int channelID, int streamID, int playID)
{
    MediaInfo("%s:%d %d %d\n", __FUNCTION__, channelID, streamID, playID);
    PClientConsumer pConsumer = ClientConsumerMgr::GetInstance()->GetMediaConsumer(playID);
    if (NULL == pConsumer)
        return USR_ERR_SYS_NULL_POINTER;

    return pConsumer->AudioOff();
}
int USR_LiveMedia_StartTalkback(int channelID, int streamID, int playID)
{
    MediaInfo("%s:%d %d %d\n", __FUNCTION__, channelID, streamID, playID);
    WinAudioCapture* pAudioCapture = WinAudioCapture::GetInstance();
    int nRet = pAudioCapture->Open();
    if ( USR_SUCCESS != nRet)
        return nRet;

    ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();
    nRet = pSourceMgr->StartTalkback(channelID, streamID);
    if ( USR_SUCCESS != nRet)
    {
        pAudioCapture->Close();
        return nRet;
    }

    do
    {
        nRet = USR_ERR_SYS_NOT_FOUND;
        PClientConsumer pConsumer = ClientConsumerMgr::GetInstance()->GetMediaConsumer(playID);
        if (NULL == pConsumer)
            break;

        nRet = pConsumer->StartTalkback();
    }
    while (0);

    if ( USR_SUCCESS != nRet)
    {
        pSourceMgr->StopTalkback(channelID, streamID);
        pAudioCapture->Close();
        return nRet;
    }

    return USR_SUCCESS;
}
int USR_LiveMedia_StopTalkback(int channelID, int streamID, int playID)
{
    MediaInfo("%s:%d %d %d\n", __FUNCTION__, channelID, streamID, playID);
    WinAudioCapture* pAudioCapture = WinAudioCapture::GetInstance();
    int nRet = pAudioCapture->Close();

    ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();
    nRet = pSourceMgr->StopTalkback(channelID, streamID);

    PClientConsumer pConsumer = ClientConsumerMgr::GetInstance()->GetMediaConsumer(playID);
    if (NULL == pConsumer)
        return USR_SUCCESS;

    nRet = pConsumer->StopTalkback();
    return USR_SUCCESS;
}
void USR_LiveMedia_StopMediaSource()
{
    MediaInfo("%s\n", __FUNCTION__);
    ClientMediaSourceMgr* pSourceMgr = ClientMediaSourceMgr::GetInstance();
    pSourceMgr->Stop();
}


#define GetPlayback_NO_RETURN \
    if (0 == playbackHandle) \
        return ; \
    ClientRobotRetrievalSource* pRobotRetrieval = (ClientRobotRetrievalSource*)playbackHandle

#define GetPlayback_RETURN \
    if (0 == playbackHandle) \
        return USR_ERR_SYS_NULL_POINTER; \
    ClientRobotRetrievalSource* pRobotRetrieval = (ClientRobotRetrievalSource*)playbackHandle

INT64 USR_Playback_Init(const char* robotID, ushort mode)
{
    MediaInfo("%s: %s playbackmode :%d\n", __FUNCTION__, robotID, mode);
    ClientRobotRetrievalSource* pRetrieval = ClientStorageRetrievalMgr::GetInstance()->FindUsableRetrieval(robotID);
    if (NULL == pRetrieval)
        return 0;
    pRetrieval->SetPlayBackmode(mode);
    return (INT64)pRetrieval;
}

void USR_Playback_Uninit(INT64 playbackHandle)
{
    MediaInfo("%s\n", __FUNCTION__);
    GetPlayback_NO_RETURN;
    pRobotRetrieval->Reset();
}

void USR_Playback_SetUnsAddr(INT64 playbackHandle, const char* unsIP, const int unsPort)
{
    MediaInfo("%s: %s %d\n", __FUNCTION__, unsIP, unsPort);
    GetPlayback_NO_RETURN;
    pRobotRetrieval->SetUnsAddr(unsIP, unsPort);
}

void USR_Playback_SetLoginUser(INT64 playbackHandle, const char* name, const char* pwd)
{
    MediaInfo("%s: %s %s\n", __FUNCTION__, name, pwd);
    GetPlayback_NO_RETURN;
    pRobotRetrieval->SetLoginUser(name, pwd);
}

void USR_Playback_SetTimeout(INT64 playbackHandle, int timeout)
{
    MediaInfo("%s: %d\n", __FUNCTION__, timeout);
    GetPlayback_NO_RETURN;
    pRobotRetrieval->SetTimeout(timeout);
}

void USR_Playback_SetConnectInterval(INT64 playbackHandle, int interval)
{
    MediaInfo("%s: %d\n", __FUNCTION__, interval);
    GetPlayback_NO_RETURN;
    pRobotRetrieval->SetConnectInterval(interval);
}

void USR_Playback_SetCBPlaybackStatus(INT64 playbackHandle, funcCBPlaybackStatus cbFunc, ulong dwUser)
{
    MediaInfo("%s: %p %u\n", __FUNCTION__, cbFunc, dwUser);
    GetPlayback_NO_RETURN;
    pRobotRetrieval->SetCBPlaybackStatus(cbFunc, dwUser);
}

/* 设置回放开始、结束时间，结束时间为 0，表示一直回放 */
int USR_Playback_SetPlaybackTime(INT64 playbackHandle, uint beginSecond, uint endSecond)
{
    MediaInfo("%s: %u %u\n", __FUNCTION__, beginSecond, endSecond);
    GetPlayback_RETURN;
    return pRobotRetrieval->SetPlaybackTime(beginSecond, endSecond);
}

/* 设置是否跳过空白 */
int USR_Playback_SetSkipBlankSpaceFlag(INT64 playbackHandle, bool flag)
{
    MediaInfo("%s: %d\n", __FUNCTION__, flag);
    GetPlayback_RETURN;
    return pRobotRetrieval->SetSkipBlankSpaceFlag(flag);
}

/* 设置回放速率 */
int USR_Playback_SetRate(INT64 playbackHandle, float rate)
{
    MediaInfo("%s: %f\n", __FUNCTION__, rate);
    GetPlayback_RETURN;
    return pRobotRetrieval->SetRate(rate);
}

/* 添加通道回放 */
int USR_Playback_AddPlayback(INT64 playbackHandle, int channelID, int playID)
{
    MediaInfo("%s: %d %d\n", __FUNCTION__, channelID, playID);
    GetPlayback_RETURN;
    PClientConsumer pConsumer = ClientConsumerMgr::GetInstance()->GetMediaConsumer(playID);

    if (NULL == pConsumer)
        return USR_ERR_SYS_NOT_READY;
    int nRet = pRobotRetrieval->AddPlayback(channelID, pConsumer);
    if (USR_SUCCESS != nRet)
        MediaInfo("%s: %d %d failed:%s\n", __FUNCTION__, channelID, playID, UnsStringError(nRet));
    return nRet;
}

int USR_Playback_AddToBackup(INT64 playbackHandle, int channelID, const char* playbackfile)
{
    MediaInfo("%s: %d %s\n", __FUNCTION__, channelID, playbackfile);
    GetPlayback_RETURN;
    PClientConsumer pConsumer = ClientConsumerMgr::GetInstance()->GetBackupConsumer(channelID);
    if (NULL == pConsumer)
        return USR_ERR_SYS_NOT_READY;
    pConsumer->InitBackup(playbackfile);
    pRobotRetrieval->SetPlayBackmode(RETRIEVAL_MODE_BACKUP);
    return pRobotRetrieval->AddPlayback(channelID, pConsumer);
}

int USR_Playback_StopPlayback(INT64 playbackHandle, int channelID)
{
    MediaInfo("%s: %d\n", __FUNCTION__, channelID);
    GetPlayback_RETURN;
    return pRobotRetrieval->StopPlayback(channelID);
}
int USR_Playback_StopAllPlayback(INT64 playbackHandle)
{
    GetPlayback_RETURN;
    int nRet = pRobotRetrieval->StopAllPlayback();
    MediaInfo("%s: end\n", __FUNCTION__);
    return nRet;
}

/* 时间定位 */
int USR_Playback_LocateTime(INT64 playbackHandle, uint second)
{
    MediaInfo("%s: %u\n", __FUNCTION__, second);
    GetPlayback_RETURN;
    return pRobotRetrieval->LocateTime(second);
}

/* 暂停回放 */
int USR_Playback_Pause(INT64 playbackHandle)
{
    MediaInfo("%s\n", __FUNCTION__);
    GetPlayback_RETURN;
    return pRobotRetrieval->Pause();
}

/* 回放下一帧 */
int USR_Playback_PlayNextFrame(INT64 playbackHandle)
{
    MediaInfo("%s\n", __FUNCTION__);
    GetPlayback_RETURN;
    return pRobotRetrieval->PlayNextFrame();
}

/* 拖动 */
int USR_Playback_BeginBrowse(INT64 playbackHandle)
{
    MediaInfo("%s\n", __FUNCTION__);
    return USR_ERR_SYS_NOT_SUPPORT;
    //ClientRobotRetrievalSource* pRobotRetrieval = ClientStorageRetrievalMgr::GetInstance()->GetClientRobotRetrievalSource();
    //return pRobotRetrieval->BeginBrowse();
}
int USR_Playback_EndBrowse(INT64 playbackHandle)
{
    MediaInfo("%s\n", __FUNCTION__);
    return USR_ERR_SYS_NOT_SUPPORT;
    //ClientRobotRetrievalSource* pRobotRetrieval = ClientStorageRetrievalMgr::GetInstance()->GetClientRobotRetrievalSource();
    //return pRobotRetrieval->EndBrowse();
}
int USR_Playback_Browse(INT64 playbackHandle, uint browseSecond)
{
    MediaInfo("%s: %u\n", __FUNCTION__, browseSecond);
    return USR_ERR_SYS_NOT_SUPPORT;
    //     ClientRobotRetrievalSource* pRobotRetrieval = ClientStorageRetrievalMgr::GetInstance()->GetClientRobotRetrievalSource();
    //     return pRobotRetrieval->Browse(browseSecond);
}

