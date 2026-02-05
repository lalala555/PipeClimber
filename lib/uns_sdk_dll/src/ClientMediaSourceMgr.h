#ifndef _CLIENT_MEDIA_SOURCE_MGR_H_
#define _CLIENT_MEDIA_SOURCE_MGR_H_

#include "IMediaSourceMgrV2.h"
#include "ClientRobotMediaSource.h"
#include "ClientSdkSession.h"

class ClientMediaSourceMgr: public IMediaSourceMgrV2
{
public:
    static ClientMediaSourceMgr* GetInstance();
    virtual ~ClientMediaSourceMgr();

    virtual void SetMediaSensitivity(ushort sencond);
    virtual void SetStreamKeeping(bool keepingFlag);

    void SetRobotInfo(const char* robotID, int cameraNum);
    const char* GetRobotID();

    void SetMediaStatus(const TsRobotMediaStatus& mediaStatus);

    void SetUnsAddr(const char* unsIP, const int unsPort);
    void SetLoginUser(const char* name, const char* pwd);
    void SetTimeout(int timeout);
    void SetConnectInterval(ushort intervalMsec);

    int StartTalkback(int channelID, int streamID);
    int StopTalkback(int channelID, int streamID);
private:
    static int CALL_METHOD CBConnectIPC(TsMediaSourceID& mediaSourceID, TcUnsSocket& mediaSocket, ushort& consumerID, ulong dwUser);
    static int CALL_METHOD CBDisconnectIPC(ushort consumerID, ulong dwUser);

    int ConnectIPC(TsMediaSourceID& mediaSourceID, TcUnsSocket& mediaSocket, ushort& consumerID);
    int DisconnectIPC(ushort consumerID);

    int ConnectSession();
    void DisconnectSession(bool force);
private:
    ClientMediaSourceMgr();
    virtual bool AfterThreadStop();

    virtual void CheckMediaSource();
    virtual PIRobotMediaSource GetMediaSource(const char* robotID);

private:
    TcUnsMutex                          m_mutex;
    ClientSdkSession                    m_session;             //¿ØÖÆÍ¨ÐÅ

    ClientRobotMediaSource              m_robotMediaSource;
    TsRobotMediaStatus                  m_mediaStatus;
};

#endif // _CLIENT_MEDIA_SOURCE_MGR_H_

