#ifndef _CLIENT_MEDIA_SOURCE_H_
#define _CLIENT_MEDIA_SOURCE_H_

#include "UnsMediaSource.h"
#include "UsrCommonConst.h"

typedef int (CALL_METHOD* funcCBConnectIPC)(TsMediaSourceID& mediaSourceID, TcUnsSocket& mediaSocket, ushort& consumerID, ulong dwUser);
typedef int (CALL_METHOD* funcCBDisconnectIPC)(ushort consumerID, ulong dwUser);

class ClientMediaSource : public UnsMediaSource
{
public:
    ClientMediaSource(void);
    virtual ~ClientMediaSource(void);

    void SetCBConnect(funcCBConnectIPC cbConnect, funcCBDisconnectIPC cbDisConnect, ulong dwUser);
    ushort GetConsumerID();

private:
    virtual int ConnectIPC();
    virtual int DisconnectIPC();

private:
    ClientMediaSource(const ClientMediaSource& p_objClientMediaSource);
    ClientMediaSource& operator=(const ClientMediaSource& p_objClientMediaSource);

private:
    funcCBConnectIPC        m_cbConnectIPC;
    funcCBDisconnectIPC     m_cbDisconnectIPC;
    ulong                   m_dwUser;
    ushort                  m_nConsumerID;
};

#endif //_CLIENT_MEDIA_SOURCE_H_