#include "SdlAudioCapture.h"
#ifdef WIN32
#include "UnsOutputDebug.h"
#include "SDL.h"

SdlAudioCapture* SdlAudioCapture::GetInstance()
{
    static SdlAudioCapture obj;
    return &obj;
}

SdlAudioCapture::SdlAudioCapture(void)
    : m_bOpen(false)
    , m_nAudioDvsID(0)
    , m_funcCallbackCaptureAudio(NULL)
    , m_dwUser(0)
{
}

SdlAudioCapture::~SdlAudioCapture(void)
{
    Close();
}

void SdlAudioCapture::SetCaptureAudioCallback(funcCallbackCaptureAudio func, unsigned long dwUser)
{
    SDL_PauseAudioDevice(m_nAudioDvsID, 1);

    m_funcCallbackCaptureAudio = func;
    m_dwUser = dwUser;

    SDL_PauseAudioDevice(m_nAudioDvsID, 0);
}

int SdlAudioCapture::Open()
{
    if (m_bOpen)
        return 0;
    InitSdl(0);
    m_bOpen = true;
    return 0;
}
void SdlAudioCapture::Close()
{
    if (!m_bOpen)
        return;
    UninitSdl();
    m_bOpen = false;
}

int SdlAudioCapture::InitSdl(unsigned long  hWnd)
{
    /*** 初始化SDL ***/
    if (SDL_Init(SDL_INIT_AUDIO | SDL_INIT_TIMER))
    {
        unsOutputDebug("%s %d Initialize SDL failed: %s\n", __FUNCTION__, __LINE__, SDL_GetError());
        return -1;
    }

    /*** 初始化初始化SDL_AudioSpec结构体 ***/
    SDL_AudioSpec audioSpec;

    // 音频数据的采样率。常用的有48000，44100等
    audioSpec.freq = 8000;

    // 音频数据的格式
    audioSpec.format = AUDIO_S16SYS;

    // 声道数。例如单声道取值为1，立体声取值为2
    audioSpec.channels = 1;

    // 设置静音的值
    audioSpec.silence = 0;

    // 音频缓冲区中的采样个数，要求必须是2的n次方
    audioSpec.samples = 640;//经测试，该值越大音频延迟越大

    // 填充音频缓冲区的回调函数
    audioSpec.callback = CB_AudioCapture;
    audioSpec.userdata = this;

    int num = SDL_GetNumAudioDevices(1);
    for (int i = 0; i < num; ++i)
    {
        const char* dvsName = SDL_GetAudioDeviceName(i, 1);
        unsOutputDebug("%s %d audioDvs:%s\n", __FUNCTION__, __LINE__, dvsName);
    }

    // 打开音频设备
    //if (SDL_OpenAudio(NULL, &audioSpec) < 0)
    m_nAudioDvsID = SDL_OpenAudioDevice(NULL, 1, &audioSpec, NULL, 0);
    if (m_nAudioDvsID < 0)
    {
        unsOutputDebug("%s %d Can not open audio:%s\n", __FUNCTION__, __LINE__, SDL_GetError());
        return -1;
    }

    //暂停回调
    //SDL_PauseAudio(1);
    SDL_PauseAudioDevice(m_nAudioDvsID, 1);
    return 0;
}

void SdlAudioCapture::UninitSdl()
{
    //暂停回调
    SDL_PauseAudioDevice(m_nAudioDvsID, 1);
    SDL_CloseAudioDevice(m_nAudioDvsID);

    m_nAudioDvsID = 0;
    m_funcCallbackCaptureAudio = NULL;
    m_dwUser = 0;
}

void SdlAudioCapture::CB_AudioCapture(void* userdata, unsigned char* stream, int len)
{
    SdlAudioCapture* pDecoder = (SdlAudioCapture*)userdata;
    pDecoder->AudioCapture(stream, len);
}

void SdlAudioCapture::AudioCapture(unsigned char* stream, int len)
{
    if (NULL == m_funcCallbackCaptureAudio)
        return;

    m_funcCallbackCaptureAudio((const char*)stream, len, m_dwUser);
}

#endif
