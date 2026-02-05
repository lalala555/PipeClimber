#ifndef _CLIENT_ROBOT_MEDIA_SOURCE_H_
#define _CLIENT_ROBOT_MEDIA_SOURCE_H_

#include "IRobotMediaSource.h"
#include "ClientMediaSource.h"

class ClientRobotMediaSource : public IRobotMediaSource
{
public:
    ClientRobotMediaSource();
    virtual ~ClientRobotMediaSource();

    virtual void SetMediaSensitivity(ushort sencond);
    virtual void SetStreamKeeping(bool keepingFlag);

    void SetRobotInfo(const char* robotID, int cameraNum);
    void SetConnectInterval(ushort connectIntervalMsec);

    void SetCBConnect(funcCBConnectIPC cbConnect, funcCBDisconnectIPC cbDisConnect, ulong dwUser);
    ushort GetConsumerID(ushort channelID);

    virtual void StopMedia();
private:
    virtual PIMediaSource GetMediaSource(ushort channelID);

private:
    ClientMediaSource       m_arrSource[MAX_IPC_NUM];
};

#endif // _CLIENT_ROBOT_MEDIA_SOURCE_H_
