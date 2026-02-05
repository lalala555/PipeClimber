#ifndef _RTSP_MEDIA_SOURCE_H_
#define _RTSP_MEDIA_SOURCE_H_

#include "IMediaSource.h"
#include "RTSPSession.h"
#include "UnsRingBuffer.h"

//#define HIKVISION_SDK
#ifdef HIKVISION_SDK
    #include "HCNetSDK.h"
#endif

/************************************************************************
Rtsp数据源
************************************************************************/
class RtspMediaSource : public IMediaSource
{
public:

    RtspMediaSource(void);
    virtual ~RtspMediaSource(void);

    void SetIPCameraInfo(const TsIPCameraInfo& ipcameraInfo);

    int Snapshot(const char* file);
    virtual void BackChannel(const TsMediaFrame* frame);
protected:
    virtual bool IsBackChannelSupported();
    virtual void BeforeTalkback();
    virtual void AfterTalkback();

private:
    virtual int ConnectIPC();
    virtual int DisconnectIPC();

    virtual void AfterConnectIPC();
    void RtspConnected();

    virtual int ReadMediaData();

    static void CB_RtspConnected(long dwUser);
    static int CB_RtspFrame(TsMediaFrame* frame, long dwUser);
    static int CB_AudioCapture(uchar* dst, int size, long dwUser);
#ifdef HIKVISION_SDK
    static void CALLBACK fVoiceDataCallBack(LONG lVoiceComHandle, char* pRecvDataBuffer, DWORD dwBufSize, BYTE byAudioFlag, void* pUser);
#endif

private:
    TsIPCameraInfo			m_IPCameraInfo;		  //数据源对应的IPC信息
    char                    m_szStreamUri[256];   //rtsp URI
    char                    m_szSnapshotUri[256]; //rtsp URI
    RTSPSession				m_rtspSession;

    UnsRingBuffer           m_audioRingBuffer;
    bool                    m_bTestFirstTallback;

    int                     m_nReadFrameStatus; //读取视频数据的状态

#ifdef HIKVISION_SDK
    long lUserID;
    long lVoiceHanle;
    NET_DVR_USER_LOGIN_INFO struLoginInfo;
    NET_DVR_DEVICEINFO_V40  struDeviceInfoV40;
#endif
};
typedef RtspMediaSource* PRtspMediaSource;

#endif // _RTSP_MEDIA_SOURCE_H_

