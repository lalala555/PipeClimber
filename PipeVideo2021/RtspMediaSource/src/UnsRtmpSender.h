#ifndef _UNS_RTMP_SENDER_H_
#define _UNS_RTMP_SENDER_H_

#include "mediacommon.h"
#include <string>
#include <vector>
#include <thread>
#include <memory>
#include <mutex>

#ifdef ENABLE_RTMP
    #include "rtmp.h"
#endif // !WIN32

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

class SrodBuffer;
using SrodBuffer_Ptr = std::shared_ptr<SrodBuffer>;

class UnsRtmpSender
{
public:
    UnsRtmpSender(void);
    virtual ~UnsRtmpSender(void);

    static void initRtmpParam(const std::string& p_rtmpIP, const int p_rtmpPort, const std::string& p_rtmpType);

    /**
    * 初始化并连接到服务器
    *
    * @param url 服务器上对应webapp的地址
    *
    * @成功则返回1 , 失败则返回0
    */
    //bool RTMP264_Connect(const TsMediaSourceID& mediaSourceID);
    bool RTMP264_Connect(const std::string& index, bool p_asyn = false);
    std::string getUrl();

    enum RtmpConnect
    {
        RTMP_DISCONNECT = 0,
        RTMP_CONNECTING,
        RTMP_CONNECTED,
    };
    RtmpConnect isConnected();

    /**
    * 将内存中的一段H.264编码的视频数据利用RTMP协议发送到服务器
    *
    * @param read_buffer 回调函数，当数据不足的时候，系统会自动调用该函数获取输入数据。
    *					2个参数功能：
    *					unsigned int8_t *buf：外部数据送至该地址
    *					int buf_size：外部数据大小
    *					返回值：成功读取的内存大小
    * @成功则返回1 , 失败则返回0
    */
    int RTMP264_Send(const SrodFrame* frame);
    int RTMP264_Send(const FrameHead* head, const char* data);

    /**
    * 断开连接，释放相关的资源。
    *
    */
    void RTMP264_Close(const char* file, int line);

private:
    int ReadFirstNaluFromBuf(NaluUnit& nalu, const char* frame, unsigned int frameLen, unsigned int& naluHeadPos);
    int ReadOneNaluFromBuf(NaluUnit& nalu, const char* frame, unsigned int frameLen, unsigned int& naluHeadPos);
    void CreateSpsPpsRtmpPacket();
    int SendVideoSpsPps();
    int SendH264Packet(unsigned char* data, unsigned int size, int bIsKeyFrame, unsigned int nTimestamp);
    int SendPacket(unsigned int nPacketType, unsigned char* data, unsigned int size, unsigned int nTimestamp);

    int SendAudioHeader();
    int SendAacData(const char* aacData, int dataLen, unsigned int audioTimestamp);

    void rtmpThread();
    void connectThread();

    void doClose(const char* file, int line);
    int doSend(const FrameHead* head, const char* data);

private:
    UnsRtmpSender(const UnsRtmpSender& ) = delete;
    UnsRtmpSender& operator=(const UnsRtmpSender& ) = delete;

private:
    static std::string  m_rtmpIP;
    static int          m_rtmpPort;
    static std::string  m_rtmpType;

    std::vector<unsigned int>  m_timestampVec;

    std::string         m_url;

#ifdef ENABLE_RTMP
    RTMP*       m_pRtmp;                //rtmp推流对象
#endif
    unsigned char*      m_pszRtmpBuff;          //rtmp 包统一分配的内存
    unsigned int        m_nBuffSize;            //内存大小

    unsigned char*      m_pszRtmpSpsPpsBuff;    //sps pps 数据包占用的内存
    unsigned int        m_nSpsPpsBuffSize;      //sps pps 占用内存大小

    unsigned char*      m_pszRtmpDataBuff;      //帧数据占用内存
    unsigned int        m_nDataBuffSize;        //帧数据占用内存大小

    NaluUnit    m_spsNalu;              //I帧 sps
    NaluUnit    m_ppsNalu;              //I帧 pps
    bool        m_bFirst;               //是否第一帧的标识

    long long       m_nFrameTimestamp;      //上一帧的时间戳
    unsigned int        m_nRtmpTimestamp;       //rtmp上一帧的时间戳

    std::shared_ptr<std::thread>    m_connectThread;
    RtmpConnect                     m_connectState;
    bool                            m_bAsyn;    //异步推流
    bool                            m_bAsynStop;    //异步停止标记
    std::mutex                      m_mutex;
    SrodBuffer_Ptr                  m_buff;
};
//#endif

#endif //_UNS_RTMP_SENDER_H_


