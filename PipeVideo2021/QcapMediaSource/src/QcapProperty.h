#ifndef _QcapProperty_H_
#define _QcapProperty_H_

#include <string>
#include <vector>
#include "mediacommon.h"
#include "IMediaSource.h"
#include <windows.h>
#include "QCAP.H"
#include <mutex>
#include "VideoProperty.h"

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

class QcapProperty :  public VideoProperty
{
public:
    QcapProperty(void);
    virtual ~QcapProperty(void);

    //继承自VideoProperty
    //获取视频属性
    virtual bool GetVideoProperty(int& brightness, int& contrast, int& hue, int& saturation, int& sharpness);
    //设置视频属性
    virtual bool SetVideoProperty(const int brightness, const int contrast, const int hue, const int saturation, const int sharpness);
    //设置视频镜像
    virtual bool SetVideoMirror(const int p_type);
    virtual bool InitSDK(long long p_wid);
    virtual bool StartVideoPreview();
    virtual void StopVideoPreview();
    virtual void ClearAll();

private:
    QcapProperty(const QcapProperty& ) = delete;
    QcapProperty& operator=(const QcapProperty& ) = delete;

    void run();

private:
    std::string		    m_strUri;
    std::string		    m_user;
    std::string		    m_pwd;
    static void*               m_videoDevice;
    SrodFrame           m_frame;

    std::vector<StreamInfo>  m_streamlist;
    std::mutex			m_StopMutex;
    bool m_open;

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

#endif //_QcapProperty_H_