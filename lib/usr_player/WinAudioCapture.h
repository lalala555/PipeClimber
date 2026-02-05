#ifndef _WIN_AUDIO_CAPTURE_H_
#define _WIN_AUDIO_CAPTURE_H_

#include <windows.h>
#include "IAudioCapture.h"

class WinAudioCapture
{
public:
    static WinAudioCapture* GetInstance();
    virtual ~WinAudioCapture(void);

    void SetCaptureAudioCallback(funcCallbackCaptureAudio func, unsigned long dwUser);

    int  Open();
    int  Close();
private:
    WinAudioCapture(void);
    WinAudioCapture(const WinAudioCapture& p_objWinAudioCapture);
    WinAudioCapture& operator=(const WinAudioCapture& p_objWinAudioCapture);

    void InitWaveIn();

public:
    static DWORD CALLBACK WaveXAPI_Callback(HWAVEIN hwavein, UINT uMsg, DWORD dwInstance, DWORD dwParam1, DWORD dwParam2);
    DWORD WaveInCallback(HWAVEIN hwavein, UINT uMsg, DWORD dwParam1, DWORD dwParam2);

private:
    unsigned int m_nChunkSize;
    bool         m_bStop;

    WAVEFORMATEX m_waveform; //采集音频的格式，结构体
    HWAVEIN      m_hWaveIn;  //输入设备
    WAVEHDR      m_wHdr[2];  //采集音频时包含数据缓存的结构体

    funcCallbackCaptureAudio    m_funcCallbackCaptureAudio; //音频数据回调
    unsigned long               m_dwUser;//回调用户数据
};

#endif //_WIN_AUDIO_CAPTURE_H_