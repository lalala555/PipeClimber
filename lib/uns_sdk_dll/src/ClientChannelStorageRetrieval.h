#ifndef _CLIENT_CHANNEL_STORAGE_RETRIEVAL_H_
#define _CLIENT_CHANNEL_STORAGE_RETRIEVAL_H_

#include "ChannelStorageRetrieval.h"
#include "TcUnsSocket.h"
#include "TsUnsCommand.h"

class ClientChannelStorageRetrieval : public ChannelStorageRetrieval
{
public:
    ClientChannelStorageRetrieval(void);
    virtual ~ClientChannelStorageRetrieval(void);

    void SetSocket(const TcUnsSocket& unsSocket);

private:
    virtual void CloseSource();

    virtual void ReleaseConsumer();

    virtual int DoLocateTime(const INT64 locateTime, INT64& frameTimestamp);

    virtual void HandleBlankSpace();

private:
    virtual int RetrievalFrame();
    int Read(int timeout);

    int RecvPacketHead(int timeout);
    int RecvFrame(int timeout);
    int RecvCmd(int timeout);
    int RecvPayload(char* recvBuff, int timeout);
    int RecvData(char* psBuff, const int nExpectDataLen, int timeout);

    int CheckLocateTime();

private:
    TcUnsSocket         m_MediaSocket;
    TsPacketHead		m_PacketHead;
    TsMediaFrameHead    m_FrameHead;
    INT64               m_nLocateTime;

    char*               m_pszRecvBuff;
    uint                m_nDataLen;
    bool                m_bHavePacketHead;

    char                m_szCmdBuff[256];

    INT64               m_nLastRecvFrame;
};
typedef ClientChannelStorageRetrieval* PClientChannelStorageRetrieval;

#endif //_CLIENT_CHANNEL_STORAGE_RETRIEVAL_H_