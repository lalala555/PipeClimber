#ifndef _QCAPMEDIASOURCE_H_
#define _QCAPMEDIASOURCE_H_

#include <string>
#include <vector>
#include "mediacommon.h"
#include "IMediaSource.h"
#include <windows.h>
#include "QCAP.H"
#include <mutex>
#include "VideoProperty.h"
#include <queue>

#define W_QCAP 0
#define R_QCAP 0

#include <thread>
using Thread_Ptr = std::shared_ptr<std::thread>;

struct StreamInfo
{
    CallbackFrame		m_cbFrame;
    CallbackRemovesignal  m_cbRemoveSignal;
    void*			    m_dwUser;
};

class QcapMediaSource : public IMediaSource
{
public:
    QcapMediaSource(void);
    virtual ~QcapMediaSource(void);

    virtual int init(const char* p_url, const char* p_user, const char* p_pwd, int p_streamID);
    virtual void uninit();
    virtual int openStream(CallbackFrame p_cbFrame, CallbackRemovesignal p_cbRemoveSignal, void* p_dwUser);
    virtual int closeStream(void* p_dwUser);
    virtual bool SetVideoMirrorSource(const int type);

    ////继承自VideoProperty
    ////获取视频属性
    //virtual bool GetVideoProperty(int& brightness, int& contrast, int& hue, int& saturation, int& sharpness);
    ////设置视频属性
    //virtual bool SetVideoProperty(const int brightness, const int contrast, const int hue, const int saturation, const int sharpness);
    ////设置视频镜像
    //virtual bool SetVideoMirror(const int p_type);
    //virtual bool InitSDK(long long p_wid);
    virtual bool StartVideoPreview();
    virtual void StopVideoPreview();
    virtual void ClearAll();

private:
    QcapMediaSource(const QcapMediaSource& ) = delete;
    QcapMediaSource& operator=(const QcapMediaSource& ) = delete;

    static QRETURN QCAP_EXPORT callbackVideoPreview(PVOID pDevice /*IN*/, double dSampleTime /*IN*/, BYTE* pFrameBuffer /*IN*/, ULONG nFrameBufferLen /*IN*/, PVOID pUserData /*IN*/);
    void callbackVideoPreview(PVOID pDevice /*IN*/, double dSampleTime /*IN*/, BYTE* pFrameBuffer /*IN*/, ULONG nFrameBufferLen /*IN*/);
    static QRETURN QCAP_EXPORT callbackRemovesignal(PVOID pDevice, ULONG nVideoInput, ULONG nAudioInput, PVOID pUserData);
    void callbackRemoveSignal(PVOID pDevice, ULONG nVideoInput, ULONG nAudioInput);

    void run();
    void doThread();

private:
    std::string		    m_strUri;
    std::string		    m_user;
    std::string		    m_pwd;
    static void*               m_videoDevice;
    SrodFrame           m_frame;

    std::vector<StreamInfo>  m_streamlist;
    std::mutex			m_StopMutex;
    bool m_open;

    Thread_Ptr					m_thread;
    bool m_isStop = false;
    bool m_isFinish = false;
    std::queue<SrodFrame> m_dataqueue;
    std::mutex   m_Mutex;

    std::shared_ptr<char>  m_Buffer = NULL;

#if W_QCAP
    FILE*               m_pf;
    int                 m_nCnt;
#endif
#if R_QCAP
    FILE*               m_pf;
    Thread_Ptr          m_thread;
    bool                m_bRun;
#endif
};

#endif //_QCAPMEDIASOURCE_H_
