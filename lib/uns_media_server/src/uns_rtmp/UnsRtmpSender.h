#ifndef _UNS_RTMP_SENDER_H_
#define _UNS_RTMP_SENDER_H_

#include "UsrDomain.h"

#ifndef USR_RTMP
//windows下暂时无需求
class UnsRtmpSender
{
public:
    UnsRtmpSender(void) {}
    virtual ~UnsRtmpSender(void) {}

    int RTMP264_Connect(const TsMediaSourceID& mediaSourceID);

    int RTMP264_Send(const TsMediaFrame* frame);

    void RTMP264_Close() {}

private:
    UnsRtmpSender(const UnsRtmpSender& p_objUnsRtmpSender);
    UnsRtmpSender& operator=(const UnsRtmpSender& p_objUnsRtmpSender);
};
#else

#include "rtmp.h"

/**
* _NaluUnit
* 内部结构体。该结构体主要用于存储和传递Nal单元的类型、大小和数据
*/
typedef struct _NaluUnit
{
    int type;
    int size;
    unsigned char* data;
} NaluUnit;

class UnsRtmpSender
{
public:
    UnsRtmpSender(void);
    virtual ~UnsRtmpSender(void);

    /**
    * 初始化并连接到服务器
    *
    * @param url 服务器上对应webapp的地址
    *
    * @成功则返回1 , 失败则返回0
    */
    int RTMP264_Connect(const TsMediaSourceID& mediaSourceID);

    /**
    * 将内存中的一段H.264编码的视频数据利用RTMP协议发送到服务器
    *
    * @param read_buffer 回调函数，当数据不足的时候，系统会自动调用该函数获取输入数据。
    *					2个参数功能：
    *					uint8_t *buf：外部数据送至该地址
    *					int buf_size：外部数据大小
    *					返回值：成功读取的内存大小
    * @成功则返回1 , 失败则返回0
    */
    int RTMP264_Send(const TsMediaFrame* frame);

    /**
    * 断开连接，释放相关的资源。
    *
    */
    void RTMP264_Close();

private:
    int ReadFirstNaluFromBuf(NaluUnit& nalu, const char* frame, uint frameLen, uint& naluHeadPos);
    int ReadOneNaluFromBuf(NaluUnit& nalu, const char* frame, uint frameLen, uint& naluHeadPos);
    void CreateSpsPpsRtmpPacket();
    int SendVideoSpsPps();
    int SendH264Packet(unsigned char* data, unsigned int size, int bIsKeyFrame, unsigned int nTimestamp);
    int SendPacket(unsigned int nPacketType, unsigned char* data, unsigned int size, unsigned int nTimestamp);

    int SendAudioHeader();
    int SendAacData(const char* aacData, int dataLen, uint audioTimestamp);

private:
    UnsRtmpSender(const UnsRtmpSender& p_objUnsRtmpSender);
    UnsRtmpSender& operator=(const UnsRtmpSender& p_objUnsRtmpSender);

private:
    RTMP*       m_pRtmp;                //rtmp推流对象
    uchar*      m_pszRtmpBuff;          //rtmp 包统一分配的内存
    uint        m_nBuffSize;            //内存大小

    uchar*      m_pszRtmpSpsPpsBuff;    //sps pps 数据包占用的内存
    uint        m_nSpsPpsBuffSize;      //sps pps 占用内存大小

    uchar*      m_pszRtmpDataBuff;      //帧数据占用内存
    uint        m_nDataBuffSize;        //帧数据占用内存大小

    NaluUnit    m_spsNalu;              //I帧 sps
    NaluUnit    m_ppsNalu;              //I帧 pps
    bool        m_bFirst;               //是否第一帧的标识

    INT64       m_nFrameTimestamp;      //上一帧的时间戳
    uint        m_nRtmpTimestamp;       //rtmp上一帧的时间戳
};
#endif

#endif //_UNS_RTMP_SENDER_H_


