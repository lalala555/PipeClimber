#ifndef _UNS_MEDIA_SOURCE_H_
#define _UNS_MEDIA_SOURCE_H_

#include "IMediaSource.h"
#include "UsrDomain.h"
#include "TcUnsSocket.h"
#include "TsUnsCommand.h"
#include "uns_rtmp/UnsRtmpSender.h"

/************************************************************************
Uns数据源
************************************************************************/
class UnsMediaSource : public IMediaSource
{
public:
    UnsMediaSource();
    virtual ~UnsMediaSource(void);

    virtual void SetDataChannel(const TcUnsSocket& mediaSocket);

protected:
    virtual int ConnectIPC();
    virtual int DisconnectIPC();

    virtual int ReadMediaData();

    virtual void BackChannel(const TsMediaFrame* frame);

    virtual short GetBackupMode();

    int Read(bool useEpoll, int timeout);
    int Sendv(iovec* dataList, int listCnt);

    int ParsePacketHead(char* pszData, int dataLen, int& consumeLen);
    int ParseFrame(TsMediaFrame& mediaFrame, char* pszData, int dataLen, int& consumeLen);
    int ParseCmd(char* pszData, int dataLen, int& consumeLen);

protected:
    TcUnsSocket				m_MediaSocket;

    bool                    m_bEnableTimestampCorrect;

    TsMediaFrame			m_MediaFrame;		//视频帧

    bool					m_bAlreadySetNoBlockForEpoll;
    bool                    m_bConnected;

    TsPacketHead		m_PacketHead;
    char*				m_pszRecvBuff;		//数据接收缓存
    int					m_nRecvBuffSize;	//接收缓存的大小
    int					m_nRecvDataLen;		//接收到的数据长度
    int					m_nBuffPos;			//

    UnsRtmpSender*      m_rtmpSender;       //rtmp推流
    int                 m_timeout;
};
typedef UnsMediaSource* PUnsMediaSource;

#endif // _UNS_MEDIA_SOURCE_H_

