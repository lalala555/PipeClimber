#include "RTSPMediaSource.h"
#include "USRError.h"
#include <memory.h>
#include "TcUnsTime.h"
#include "UnsOnvifSdk.h"
#include "UnsOutputDebug.h"
#include "BaseLogger.h"
#include "AudioCodec.h"
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#elif defined(__linux__)
    #include   <unistd.h>
#endif

#define  USR_RTSP_SNAPSHOT 1
#if USR_RTSP_SNAPSHOT
    #ifdef WIN32
        #include <UrlMon.h>
        #pragma comment(lib, "urlmon.lib")
    #endif // WIN32
#endif

RtspMediaSource::RtspMediaSource(void)
{
    UNS_ZERO(m_IPCameraInfo);
    UNS_ZERO(m_szStreamUri);
    UNS_ZERO(m_szSnapshotUri);
#ifdef HIKVISION_SDK
    struLoginInfo = { 0 };
    struDeviceInfoV40 = { 0 };
#endif
    m_nReadFrameStatus = USR_SUCCESS;
}

RtspMediaSource::~RtspMediaSource(void)
{
}

void RtspMediaSource::SetIPCameraInfo(const TsIPCameraInfo& ipcameraInfo)
{
    memcpy(&m_IPCameraInfo, &ipcameraInfo, sizeof(TsIPCameraInfo));
}

int RtspMediaSource::Snapshot(const char* file)
{
#if USR_RTSP_SNAPSHOT
#ifdef WIN32
    HRESULT hr = URLDownloadToFile(NULL, m_szSnapshotUri, file, 0, NULL);
    if (S_OK == hr)
        return USR_SUCCESS;
#else
    char szCmd[512] = {0};
    sprintf(szCmd, "wget -O %s %s", file, m_szSnapshotUri);
    return system(szCmd);
#endif // WIN32
#endif
    return USR_ERR_SYS_HANDLE_FAILED;
}

bool RtspMediaSource::IsBackChannelSupported()
{
    if (AUDIO_TALKBACK != m_IPCameraInfo.nAudioSupported)
        return false;

    return true;
}

void RtspMediaSource::BeforeTalkback()
{
#ifdef HIKVISION_SDK
    if (!NET_DVR_Init())
        unsOutputDebug("%s %d NET_DVR_Init fail! err: %d\n", __FUNCTION__, __LINE__, NET_DVR_GetLastError());
    struLoginInfo.bUseAsynLogin = false;

    strcpy(struLoginInfo.sDeviceAddress, m_IPCameraInfo.sIP);
    struLoginInfo.wPort = m_IPCameraInfo.uPort;
    strcpy(struLoginInfo.sUserName, m_IPCameraInfo.sUser);
    strcpy(struLoginInfo.sPassword, m_IPCameraInfo.sPwd);

    lUserID = NET_DVR_Login_V40(&struLoginInfo, &struDeviceInfoV40);
    if (0 > lUserID)
        unsOutputDebug("%s %d Login error, %d | login info: ip: %s, port: %d, name: %s, pwd: %s\n", __FUNCTION__, __LINE__, NET_DVR_GetLastError(),
                       struLoginInfo.sDeviceAddress, struLoginInfo.wPort, struLoginInfo.sUserName, struLoginInfo.sPassword);

    lVoiceHanle = NET_DVR_StartVoiceCom_MR_V30(lUserID, 1, &RtspMediaSource::fVoiceDataCallBack, this);
    if (0 > lVoiceHanle)
    {
        unsOutputDebug("%s %d NET_DVR_StartVoiceCom_MR fail! %d\n", __FUNCTION__, __LINE__, NET_DVR_GetLastError());
        NET_DVR_Logout(lUserID);
    }
    //NET_DVR_SetVoiceComClientVolume(lVoiceHanle, 65535);
#endif
    m_bTestFirstTallback = true;
}
void RtspMediaSource::AfterTalkback()
{
    unsOutputDebug("%s %d \n", __FUNCTION__, __LINE__);
    //对象析构时释放
#ifdef HIKVISION_SDK
    if (!NET_DVR_StopVoiceCom(lVoiceHanle))
        unsOutputDebug("%s %d NET_DVR_StopVoiceCom fail! err: %d\n", __FUNCTION__, __LINE__, NET_DVR_GetLastError());
    if (!NET_DVR_Logout(lUserID))
        unsOutputDebug("%s %d NET_DVR_Logout fail! err: %d\n", __FUNCTION__, __LINE__, NET_DVR_GetLastError());
    memset(&struLoginInfo, 0, sizeof(struLoginInfo));
    memset(&struDeviceInfoV40, 0, sizeof(struDeviceInfoV40));
#endif
    m_bTestFirstTallback = true;
}

int RtspMediaSource::ConnectIPC()
{
    if ('\0' == m_szStreamUri[0])
    {
        if (0 == strlen(m_IPCameraInfo.sIP))
            return USR_ERR_THREAD_STOP;

        if (NULL == strstr(m_IPCameraInfo.sIP, "rtsp"))
        {
            int nRet = GetStreamUri(m_IPCameraInfo.sIP, m_MediaSourceID.nStreamID, m_IPCameraInfo.sUser, m_IPCameraInfo.sPwd, m_szStreamUri, m_szSnapshotUri);
            if (USR_SUCCESS != nRet)
                return nRet;
        }
        else
            strncpy(m_szStreamUri, m_IPCameraInfo.sIP, strlen(m_IPCameraInfo.sIP));
    }

    //strcpy(szStreamUri, "rtsp://192.168.1.67:554/Streaming/Channels/101?transportmode=unicast&amp;profile=Profile_1");
    if (!m_rtspSession.IsRunning())
    {
        bool bTalkbackSupported = IsBackChannelSupported();
#ifdef HIKVISION_SDK
        bTalkbackSupported = false;
#endif
        m_rtspSession.SetRequireBackChannel(false);
        m_rtspSession.SetRequireBackChannel(bTalkbackSupported);
        m_rtspSession.SetAuthenticator(m_IPCameraInfo.sUser, m_IPCameraInfo.sPwd);
        m_rtspSession.SetURL(m_szStreamUri);
        m_rtspSession.SetFrameCallback(CB_RtspConnected, CB_RtspFrame, CB_AudioCapture, (long)this);
        m_rtspSession.SetUnsChannelID(m_MediaSourceID.nChannelID);
        if (!m_rtspSession.Start())
            return USR_ERR_THREAD_START_FAILED;
    }
    m_nReadFrameStatus = USR_SUCCESS;

    return USR_SUCCESS;
}

int RtspMediaSource::DisconnectIPC()
{
    m_rtspSession.Stop(1000);
    m_szStreamUri[0] = '\0';
    return USR_SUCCESS;
}

void RtspMediaSource::AfterConnectIPC()
{
    //rtsp连接状态通过回调方式返回
    //这里用空实现，覆盖基类中的逻辑
}

void RtspMediaSource::RtspConnected()
{
    IMediaSource::AfterConnectIPC();
}


int RtspMediaSource::ReadMediaData()
{
    IMediaSource::ReadMediaData();
    return m_nReadFrameStatus;
}

void RtspMediaSource::CB_RtspConnected(long dwUser)
{
    RtspMediaSource* pSource = (RtspMediaSource*)dwUser;
    pSource->RtspConnected();
}

int RtspMediaSource::CB_RtspFrame(TsMediaFrame* frame, long dwUser)
{
    if (NULL == frame || 0 == dwUser)
        return USR_SUCCESS;

    RtspMediaSource* pSource = (RtspMediaSource*)dwUser;
    TsMediaFrameHead* pHead = &frame->tsMediaFrameHead;

    if (pSource->m_bFirstFrame && pSource->IsBackChannelSupported())
        pSource->m_audioRingBuffer.Init(640 * 100);

    strcpy(pHead->sDeviceID, pSource->m_MediaSourceID.sRobotID);
    pHead->nChannelID = pSource->m_MediaSourceID.nChannelID;
    pHead->nStreamID = pSource->m_MediaSourceID.nStreamID;

    if (ENM_STREAM_TYPE_VIDEO == pHead->nStreamType)
        pHead->nTimestamp = pSource->m_TimestampCorrect.calculateTimestamp(pHead->nFrameRate, pHead->nTimestamp);

    if (frame->tsMediaFrameHead.nDataLength > 524288)
    {
        MediaInfo("%s %s frameLen:%u\n", pSource->GetThreadName(), __FUNCTION__, frame->tsMediaFrameHead.nDataLength);
        pSource->m_nReadFrameStatus = USR_ERR_SYS_BAD_LENGTH;
        return USR_SUCCESS;
    }
    pSource->ConsumerMediaFrame(frame);
    //     if (ENM_FRAME_TYPE_I == frame->tsMediaFrameHead.nFrameType)
    //         printf("[%s] recvData Len:%u\n", pSource->GetThreadName(), frame->tsMediaFrameHead.nDataLength);
    return USR_SUCCESS;
}

void RtspMediaSource::BackChannel(const TsMediaFrame* frame)
{
    if (NULL == frame)
        return;

    int nWLen = m_audioRingBuffer.Write((uchar*)frame->pszData, frame->tsMediaFrameHead.nDataLength);
    if (nWLen == 0)
        MediaInfo("%s %d nWLen=%d\n", __FUNCTION__, __LINE__, nWLen);
}

int RtspMediaSource::CB_AudioCapture(uchar* dst, int size, long dwUser)
{
    RtspMediaSource* pSource = (RtspMediaSource*)dwUser;
    if (NULL == pSource)
        return 0;

    int nRLen = pSource->m_audioRingBuffer.Read(dst, size);
    if (pSource->m_bTestFirstTallback && nRLen > 0)
    {
        MediaInfo("[%s] %p %s first Tallback Len:%d\n", pSource->GetThreadName(), pSource, __FUNCTION__, nRLen);
        pSource->m_bTestFirstTallback = false;
    }

    return nRLen;
}

#ifdef HIKVISION_SDK
void RtspMediaSource::fVoiceDataCallBack(LONG lVoiceComHandle, char* pRecvDataBuffer, DWORD dwBufSize, BYTE byAudioFlag, void* pUser)
{
    static int icount = 0;

    icount++;

    RtspMediaSource* pSource = (RtspMediaSource*)pUser;
    if (NULL == pSource)
        return;
    char srcbuf[1280] = { 0 };
    uchar outbuff[160] = { 0 };
    int size = 1280;

    int nRLen = pSource->m_audioRingBuffer.Read((uchar*)srcbuf, size);
    if (nRLen <= 0)
        return;
    for (int i = 0; i < (size / 320); i++)
    {
        if (!PcmEncode_G711(srcbuf + i * 320, (char*)outbuff, 320, G711_A_LAW))         //G711编码接口 默认输入320字节 输出160字节
            unsOutputDebug("%s %d PcmEncode_G711 fail! err: %d\n", __FUNCTION__, __LINE__, NET_DVR_GetLastError());
        if (!NET_DVR_VoiceComSendData(lVoiceComHandle, (char*)outbuff, 160))
            unsOutputDebug("%s %d NET_DVR_VoiceComSendData fail! err: %d\n", __FUNCTION__, __LINE__, NET_DVR_GetLastError());
    }

    if (pSource->m_bTestFirstTallback && nRLen > 0)
    {
        MediaInfo("[%s] %p %s first Tallback Len:%d\n", pSource->GetThreadName(), pSource, __FUNCTION__, nRLen);
        pSource->m_bTestFirstTallback = false;
    }
    return ;
}
#endif