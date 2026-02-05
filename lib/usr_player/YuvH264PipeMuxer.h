#ifndef _YUV_H264_PIPE_MUXER_H_
#define _YUV_H264_PIPE_MUXER_H_

extern "C" {
#include "libavcodec/avcodec.h"
}
#include "UsrDomain.h"
#include "TcUnsThread.h"
#include <queue>
#include "RecordPipeClient.h"

typedef std::queue<uint8_t*> BuffQueue;

class YuvH264PipeMuxer : public TcUnsThread
{
public:
    YuvH264PipeMuxer();
    ~YuvH264PipeMuxer();

    void SetRecordFlag(int recordFlag);
    int GetRecordFlag();

    void SetRecordFile(const char* recordFile);
    const char* GetRecordFile();

    void SetCBRecordStatus(funcCBRecordStatus cbFunc, ulong dwUser);

    int StartRecordPipe();

    //封装MP4
    int init(AVFrame* frameYUV, int framerate);
    void WriteFrame(AVFrame* frameYUV);
    void CloseMp4();

private:
    //ProxyThread*            m_muxingThread;
    virtual bool BeforeThreadStart();
    virtual bool AfterThreadStop();
    virtual int Thread();

    int Muxing();
    int MuxingEnd();

    void NotifyRecordStatus(int status, const char* func, int line);

private:
    char                    m_nRecordFlag;              //录像控制标记
    char                    m_szRecordFile[MAX_PATH];   //录像文件

    TcUnsMutex              m_mutex;                    //资源锁
    uint8_t*                m_szPictureBuf;             //图像缓存
    int                     m_nPictureSize;             //缓存大小
    BuffQueue               m_wBuffQueue;               //写队列
    BuffQueue               m_rBuffQueue;               //读队列

    AVFrame                 m_frameYUV;                 //帧信息
    int                     m_nFrameDataLen;            //帧数据长度
    bool                    m_bMuxing;                  //封装标记
    bool                    m_bSendFrame;               //是否发送帧信息

    RecordPipeClient        m_recorPipeClient;          //管道客户端
    short                   m_nPipeWaitCnt;             //管道连接等待计数

    INT64                   m_nWCnt;                    //写入帧计数
    bool                    m_bDropFrame;               //丢帧标记
    INT64                   m_nRSeq;                    //读出帧计数

    funcCBRecordStatus  m_cbRecordStatus;               //录像状态回调
    ulong               m_dwUser;                       //回调用户数据
    int                 m_nRecordStatus;                //录像状态
    uint                m_nRecordBlankCnt;              //录像空白计数
    int                 m_nFrameRate;                   //帧率
};


#endif //_YUV_H264_PIPE_MUXER_H_

