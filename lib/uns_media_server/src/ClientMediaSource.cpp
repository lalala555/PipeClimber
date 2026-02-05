#include "ClientMediaSource.h"
#include "USRError.h"

ClientMediaSource::ClientMediaSource(void)
    : m_cbConnectIPC(NULL)
    , m_cbDisconnectIPC(NULL)
    , m_dwUser(0)
    , m_nConsumerID(0)
{
    UnsMediaSource::m_bEnableTimestampCorrect = false;
}

ClientMediaSource::~ClientMediaSource(void)
{
}

void ClientMediaSource::SetCBConnect(funcCBConnectIPC cbConnect, funcCBDisconnectIPC cbDisConnect, ulong dwUser)
{
    m_cbConnectIPC = cbConnect;
    m_cbDisconnectIPC = cbDisConnect;
    m_dwUser = dwUser;
}

ushort ClientMediaSource::GetConsumerID()
{
    return m_nConsumerID;
}

int ClientMediaSource::ConnectIPC()
{
    if (NULL == m_cbConnectIPC)
        return USR_ERR_DVS_NOT_READY;

    int nRet = m_cbConnectIPC(m_MediaSourceID, m_MediaSocket, m_nConsumerID, m_dwUser);
    if ( USR_SUCCESS != nRet)
        return nRet;
    m_bConnected = true;

    return UnsMediaSource::ConnectIPC();
}
int ClientMediaSource::DisconnectIPC()
{
    if (NULL == m_cbDisconnectIPC)
        return USR_ERR_DVS_NOT_READY;

    m_cbDisconnectIPC(m_nConsumerID, m_dwUser);

    return UnsMediaSource::DisconnectIPC();
}
