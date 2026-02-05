#ifndef _WIN_AUDIO_DECODER_H_
#define _WIN_AUDIO_DECODER_H_

#ifdef WIN32
#include "SdlRender.h"
#include "YuvH264Muxer.h"
#include "YuvTextOverlay.h"
#include "FFmpeg2Mp4.h"
#include "UsrDomain.h"

extern "C" {
#include "libavcodec/avcodec.h"
#include "libswscale/swscale.h"
#include "libavformat/avformat.h"
}

#define TEST_SAVE_FILE 0
#define USE_SDL_AUDIO_DEVICE 0

class UsrSdlBlockRingBuffer
{
public:
    UsrSdlBlockRingBuffer()
        : m_szBuffer(NULL)
        , m_nBufferSize(0)
        , m_nWriteIndex(0)
        , m_nReadIndex(0)
        , m_nBytesCanRead(0)
    {
    }
    ~UsrSdlBlockRingBuffer()
    {
        if (NULL != m_szBuffer)
        {
            delete[] m_szBuffer;
            m_szBuffer = NULL;
        }
        m_nBufferSize = 0;
    }

    void Init(int buffSize)
    {
        if(NULL == m_szBuffer)
           m_szBuffer = new uint8_t[buffSize];
        if (!m_szBuffer)
            return;
        this->m_nBufferSize = buffSize;
    }

    void Write(uint8_t* src, int size)
    {
        if (!src || size == 0)
            return;
        LOCK_UNSMUTEX(m_mutex);
        int bytesCanWrite = size < (m_nBufferSize - m_nBytesCanRead) ? size : (m_nBufferSize - m_nBytesCanRead);

        if (bytesCanWrite <= m_nBufferSize - m_nWriteIndex)
        {
            memcpy(m_szBuffer + m_nWriteIndex, src, bytesCanWrite);
            m_nWriteIndex += bytesCanWrite;
            if (m_nWriteIndex == m_nBufferSize)
                m_nWriteIndex = 0;
        }
        else
        {
            int room = m_nBufferSize - m_nWriteIndex;
            memcpy(m_szBuffer + m_nWriteIndex, src, room);
            int left = bytesCanWrite - room;
            memcpy(m_szBuffer, src + room, left);
            m_nWriteIndex = left;
        }
        m_nBytesCanRead += bytesCanWrite;

    }

    int Read(uint8_t* dst, int size)
    {
        if (!dst || size == 0)
            return 0;
        LOCK_UNSMUTEX(m_mutex);
        int bytesRead = size < m_nBytesCanRead ? size : m_nBytesCanRead;
        if (bytesRead <= m_nBufferSize - m_nReadIndex)
        {
            memcpy(dst, m_szBuffer + m_nReadIndex, bytesRead);
            m_nReadIndex += bytesRead;
            if (m_nReadIndex == m_nBufferSize)
                m_nReadIndex = 0;
        }
        else
        {
            int bytesHead = m_nBufferSize - m_nReadIndex;
            memcpy(dst, m_szBuffer + m_nReadIndex, bytesHead);
            int bytesTail = bytesRead - bytesHead;
            memcpy(dst + bytesHead, m_szBuffer, bytesTail);
            m_nReadIndex = bytesTail;
        }
        m_nBytesCanRead -= bytesRead;
        return bytesRead;
    }
private:
    uint8_t*   m_szBuffer;
    int        m_nBufferSize;
    int        m_nReadIndex;
    int        m_nWriteIndex;
    int        m_nBytesCanRead;
    TcUnsMutex m_mutex;
};

class WinAudioDecoder
{
public:
    WinAudioDecoder(void);
    virtual ~WinAudioDecoder(void);

    int Open();
    void Close();

    int Play(const TsMediaFrame& mediaFrame);
    int Play(unsigned char* p_pData, int p_nDataLen, unsigned short p_nEncodeType = ENM_ENCODER_TYPE_H264);

private:
    int InitFfmpeg(AVCodecID p_enmAVCodecID);
    void UninitFfmpeg();

    int ffmpeg_decode(unsigned char* avpkt_data, int avpkt_size);

    int InitSdl(unsigned long  hWnd);
    void UninitSdl();

    void Display();

private:
    WinAudioDecoder(const WinAudioDecoder& p_objWinAudioDecoder);
    WinAudioDecoder& operator=(const WinAudioDecoder& p_objWinAudioDecoder);

    static void CB_FillAudioBuffer(void* userdata, Uint8* stream, int len);
    void FillAudioBuffer(Uint8* stream, int len);

private:
    //解码库参数
    AVCodec*		m_audioCodec;
    AVCodecContext* m_audioCodecCtx;
    AVFrame*		m_audioFrame;

    //编码类型
    unsigned short m_nEncoderType;

    bool            m_bOpen;

    UsrSdlBlockRingBuffer   m_audioBuffer;

    uint8_t* m_szBuffer;
    int m_nBufferSize;

    FILE*           m_pfPCM;

#if USE_SDL_AUDIO_DEVICE
    SDL_AudioDeviceID m_nAudioDvs;
#endif
};
#endif
#endif //_WIN_AUDIO_DECODER_H_