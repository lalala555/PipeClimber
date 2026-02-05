#include "WinAudioCapture.h"
#include "UnsOutputDebug.h"

WinAudioCapture* WinAudioCapture::GetInstance()
{
    static WinAudioCapture obj;
    return &obj;
}

WinAudioCapture::WinAudioCapture(void)
{
    unsOutputDebug("%s %d\n", __FUNCTION__, __LINE__);
    m_nChunkSize = 1280;
    m_bStop = false;
    m_funcCallbackCaptureAudio = NULL;
    m_dwUser = 0;
    memset(m_wHdr, 0 , sizeof(m_wHdr));
}

WinAudioCapture::~WinAudioCapture(void)
{
    unsOutputDebug("%s %d\n", __FUNCTION__, __LINE__);
    for (int layer = 0; layer < 2; layer++)
    {
        if (m_wHdr[layer].dwBufferLength <= 0)
            continue;

        delete[] m_wHdr[layer].lpData;
        m_wHdr[layer].dwBufferLength = 0;
    }
}

void WinAudioCapture::SetCaptureAudioCallback(funcCallbackCaptureAudio func, unsigned long dwUser)
{
    unsOutputDebug("%s %d\n", __FUNCTION__, __LINE__);
    m_funcCallbackCaptureAudio = func;
    m_dwUser = dwUser;
}

DWORD WinAudioCapture::WaveXAPI_Callback(HWAVEIN hwavein, UINT uMsg, DWORD dwInstance, DWORD dwParam1, DWORD dwParam2)
{
    if (0 == dwInstance)
        return 0;

    WinAudioCapture* pAudioCapture = (WinAudioCapture*)dwInstance;
    return pAudioCapture->WaveInCallback(hwavein, uMsg, dwParam1, dwParam2);
}
DWORD WinAudioCapture::WaveInCallback(HWAVEIN hwavein, UINT uMsg, DWORD dwParam1, DWORD dwParam2)
{
    // 消息switch
    switch (uMsg)
    {
    case WIM_OPEN:        // 设备成功已打开
        unsOutputDebug("%s %d capture Audio WIM_OPEN\n", __FUNCTION__, __LINE__);
        break;
    case WIM_DATA:        // 缓冲区数据填充完毕
        {
            if (((LPWAVEHDR)dwParam1)->dwBytesRecorded > 0 && ((LPWAVEHDR)dwParam1)->dwBytesRecorded < m_nChunkSize)
                memset(((LPWAVEHDR)dwParam1)->lpData + ((LPWAVEHDR)dwParam1)->dwBytesRecorded, 0, m_nChunkSize - ((LPWAVEHDR)dwParam1)->dwBytesRecorded);

            unsOutputDebug("%s %d capture Audio:%d\n", __FUNCTION__, __LINE__, ((LPWAVEHDR)dwParam1)->dwBytesRecorded);
            // 把缓冲区数据拷贝出来
            if (NULL != m_funcCallbackCaptureAudio)
                m_funcCallbackCaptureAudio(((LPWAVEHDR)dwParam1)->lpData, m_nChunkSize, m_dwUser);

            if (!m_bStop)
                waveInAddBuffer(hwavein, (LPWAVEHDR)dwParam1, sizeof(WAVEHDR));//用完了添加到缓冲区
        }
        break;
    case WIM_CLOSE:// 操作成功完成
        unsOutputDebug("%s %d capture Audio WIM_CLOSE\n", __FUNCTION__, __LINE__);
        break;
    default:
        break;
    }
    return 0;
}

void WinAudioCapture::InitWaveIn()
{
    unsOutputDebug("%s %d\n", __FUNCTION__, __LINE__);
    m_waveform.wFormatTag      = WAVE_FORMAT_PCM;//声音格式为PCM
    m_waveform.nSamplesPerSec  = 8000;           //采样率，16000次/秒
    m_waveform.wBitsPerSample  = 16;             //采样比特，16bits/次
    m_waveform.nChannels       = 1;              //采样声道数，2声道
    m_waveform.nAvgBytesPerSec = 16000;          //每秒的数据率，就是每秒能采集多少字节的数据
    m_waveform.nBlockAlign     = 2;              //一个块的大小，采样bit的字节数乘以声道数
    m_waveform.cbSize          = 0;              //一般为0

    for (int layer = 0; layer < 2; layer++)
    {
        if (m_wHdr[layer].dwBufferLength > 0)
            continue;

        m_wHdr[layer].lpData = new char[m_nChunkSize];          // 8位缓冲区
        m_wHdr[layer].dwBufferLength = m_nChunkSize;                    // 缓冲区大小
        m_wHdr[layer].dwBytesRecorded = 0;                               // 这里是已填充字节的计数，对于结束时未填充的可以自行处理
        m_wHdr[layer].dwUser = layer;                           // 这是用户自定义数据，这里我将其设为缓冲层数的编号
        m_wHdr[layer].dwFlags = 0;                               // 用不着，保留
        m_wHdr[layer].dwLoops = 0;                               // 用不着，保留
        m_wHdr[layer].lpNext = NULL;                            // 用不着，保留
        m_wHdr[layer].reserved = 0;                               // 保留
    }
}

int  WinAudioCapture::Open()
{
    unsOutputDebug("%s %d\n", __FUNCTION__, __LINE__);
    InitWaveIn();
    MMRESULT ret = waveInOpen(&m_hWaveIn, WAVE_MAPPER, &m_waveform, (DWORD_PTR)(WinAudioCapture::WaveXAPI_Callback), (DWORD_PTR)this, CALLBACK_FUNCTION);
    if (MMSYSERR_NOERROR != ret)
        return ret;

    for (int layer = 0; layer < 2; layer++)
    {
        //m_wHdr[layer].lpData          = new char[m_nChunkSize];          // 8位缓冲区
        //m_wHdr[layer].dwBufferLength  = m_nChunkSize;                    // 缓冲区大小
        //m_wHdr[layer].dwBytesRecorded = 0;                               // 这里是已填充字节的计数，对于结束时未填充的可以自行处理
        //m_wHdr[layer].dwUser          = layer;                           // 这是用户自定义数据，这里我将其设为缓冲层数的编号
        //m_wHdr[layer].dwFlags         = 0;                               // 用不着，保留
        //m_wHdr[layer].dwLoops         = 0;                               // 用不着，保留
        //m_wHdr[layer].lpNext          = NULL;                            // 用不着，保留
        //m_wHdr[layer].reserved        = 0;                               // 保留
                                                                         // 部署缓存
        waveInPrepareHeader(m_hWaveIn, &m_wHdr[layer], sizeof(WAVEHDR)); // 配置头数据
        waveInAddBuffer(m_hWaveIn, &m_wHdr[layer], sizeof(WAVEHDR));     // 压入缓冲区
    }
    ret = waveInStart(m_hWaveIn);
    if (MMSYSERR_NOERROR != ret)
        return ret;

    m_bStop = false;
    return 0;
}
int  WinAudioCapture::Close()
{
    unsOutputDebug("%s %d\n", __FUNCTION__, __LINE__);
    m_bStop = true;

    // 设备停止
    waveInStop(m_hWaveIn);
    waveInReset(m_hWaveIn);
    // 释放缓冲区
    for (int layer = 0; layer < 2; layer++)
    {
        waveInUnprepareHeader(m_hWaveIn, &m_wHdr[layer], sizeof(WAVEHDR));
        //delete [] m_wHdr[layer].lpData;
    }
    waveInClose(m_hWaveIn);

    m_funcCallbackCaptureAudio = NULL;
    m_dwUser = 0;
    return 0;
}