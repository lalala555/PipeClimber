#include "ClientConsumer.h"
#include "USRError.h"
#include "UnsOutputDebug.h"
#include "TcUnsTime.h"
#include "UnsOutputDebug.h"
#include "WinAudioCapture.h"
#include "SdlAudioCapture.h"
#include "IMediaSource.h"
#include "BaseLogger.h"

ClientConsumer::ClientConsumer(void)
    : m_bPlayerOpen(false)
    , m_nLastStatus(USR_ERR_PLAYER_CLOSED)
    , m_nBackupConsumerFlag(RETRIEVAL_MODE_PLAYBACK)
{
}

ClientConsumer::~ClientConsumer(void)
{
}

int ClientConsumer::OpenPlayer(ulong playWnd)
{
    m_player.SetDisplayWnd(playWnd);

    //     int nRet = m_player.Open();
    //     if ( USR_SUCCESS == nRet)
    //     {
    //         m_bPlayerOpen = true;
    //     }
    IMediaConsumer::Ready();
    return USR_SUCCESS;
}

int ClientConsumer::OpenPlayer(funcCallbackFormat cbFormat, funcCallbackGetCache cbGetCache, funcCallbackDisplay cbDisplay)
{
    m_player.SetCallbackPlay(cbFormat, cbGetCache, cbDisplay);
    //     int nRet = m_player.Open();
    //     if ( USR_SUCCESS == nRet)
    //     {
    //     	m_bPlayerOpen = true;
    //     }
    IMediaConsumer::Ready();
    return USR_SUCCESS;
}

void ClientConsumer::ClosePlayer()
{
    if (!m_bPlayerOpen)
        return;
    m_player.Close();
    bFirstFlag = true;
    m_bPlayerOpen = false;
    NotifyPlayStatus(ENM_FRAME_TYPE_I, USR_ERR_PLAYER_CLOSED);
}

void ClientConsumer::CloseBackup()
{
    m_player.StopplayBackup();
    m_nBackupConsumerFlag = RETRIEVAL_MODE_PLAYBACK;
}

USRPlayer* ClientConsumer::GetPlayer()
{
    return &m_player;
}

void ClientConsumer::Reset()
{
    ClosePlayer();
    IMediaConsumer::Reset();
}

void ClientConsumer::Consume(const TsMediaFrame* pmediaFrame)
{
    if (NULL == pmediaFrame)
        return ;

    const TsMediaFrameHead* pHead = &(pmediaFrame->tsMediaFrameHead);
	if (pmediaFrame->tsMediaFrameHead.nTimestamp == 0)
	{
		ClosePlayer();
		return;
	}
    bool bLogFirst = false;
    if (bFirstFlag)
    {
        if (ENM_FRAME_TYPE_I != pHead->nFrameType)
            return ;
        bFirstFlag = false;
        bLogFirst = true;
    }

    if (!m_bPlayerOpen)
    {
        //m_player.SetCBStreamYUV(m_cbStreamYUV, m_cbStreamYUVUser);
        m_player.SetMediaSourceID(tsMediaSourceID);
        int nRet = m_player.Open();
        if ( USR_SUCCESS != nRet)
            return ;

        m_bPlayerOpen = true;
    }

    NotifyPlayStatus(pHead->nFrameType, USR_SUCCESS);
    //unsOutputDebug("ClientConsumer::Co %3d %lld\n", pmediaFrame->tsMediaFrameHead.nFrameType, TcUnsTime::GetMicroseconds());
    int nRet;
    if (RETRIEVAL_MODE_BACKUP == m_nBackupConsumerFlag)
        nRet = m_player.Backup(*pmediaFrame);
    else
        nRet = m_player.Play(*pmediaFrame);
    if (USR_SUCCESS != nRet)
    {
        NotifyPlayStatus(pHead->nFrameType, nRet);
        bFirstFlag = true;
    }
    if (bLogFirst)
        MediaInfo("%s %u/%u player:%d wnd:%u First Consumer:%d\n", __FUNCTION__, tsMediaSourceID.nChannelID, tsMediaSourceID.nStreamID, nConsumerID, m_player.GetDisplayWnd(), pHead->nDataLength);
    //if (ENM_FRAME_TYPE_I == pmediaFrame->tsMediaFrameHead.nFrameType)
    //{
    //    char szTime[32] = {0};
    //    uint frameTime = (uint)(pmediaFrame->tsMediaFrameHead.nTimestamp/1000);
    //    unsOutputDebug("display frame time:%s len:%u\n", TcUnsTime::longTime2String(szTime, frameTime), pmediaFrame->tsMediaFrameHead.nDataLength);
    //}
}

void ClientConsumer::StopConsume()
{
    ClosePlayer();
}

int ClientConsumer::AudioOn()
{
    return m_player.AudioOn();
}
int ClientConsumer::AudioOff()
{
    return m_player.AudioOff();
}

int ClientConsumer::StartTalkback()
{
    if (NULL == m_pMediaSource)
        return USR_ERR_SYS_NOT_READY;

    int nRet = m_pMediaSource->StartTalkback(nConsumerID);
    if ( USR_SUCCESS != nRet)
        return nRet;

    m_player.AudioOn();

#if USE_SDL_AUDIO_CAPTURE
    SdlAudioCapture::GetInstance()->SetCaptureAudioCallback(CallbackCaptureAudio, (ulong)this);
#else
    WinAudioCapture::GetInstance()->SetCaptureAudioCallback(CallbackCaptureAudio, (ulong)this);
#endif
    return USR_SUCCESS;
}
int ClientConsumer::StopTalkback()
{
    if (NULL == m_pMediaSource)
        return USR_ERR_SYS_NOT_READY;

    m_player.AudioOff();
    return m_pMediaSource->StopTalkback(nConsumerID);
}
void ClientConsumer::CallbackCaptureAudio(const char* audioData, unsigned int dataLen, unsigned long dwUser)
{
    ClientConsumer* pConsumer = (ClientConsumer*)dwUser;
    if (NULL == pConsumer)
        return;

    pConsumer->CaptureAudio(audioData, dataLen);
}

void ClientConsumer::CaptureAudio(const char* audioData, unsigned int dataLen)
{
    if (NULL == m_pMediaSource)
        return;

    TsMediaFrame frame;
    UNS_ZERO(frame);

    TsMediaFrameHead* pHead = &frame.tsMediaFrameHead;
    //pHead->sDeviceID[ROBOT_ID_LEN];	//设备ID
    //pHead->nChannelID;				//视频通道号
    //pHead->nStreamID;					//流编号
    pHead->nStreamType = ENM_STREAM_TYPE_AUDIO;				//流类型，TeStreamType
    //pHead->nEncoderType;				//编码格式,TeEncoderType
    //pHead->nSequenceId;				//数据帧序号
    //pHead->nFrameType;				//数据帧类型,TeFrameType
    //pHead->nFrameRate;				//帧率
    //pHead->nBitRate;					//当前码率　
    //pHead->nImageWidth;				//视频宽度
    //pHead->nImageHeight;				//视频高度
    //pHead->nVideoFormat;				//当前视频制式,TeVideoFormat
    //pHead->nTimestamp;				//数据采集时间戳，单位为毫秒
    pHead->nDataLength = dataLen;		//数据有效长度
    frame.pszData = (char*)audioData;

    m_pMediaSource->BackChannel(&frame);
}

void ClientConsumer::SetCBPlayStatus(funcCBPlayStatus cbFun, ulong dwUser)
{
    m_CBPlaybackStatus = cbFun;
    m_dwUser = dwUser;
}

void ClientConsumer::NotifyPlayStatus(int frameType, int status)
{
    if (ENM_FRAME_TYPE_I != frameType)
        return ;

    if (status == m_nLastStatus)
        return ;

    if (NULL == m_CBPlaybackStatus)
        return ;

    (*m_CBPlaybackStatus)(m_player.GetDisplayWnd(), status, m_dwUser);
    m_nLastStatus = status;
    MediaInfo("%s %u/%u player:%d wnd:%u status:%d\n", __FUNCTION__, tsMediaSourceID.nChannelID, tsMediaSourceID.nStreamID, nConsumerID, m_player.GetDisplayWnd(), status);
}

void ClientConsumer::InitBackup(const char* backupfile)
{
    m_nBackupConsumerFlag = RETRIEVAL_MODE_BACKUP;
    m_player.SetBackupFile(backupfile);
}