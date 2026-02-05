#ifndef _USR_PLAYER_H_
#define _USR_PLAYER_H_

#define TEST_SAVE_FILE 0

#define MULTIPROCESS_MUX    1   //是否采用多进程封装录像

#ifdef WIN32
    #include "SdlRender.h"
    #if MULTIPROCESS_MUX
        #include "YuvH264PipeMuxer.h"
    #else
        #include "YuvH264Muxer.h"
    #endif
    #include "YuvTextOverlay.h"
    #include "FFmpeg2Mp4.h"
    #include "WinAudioDecoder.h"
#endif
#include "UsrDomain.h"

extern "C" {
#include "libavcodec/avcodec.h"
#include "libswscale/swscale.h"
#include "libavformat/avformat.h"
}

class USRPlayer
{
public:
    USRPlayer(void);
    virtual ~USRPlayer(void);

    void SetCallbackPlay(funcCallbackFormat cbFormat, funcCallbackGetCache cbGetCache, funcCallbackDisplay cbDisplay);
    void SetCBStreamYUV(funcCBStreamYUV cbStreamYUV, ulong dwUser);
    void SetDisplayWnd(ulong hwnd);
    ulong GetDisplayWnd();

    void SetMediaSourceID(const TsMediaSourceID& mediaSourceID);

    int Open();
    void Close();

    int AudioOn();
    int AudioOff();

    int Play(const TsMediaFrame& mediaFrame);
    int Play(unsigned char* p_pData, int p_nDataLen, unsigned short p_nEncodeType = ENM_ENCODER_TYPE_H264);
    int Backup(const TsMediaFrame& mediaFrame);
    int DecodeFrame2Image(const TsMediaFrame& mediaFrame, const char* imageFullPath);

    void SetStretch(bool p_bStretch);
    void ResizeWindow(int width, int height);

    int SetImageFilters(SrodFilterFont* font, SrodFilterText* parrText, int size);
    int LocalSnapshot(const char* filename);

#ifdef WIN32
    int SetFilterText(SrodFilterType filterType, SrodFilterFont* font, SrodFilterText* parrText, int size, int showFrameCnt);
    int ModifyFilterText(SrodFilterType filterType, int textIndex, char* newText);
    int DisableFilterText(SrodFilterType filterType, char disable);

    void SetCBRecordStatus(funcCBRecordStatus cbFunc, ulong dwUser);
    int StartRecord(const char* file);
    int PauseRecord(char pause);
    int StopRecord(int forceStop);
    void SetBackupFile(const char* backupfile);
    void StopplayBackup();
#endif

private:
    enum SnapshotType
    {
        Snapshot_IDLE = 0,
        Snapshot_JPG,
        Snapshot_BMP
    };
    int InitFfmpeg(AVCodecID p_enmAVCodecID);
    void UninitFfmpeg();

    int InitHwDecoder(AVCodecContext* ctx);

    int ffmpeg_decode(unsigned char* avpkt_data, int avpkt_size);

    int InitSdl(unsigned long  hWnd);
    void UninitSdl();

    void Display();

    int CallbackDisplay();

    int pri_InitSnapshot(const char* filename);

    void SaveAsBMP();
    void SaveAsJPEG(AVFrame* frame);

private:
    USRPlayer(const USRPlayer& p_objUSRPlayer);
    USRPlayer& operator=(const USRPlayer& p_objUSRPlayer);

private:
    //解码库参数
    AVCodec*		m_codec;
    AVCodecContext* m_codecCtx;
    AVFrame*		m_frameYUV;

    enum AVHWDeviceType     m_hwDeviceType;
    AVBufferRef*            m_hwDeviceCtx;
    enum AVPixelFormat      m_hwPixFmt;

    //编码类型
    unsigned short m_nEncoderType;
    bool           m_bPlayAudio;

#ifdef WIN32
    WinAudioDecoder m_audioDecoder;
    //窗口渲染
    SDLRender*		m_SDLRender;
#endif

    ulong           m_nDisplayWnd;

    funcCBStreamYUV m_cbStreamYUV;
    ulong           m_dwUser;

    uchar*          m_pszYuvBuff;
    uint            m_nYuvBuffSize;
    uchar*          m_pszYuvData[AV_NUM_DATA_POINTERS];
    int             m_linesize[AV_NUM_DATA_POINTERS];

    //回调播放
    funcCallbackFormat		m_cbFormat;
    funcCallbackGetCache	m_cbGetCache;
    funcCallbackDisplay		m_cbDisplay;
    SwsContext*				m_swsCtx;
    int						m_nWidth;
    int						m_nHeight;

    //抓拍参数，目前不需要太多类型，故枚举出来，避免加锁
    int                     m_nSnapshotType;
    int						m_nSnapshotRet;
    char					m_szSnapshotFile[MAX_PATH];

#ifdef WIN32
    ///字幕叠加器
    TcUnsMutex              m_mutex;
    YuvTextOverlay*         m_arrYuvTextOverlay[3];
    YuvTextOverlay*         m_currYuvTextOverlay;
    YuvTextOverlay         m_ImageYuvTextOverlay;

    ///mp4 封装器
    FFmpeg2Mp4             m_FFmpeg2Mp4;
#if MULTIPROCESS_MUX
    YuvH264PipeMuxer        m_yuvH264Muxer;
#else
    YuvH264Muxer            m_yuvH264Muxer;
#endif
#endif

#if TEST_SAVE_FILE
    TestSaveFile            m_testSaveFile;
#endif

    INT64                   m_nTestYuvBegin;
    INT64                   m_nTestYuvEnd;

    TsMediaSourceID         m_mediaSourceID;
    int                     m_nFrameRate;

    INT64                   m_nLastTimestamp;
    INT64                   m_nCurrTimestamp;
    int                     m_nLastTdiff;
    int                     m_nCurrTdiff;
    int                     m_nSameFRcnt;
    int                     m_nSPDFrameRate;
};

#endif //_USR_PLAYER_H_