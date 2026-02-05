#ifndef _SDL_AUDIO_CAPTURE_H_
#define _SDL_AUDIO_CAPTURE_H_

#ifdef WIN32
#include "IAudioCapture.h"

class SdlAudioCapture
{
public:
    static SdlAudioCapture* GetInstance();
    virtual ~SdlAudioCapture(void);

    void SetCaptureAudioCallback(funcCallbackCaptureAudio func, unsigned long dwUser);

    int Open();
    void Close();

private:
    int InitSdl(unsigned long  hWnd);
    void UninitSdl();

private:
    SdlAudioCapture(void);
    SdlAudioCapture(const SdlAudioCapture& p_objSdlAudioCapture);
    SdlAudioCapture& operator=(const SdlAudioCapture& p_objSdlAudioCapture);

    static void CB_AudioCapture(void* userdata, unsigned char* stream, int len);
    void AudioCapture(unsigned char* stream, int len);

private:
    bool            m_bOpen;
    int             m_nAudioDvsID;

    funcCallbackCaptureAudio    m_funcCallbackCaptureAudio; //音频数据回调
    unsigned long               m_dwUser;//回调用户数据
};
#endif
#endif //_SDL_AUDIO_CAPTURE_H_