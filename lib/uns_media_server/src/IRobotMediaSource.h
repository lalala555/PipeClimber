#ifndef _I_ROBOT_MEDIA_SOURCE_H_
#define _I_ROBOT_MEDIA_SOURCE_H_

#include "UsrDomain.h"
#include "IMediaSource.h"

class IMediaSourceMgrV2;
class IRobotMediaSource
{
    friend class IMediaSource;
public:
    IRobotMediaSource();
    virtual ~IRobotMediaSource();
	void SetMediaSourceMgr(IMediaSourceMgrV2* mediaSourceMgr);
    virtual void SetMediaSensitivity(ushort sencond) = 0;
    virtual void SetStreamKeeping(bool keepingFlag) = 0;

    int InitMedia(const TsMediaSourceID& mediaSourceID, const PIMediaConsumer pConsumer);
    void UninitMedia(const TsMediaSourceID& mediaSourceID, const int consumerID);

    virtual void StopMedia() = 0;

    bool CheckMediaStatus(TsRobotMediaStatus& status);
    void GetMediaStatus(TsRobotMediaStatus& status);

    const char* GetRobotID()const;

protected:
    void InitMediaStatus(const char* robotID, ushort cameraNum);
    void ResetMediaStatus();

    void UpdateMediaStatus(ushort channelID, int status);

private:
    virtual PIMediaSource GetMediaSource(ushort channelID) = 0;

protected:
    IMediaSourceMgrV2*      m_mediaSourceMgr;
    TsRobotMediaStatus      m_MediaStatus;
};
typedef IRobotMediaSource* PIRobotMediaSource;

#endif // _I_ROBOT_MEDIA_SOURCE_H_

