#include "UnsRtmpSender.h"
#include "SrodError.pb.h"
#include <stdio.h>
#include <stdlib.h>
#include "logger.h"
#include "SrodBuffer.h"

#ifdef ENABLE_RTMP
    #include "rtmp_sys.h"
    #include "amf.h"
#endif

//#ifdef WIN32
//    #include <windows.h>
//    #pragma comment(lib,"WS2_32.lib")
//    #pragma comment(lib,"winmm.lib")
//#endif

//定义包头长度，RTMP_MAX_HEADER_SIZE=18
#define RTMP_HEAD_SIZE   (sizeof(RTMPPacket)+RTMP_MAX_HEADER_SIZE)
#define H264_NALU_HEAD  4
#define STREAM_CHANNEL_METADATA  0x03
#define STREAM_CHANNEL_VIDEO     0x04
#define STREAM_CHANNEL_AUDIO     0x05

enum
{
    VIDEO_CODECID_H264 = 7,
};


std::string UnsRtmpSender::m_rtmpIP = "127.0.0.1";
int UnsRtmpSender::m_rtmpPort = 1935;
std::string  UnsRtmpSender::m_rtmpType = "";// "hls";

UnsRtmpSender::UnsRtmpSender(void)
    : m_pszRtmpBuff(NULL)
    , m_nBuffSize(0)
    , m_bFirst(true)
    , m_nRtmpTimestamp(0)
    , m_nFrameTimestamp(0)
    , m_timestampVec(25, 0)
    , m_connectState(RTMP_DISCONNECT)
#ifdef ENABLE_RTMP
    , m_pRtmp(NULL)
#endif
    , m_bAsyn(false)
    , m_bAsynStop(true)
{
}
UnsRtmpSender::~UnsRtmpSender(void)
{
#ifdef ENABLE_RTMP
    RTMP264_Close(__FILE__, __LINE__);
#endif
    if (m_pszRtmpBuff)
    {
        delete[] m_pszRtmpBuff;
        m_pszRtmpBuff = NULL;
        m_nBuffSize = 0;
    }
}

void UnsRtmpSender::initRtmpParam(const std::string& p_rtmpIP, const int p_rtmpPort, const std::string& p_rtmpType)
{
    m_rtmpIP = p_rtmpIP;
    m_rtmpPort = p_rtmpPort;
    m_rtmpType = p_rtmpType;
    log("rtmp.log", "%s ip:%s port:%d app:%s\n", __FUNCTION__, p_rtmpIP.c_str(), p_rtmpPort, p_rtmpType.c_str());
}

//bool UnsRtmpSender::RTMP264_Connect(const TsMediaSourceID& mediaSourceID)
//{
//    std::string mediaSource = std::string(mediaSourceID.sRobotID) + "_" + std::to_string(mediaSourceID.nChannelID) + "_" + std::to_string(mediaSourceID.nStreamID);
//#ifdef ENABLE_RTMP
//    return RTMP264_Connect(mediaSource);
//#else
//    return false;
//#endif
//}
bool UnsRtmpSender::RTMP264_Connect(const std::string& index, bool p_asyn)
{
    if (m_connectState)
        return true;
    m_bAsyn = p_asyn;
    if (m_bAsyn)
        m_bAsynStop = false;

    char url[128] = { 0 };
    if (m_rtmpType.empty())
        sprintf(url, "rtmp://%s:%d/%s", m_rtmpIP.c_str(), m_rtmpPort, index.c_str());
    else
        sprintf(url, "rtmp://%s:%d/%s/%s", m_rtmpIP.c_str(), m_rtmpPort, m_rtmpType.c_str(), index.c_str());
    m_url = std::string(url);

    m_timestampVec.clear();
    m_connectState = RTMP_CONNECTING;
    m_connectThread = std::make_shared<std::thread>(&UnsRtmpSender::rtmpThread, this);
    m_connectThread->detach();
    return true;
}

void UnsRtmpSender::rtmpThread()
{
    connectThread();
    if (!m_bAsyn)
        return;

    {
        std::lock_guard<std::mutex> lk(m_mutex);
        m_buff = std::make_shared<SrodBuffer>();
        m_buff->alloc(1024 * 1024);
    }

    char* data = nullptr;
    while (!m_bAsynStop)
    {
        data = nullptr;
        {
            std::lock_guard<std::mutex> lk(m_mutex);
            data = m_buff->data();
        }
        if (nullptr == data)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            continue;
        }
        FrameHead* head = (FrameHead*)data;
        const char* frame = data + sizeof(FrameHead);
        int nRet = doSend(head, frame);
        if (Srod::Error::SROD_ERR_SUCCESS != nRet)
        {
            if (Srod::Error::SROD_ERR_NOT_READY != nRet)
                break;
        }

        std::lock_guard<std::mutex> lk(m_mutex);
        m_buff->updateReadOffset(sizeof(FrameHead) + head->_frameLen);
    }
    doClose(__FILE__, __LINE__);
}
void UnsRtmpSender::connectThread()
{
#ifdef ENABLE_RTMP
    m_pRtmp = RTMP_Alloc();
    RTMP_Init(m_pRtmp);
    int nRet = FALSE;
    do
    {
        /*设置URL*/
        nRet = RTMP_SetupURL(m_pRtmp, (char*)m_url.c_str());
        if (FALSE == nRet)
        {
            log("rtmp.log", "[%s] RTMP_SetupURL failed\n", m_url.c_str());
            break;
        }
        /*设置可写,即发布流,这个函数必须在连接前使用,否则无效*/
        RTMP_EnableWrite(m_pRtmp);

        /*连接服务器*/
        nRet = RTMP_Connect(m_pRtmp, NULL);
        if (FALSE == nRet)
        {
            log("rtmp.log", "[%s] RTMP_Connect failed\n", m_url.c_str());
            break;
        }

        /*连接流*/
        nRet = RTMP_ConnectStream(m_pRtmp, 0);
        if (FALSE == nRet)
        {
            RTMP_Close(m_pRtmp);
            log("rtmp.log", "[%s] RTMP_ConnectStream failed\n", m_url.c_str());
            break;
        }
    }
    while (0);
    if (FALSE == nRet)
    {
        RTMP_Free(m_pRtmp);
        m_pRtmp = nullptr;
        m_connectState = RTMP_DISCONNECT;
        return;
    }
    m_bFirst = true;
    m_nFrameTimestamp = 0;
    m_nRtmpTimestamp = 0;
    m_connectState = RTMP_CONNECTED;
    log("rtmp.log", "[%s] %p RTMP264_Connect success\n", m_url.c_str(), this);
#endif
}
std::string UnsRtmpSender::getUrl()
{
    return m_url;
}

UnsRtmpSender::RtmpConnect UnsRtmpSender::isConnected()
{
    return m_connectState;
    //if (nullptr == m_pRtmp)
    //    return RTMP_DISCONNECT;

    //return RTMP_IsConnected(m_pRtmp);
}

void UnsRtmpSender::RTMP264_Close(const char* file, int line)
{
    if (m_bAsyn)
    {
        m_bAsynStop = true;
        return;
    }
    doClose(file, line);
}
void UnsRtmpSender::doClose(const char* file, int line)
{
#ifdef ENABLE_RTMP
    if (m_pRtmp)
    {
        RTMP_Close(m_pRtmp);
        RTMP_Free(m_pRtmp);
        m_pRtmp = NULL;
        m_bFirst = true;
        log("rtmp.log", "[%s] %p RTMP_Close from %s %d\n", m_url.c_str(), this, file, line);
    }
#endif
    m_connectState = RTMP_DISCONNECT;
}

/**
 * 发送RTMP数据包
 *
 * @param nPacketType 数据类型
 * @param data 存储数据内容
 * @param size 数据大小
 * @param nTimestamp 当前包的时间戳
 *
 * @成功则返回 1 , 失败则返回一个小于0的数
 */
int UnsRtmpSender::SendPacket(unsigned int nPacketType, unsigned char* data, unsigned int size, unsigned int nTimestamp)
{
    int nRet = Srod::Error::SROD_ERR_NOT_SUPPORT;
#ifdef ENABLE_RTMP
    RTMPPacket* packet;
    /*分配包内存和初始化,len为包体长度*/
    packet = (RTMPPacket*)m_pszRtmpDataBuff;
    memset(packet, 0, RTMP_HEAD_SIZE);
    /*包体内存*/
    packet->m_body = (char*)packet + RTMP_HEAD_SIZE;
    packet->m_nBodySize = size;
    memcpy(packet->m_body, data, size);
    packet->m_hasAbsTimestamp = 0;
    packet->m_packetType = nPacketType; /*此处为类型有两种一种是音频,一种是视频*/
    packet->m_nInfoField2 = m_pRtmp->m_stream_id;
    packet->m_nChannel = STREAM_CHANNEL_VIDEO;

    packet->m_headerType = RTMP_PACKET_SIZE_LARGE;
    if (RTMP_PACKET_TYPE_AUDIO == nPacketType && size != 4)
        packet->m_headerType = RTMP_PACKET_SIZE_MEDIUM;
    packet->m_nTimeStamp = nTimestamp;
    /*发送*/
    if (RTMP_IsConnected(m_pRtmp))
    {
        nRet = RTMP_SendPacket(m_pRtmp, packet, TRUE); /*TRUE为放进发送队列,FALSE是不放进发送队列,直接发送*/
        if (TRUE != nRet)
            log("rtmp.log", "[%s] %s timestamp:%u\n", m_url.c_str(), __FUNCTION__, packet->m_nTimeStamp);
    }
#endif
    return nRet;
}

void UnsRtmpSender::CreateSpsPpsRtmpPacket()
{
#ifdef ENABLE_RTMP
    RTMPPacket* packet = (RTMPPacket*)m_pszRtmpSpsPpsBuff; //rtmp包结构
    memset(packet, 0, RTMP_HEAD_SIZE);

    packet->m_body = (char*)packet + RTMP_HEAD_SIZE;
    unsigned char* body = (unsigned char*)packet->m_body;

    int i = 0;

    body[i++] = 0x17;
    body[i++] = 0x00;

    body[i++] = 0x00;
    body[i++] = 0x00;
    body[i++] = 0x00;

    /*AVCDecoderConfigurationRecord*/
    body[i++] = 0x01;
    body[i++] = m_spsNalu.data[1];
    body[i++] = m_spsNalu.data[2];
    body[i++] = m_spsNalu.data[3];
    body[i++] = 0xff;

    /*sps*/
    body[i++] = 0xe1;
    body[i++] = (m_spsNalu.size >> 8) & 0xff;
    body[i++] = m_spsNalu.size & 0xff;
    memcpy(&body[i], m_spsNalu.data, m_spsNalu.size);
    i += m_spsNalu.size;

    /*pps*/
    body[i++] = 0x01;
    body[i++] = (m_ppsNalu.size >> 8) & 0xff;
    body[i++] = m_ppsNalu.size & 0xff;
    memcpy(&body[i], m_ppsNalu.data, m_ppsNalu.size);
    i += m_ppsNalu.size;

    packet->m_packetType = RTMP_PACKET_TYPE_VIDEO;
    packet->m_nBodySize = i;
    packet->m_nChannel = 0x04;
    packet->m_nTimeStamp = 0;
    packet->m_hasAbsTimestamp = 0;
    packet->m_headerType = RTMP_PACKET_SIZE_LARGE;
    packet->m_nInfoField2 = m_pRtmp->m_stream_id;
#endif
}

/**
 * 发送视频的sps和pps信息
 *
 * @param pps 存储视频的pps信息
 * @param pps_len 视频的pps信息长度
 * @param sps 存储视频的pps信息
 * @param sps_len 视频的sps信息长度
 *
 * @成功则返回 1 , 失败则返回0
 */
int UnsRtmpSender::SendVideoSpsPps()
{
    int nRet = Srod::Error::SROD_ERR_NOT_SUPPORT;
#ifdef ENABLE_RTMP
    if (!m_bFirst)
        return TRUE;

    RTMPPacket* packet = (RTMPPacket*)m_pszRtmpSpsPpsBuff; //rtmp包结构

    /*调用发送接口*/
    nRet = RTMP_SendPacket(m_pRtmp, packet, TRUE);
    if (TRUE != nRet)
        log("rtmp.log", "[%s] %s timestamp:%u\n", m_url.c_str(), __FUNCTION__, packet->m_nTimeStamp);
#endif
    return nRet;
}

/**
 * 发送H264数据帧
 *
 * @param data 存储数据帧内容
 * @param size 数据帧的大小
 * @param bIsKeyFrame 记录该帧是否为关键帧
 * @param nTimeStamp 当前帧的时间戳
 *
 * @成功则返回 1 , 失败则返回0
 */
int UnsRtmpSender::SendH264Packet(unsigned char* data, unsigned int size, int bIsKeyFrame, unsigned int nTimestamp)
{
    if (data == NULL && size < 11)
        return false;

    int nRet = Srod::Error::SROD_ERR_NOT_SUPPORT;
#ifdef ENABLE_RTMP
    RTMPPacket* packet = (RTMPPacket*)m_pszRtmpDataBuff;
    memset(packet, 0, RTMP_HEAD_SIZE);
    /*包体内存*/
    packet->m_body = (char*)packet + RTMP_HEAD_SIZE;
    packet->m_hasAbsTimestamp = 0;
    packet->m_packetType = RTMP_PACKET_TYPE_VIDEO; /*此处为类型有两种一种是音频,一种是视频*/
    packet->m_nInfoField2 = m_pRtmp->m_stream_id;
    packet->m_nChannel = 0x04;

    packet->m_headerType = RTMP_PACKET_SIZE_MEDIUM;
    //if (RTMP_PACKET_TYPE_AUDIO == nPacketType && size != 4)
    //    packet->m_headerType = RTMP_PACKET_SIZE_MEDIUM;
    packet->m_nTimeStamp = nTimestamp;

    char* body = packet->m_body;

    int i = 0;
    if (bIsKeyFrame)
    {
        body[i++] = 0x17;// 1:Iframe  7:AVC
        SendVideoSpsPps();
    }
    else
    {
        body[i++] = 0x27;// 2:Pframe  7:AVC
    }

    body[i++] = 0x01;// AVC NALU
    body[i++] = 0x00;
    body[i++] = 0x00;
    body[i++] = 0x00;


    // NALU size
    body[i++] = size >> 24 & 0xff;
    body[i++] = size >> 16 & 0xff;
    body[i++] = size >> 8 & 0xff;
    body[i++] = size & 0xff;
    // NALU data
    memcpy(&body[i], data, size);

    packet->m_nBodySize = i + size;

    /*发送*/
    if (RTMP_IsConnected(m_pRtmp))
    {
        nRet = RTMP_SendPacket(m_pRtmp, packet, TRUE); /*TRUE为放进发送队列,FALSE是不放进发送队列,直接发送*/
        if (TRUE != nRet)
        {
            m_connectState = RTMP_DISCONNECT;
            log("rtmp.log", "[%s] %s timestamp:%u\n", m_url.c_str(), __FUNCTION__, packet->m_nTimeStamp);
        }
    }
#endif
    return nRet;
}

/**
 * 从内存中读取出第一个Nal单元
 *
 * @param nalu 存储nalu数据
 * @param read_buffer 回调函数，当数据不足的时候，系统会自动调用该函数获取输入数据。
 *					2个参数功能：
 *					unsigned int8_t *buf：外部数据送至该地址
 *					int buf_size：外部数据大小
 *					返回值：成功读取的内存大小
 * @成功则返回 1 , 失败则返回0
 */
int UnsRtmpSender::ReadFirstNaluFromBuf(NaluUnit& nalu, const char* frame, unsigned int frameLen, unsigned int& naluHeadPos)
{
#ifdef ENABLE_RTMP
    while (naluHeadPos < frameLen)
    {
        //search for nal header
        if (frame[naluHeadPos++] == 0x00 &&
                frame[naluHeadPos++] == 0x00 )
        {
            if (frame[naluHeadPos++] == 0x01) // 00 00 01
                goto gotnal_head;
            else
            {
                //cuz we have done an i++ before,so we need to roll back now
                naluHeadPos--;
                if (frame[naluHeadPos++] == 0x00 &&
                        frame[naluHeadPos++] == 0x01) // 00 00 00 01
                    goto gotnal_head;
                else
                    continue;
            }
        }
        else
            continue;

        //search for nal tail which is also the head of next nal
gotnal_head:
        //normal case:the whole nal is in this m_pFileBuf
        int nNaluType = frame[naluHeadPos] & 0x1f;
        if (0x06 == nNaluType)
            continue;

        nalu.type = nNaluType;
        nalu.data = (unsigned char*)frame + naluHeadPos;
        if (0x01 == nNaluType || 0x05 == nNaluType)
        {
            nalu.size = frameLen - naluHeadPos;
            return true;
        }

        int nNaluTailPos = naluHeadPos;
        while (nNaluTailPos < frameLen)
        {
            if (frame[nNaluTailPos++] == 0x00 &&
                    frame[nNaluTailPos++] == 0x00 )
            {
                if (frame[nNaluTailPos++] == 0x01)
                {
                    nalu.size = (nNaluTailPos - 3) - naluHeadPos;
                    break;
                }
                else
                {
                    nNaluTailPos--;
                    if (frame[nNaluTailPos++] == 0x00 &&
                            frame[nNaluTailPos++] == 0x01)
                    {
                        nalu.size = (nNaluTailPos - 4) - naluHeadPos;
                        break;
                    }
                }
            }
        }

        naluHeadPos = nNaluTailPos;
        return TRUE;
    }
    return FALSE;
#else
    return 0;
#endif
}

/**
 * 从内存中读取出一个Nal单元
 *
 * @param nalu 存储nalu数据
 * @param read_buffer 回调函数，当数据不足的时候，系统会自动调用该函数获取输入数据。
 *					2个参数功能：
 *					unsigned int8_t *buf：外部数据送至该地址
 *					int buf_size：外部数据大小
 *					返回值：成功读取的内存大小
 * @成功则返回 1 , 失败则返回0
 */
int UnsRtmpSender::ReadOneNaluFromBuf(NaluUnit& nalu, const char* frame, unsigned int frameLen, unsigned int& naluHeadPos)
{
#ifdef ENABLE_RTMP
    nalu.type = frame[naluHeadPos] & 0x1f;
    if (0x01 == nalu.type || 0x05 == nalu.type)
    {
        nalu.data = (unsigned char*)frame + naluHeadPos;
        nalu.size = frameLen - naluHeadPos;
        return true;
    }

    int nNaluTailPos = naluHeadPos;
    int nalustart;//nal的开始标识符是几个00
    nalu.size = 0;

    while (nNaluTailPos < frameLen)
    {
        //search for nal tail
        if (frame[nNaluTailPos++] == 0x00 &&
                frame[nNaluTailPos++] == 0x00)
        {
            if (frame[nNaluTailPos++] == 0x01)
            {
                nalustart = 3;
                goto gotnal ;
            }
            else
            {
                //cuz we have done an i++ before,so we need to roll back now
                nNaluTailPos--;
                if (frame[nNaluTailPos++] == 0x00 &&
                        frame[nNaluTailPos++] == 0x01)
                {
                    nalustart = 4;
                    goto gotnal;
                }
                else
                    continue;
            }
        }
        else
            continue;

gotnal:

        nalu.size = nNaluTailPos - naluHeadPos - nalustart;
        if (nalu.type == 0x06)
        {
            naluHeadPos = nNaluTailPos;
            nalu.type = frame[naluHeadPos] & 0x1f;
            if (0x01 == nalu.type || 0x05 == nalu.type)
            {
                nalu.data = (unsigned char*)frame + naluHeadPos;
                nalu.size = frameLen - naluHeadPos;
                return TRUE;
            }
            continue;
        }
        nalu.data = (unsigned char*)frame + naluHeadPos;
        naluHeadPos = nNaluTailPos;
        return TRUE;
    }

    return FALSE;
#else
    return 0;
#endif // !WIN32
}

int UnsRtmpSender::RTMP264_Send(const SrodFrame* frame)
{
#ifdef ENABLE_RTMP
    return RTMP264_Send(&frame->_head, frame->_frame);
#else
    return Srod::Error::SROD_ERR_NOT_SUPPORT;
#endif
}

int UnsRtmpSender::RTMP264_Send(const FrameHead* head, const char* data)
{
    if (!m_bAsyn)
        return doSend(head, data);

    std::lock_guard<std::mutex> lk(m_mutex);
    if (nullptr == m_buff)
        return Srod::Error::SROD_ERR_NOT_READY;

    unsigned int total = sizeof(FrameHead) + head->_frameLen;
    if ((char*)head + sizeof(FrameHead) == data)
        m_buff->append((char*)head, total);
    else
        m_buff->append({ {(const char*)head, sizeof(FrameHead)}, {data, head->_frameLen} });

    return Srod::Error::SROD_ERR_SUCCESS;
}

int UnsRtmpSender::doSend(const FrameHead* head, const char* data)
{
#ifdef ENABLE_RTMP
    if (m_bFirst)
    {
        if (FRAME_I != head->_frameType)
            return Srod::Error::SROD_ERR_NOT_READY;
    }

    if (m_nBuffSize < head->_frameLen)
    {
        if (nullptr == m_pszRtmpBuff)
            delete[] m_pszRtmpBuff;

        m_nBuffSize = (head->_frameLen / 1000 + 100) * 1000;
        m_pszRtmpBuff = new unsigned char[m_nBuffSize];
    }

    if (ENCODING_H264 == head->_encodingType)
    {
        unsigned int nFrameDataLen = head->_frameLen;
        unsigned int nNalHeadPos = 0;
        int bKeyframe = 0;
        NaluUnit nalu;
        if (FRAME_I == head->_frameType)
        {
            bKeyframe = 1;
            if (m_bFirst)
            {
                // 读取SPS帧
                ReadFirstNaluFromBuf(m_spsNalu, data, nFrameDataLen, nNalHeadPos);

                // 读取PPS帧
                ReadOneNaluFromBuf(m_ppsNalu, data, nFrameDataLen, nNalHeadPos);

                m_pszRtmpSpsPpsBuff = m_pszRtmpBuff;
                m_nSpsPpsBuffSize = RTMP_HEAD_SIZE + m_spsNalu.size + m_ppsNalu.size + 64;

                m_pszRtmpDataBuff = m_pszRtmpBuff + m_nSpsPpsBuffSize;
                m_nDataBuffSize = m_nBuffSize - m_nSpsPpsBuffSize;

                CreateSpsPpsRtmpPacket();

                // 读取帧数据
                ReadOneNaluFromBuf(nalu, data, nFrameDataLen, nNalHeadPos);
            }
            else
            {
                // 跳过sps pps 读取帧数据
                nNalHeadPos = m_spsNalu.size + m_ppsNalu.size + H264_NALU_HEAD * 2;
                ReadFirstNaluFromBuf(nalu, data, nFrameDataLen, nNalHeadPos);
            }
        }
        else
            ReadFirstNaluFromBuf(nalu, data, nFrameDataLen, nNalHeadPos);

        // 计算 rtmp 时间戳
        if (m_nFrameTimestamp > 0)
            m_nRtmpTimestamp += (unsigned int)(head->_timestamp - m_nFrameTimestamp);
        m_nFrameTimestamp = head->_timestamp;

        m_timestampVec.push_back(m_nRtmpTimestamp);
        int nRet = SendH264Packet(nalu.data, nalu.size, bKeyframe, m_nRtmpTimestamp);

        if (25 <= m_timestampVec.size() || TRUE != nRet)
        {
            if (TRUE != nRet)
            {
                char szTimestamp[256] = { 0 };
                int nPos = 0;
                for (auto it : m_timestampVec)
                    nPos += sprintf(szTimestamp + nPos, "%u ", it);

                log("rtmp.log", "%s ret:%d %s\n", m_url.c_str(), nRet, szTimestamp);
            }
            m_timestampVec.clear();
        }

        if (m_bFirst)
        {
            m_bFirst = false;
            log("rtmp.log", "[%s] %p Send First Frame:%u ret:%d\n", m_url.c_str(), this, head->_frameLen, nRet);
        }
        if (TRUE != nRet)
        {
            log("rtmp.log", "[%s] %s timestamp:%u\n", m_url.c_str(), __FUNCTION__, m_nRtmpTimestamp);
            return Srod::Error::SROD_ERR_HANDLE_FAILED;
        }
    }
    else if (ENCODING_G711 == head->_encodingType)
    {
        //SendAudioHeader();
        //SendAacData(frame->pszData, frame->tsMediaFrameHead.nDataLength, m_nRtmpTimestamp);
    }
    else
        return Srod::Error::SROD_ERR_NOT_SUPPORT;

    return Srod::Error::SROD_ERR_SUCCESS;
#else
    return Srod::Error::SROD_ERR_NOT_SUPPORT;
#endif
}

int UnsRtmpSender::SendAudioHeader()
{
    int nRet = Srod::Error::SROD_ERR_NOT_SUPPORT;
#ifdef ENABLE_RTMP
    RTMPPacket* packet = (RTMPPacket*)m_pszRtmpDataBuff;
    memset(packet, 0, RTMP_HEAD_SIZE);
    /*包体内存*/
    packet->m_body = (char*)packet + RTMP_HEAD_SIZE;

    packet->m_body[0] = 0xAF;  // MP3 AAC format 48000Hz
    packet->m_body[1] = 0x00;
    packet->m_body[2] = 0x11;
    packet->m_body[3] = 0x90;//0x10修改为0x90,2016-1-19

    packet->m_headerType = RTMP_PACKET_SIZE_MEDIUM;
    packet->m_packetType = RTMP_PACKET_TYPE_AUDIO;
    packet->m_hasAbsTimestamp = 0;
    packet->m_nChannel = STREAM_CHANNEL_AUDIO;
    packet->m_nTimeStamp = 0;
    packet->m_nInfoField2 = m_pRtmp->m_stream_id;
    packet->m_nBodySize = 4;

    if (RTMP_IsConnected(m_pRtmp))
    {
        nRet = RTMP_SendPacket(m_pRtmp, packet, TRUE); /*TRUE为放进发送队列,FALSE是不放进发送队列,直接发送*/
        if (TRUE != nRet)
            log("rtmp.log", "[%s] %s timestamp:%u\n", m_url.c_str(), __FUNCTION__, packet->m_nTimeStamp);
    }
#endif
    return nRet;
}

int UnsRtmpSender::SendAacData(const char* aacData, int dataLen, unsigned int audioTimestamp)
{
    int nRet = Srod::Error::SROD_ERR_NOT_SUPPORT;
#ifdef ENABLE_RTMP
    //rtmp包结构
    int size = dataLen + 2;
    RTMPPacket* packet = (RTMPPacket*)m_pszRtmpDataBuff;
    memset(packet, 0, RTMP_HEAD_SIZE);
    /*包体内存*/
    packet->m_body = (char*)packet + RTMP_HEAD_SIZE;

    int i = 0;
    // MP3 AAC format 48000Hz
    packet->m_body[i++] = 0xAF;
    packet->m_body[i++] = 0x01;
    memcpy(&packet->m_body[i], aacData, dataLen);

    packet->m_headerType = RTMP_PACKET_SIZE_MEDIUM;
    packet->m_packetType = RTMP_PACKET_TYPE_AUDIO;
    packet->m_hasAbsTimestamp = 0;
    packet->m_nChannel = STREAM_CHANNEL_AUDIO;
    packet->m_nTimeStamp = audioTimestamp;
    packet->m_nInfoField2 = m_pRtmp->m_stream_id;
    packet->m_nBodySize = size;

    //调用发送接口
    nRet = RTMP_SendPacket(m_pRtmp, packet, TRUE);
    if (TRUE != nRet)
        log("rtmp.log", "[%s] %s timestamp:%u\n", m_url.c_str(), __FUNCTION__, packet->m_nTimeStamp);
#endif
    return nRet;
}
