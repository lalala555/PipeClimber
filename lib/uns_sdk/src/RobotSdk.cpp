#include "RobotSdk.h"
#include "RobotSdkImpl.h"
#include <stdio.h>
#include "UnsOnvifSdk.h"
#include "UnsVersion.h"
#include "UnsSerializationTool.h"
#include "UsrDomain.h"
#include "UnsVersionTool.h"
#include "RtspMediaSourceMgrV2.h"

RobotSdk::RobotSdk(void)
{
    pRobotSdkImpl = new RobotSdkImpl();
}

RobotSdk::~RobotSdk(void)
{
    if (NULL != pRobotSdkImpl)
    {
        delete pRobotSdkImpl;
        pRobotSdkImpl = NULL;
    }
}

int RobotSdk::SetMediaChannelDataTime(char* dvsIP, char* user, char* pwd)
{
    return SetSystemDateAndTime(dvsIP, user, pwd);
}

void RobotSdk::SetCallbackMediaStatus(funcCBMediaStatusV2 cbFun, ulong dwUser)
{
    RtspMediaSourceMgrV2::GetInstance()->SetCallbackMediaStatus(cbFun, dwUser);
}

void RobotSdk::SetUnsAddr(const char* unsIP, const int unsPort)
{
    pRobotSdkImpl->SetUnsAddr(unsIP, unsPort);
}
void RobotSdk::SetUserInfo(const char* name, const char* pwd, const char* robotID)
{
    pRobotSdkImpl->SetUserInfo(name, pwd, robotID);
}
void RobotSdk::SetRobotInfo(const TsRobotInfo& robotInfo)
{
    pRobotSdkImpl->SetRobotInfo(robotInfo);
}
void RobotSdk::SetMediaChannelInfo(const TsMediaChannelInfo& channelInfo, short mode)
{
    pRobotSdkImpl->SetMediaChannelInfo(channelInfo, mode);
}
void RobotSdk::SetTimeout(int p_nTimeout)
{
    pRobotSdkImpl->SetTimeout(p_nTimeout);
}

void RobotSdk::SetConnectInterval(int interval)
{
    pRobotSdkImpl->SetConnectInterval(interval);
}

void RobotSdk::SetCallbackConnectStatus(funcCallbackConnectStatus cbFunc, unsigned long dwUser)
{
    pRobotSdkImpl->SetCallbackConnectStatus(cbFunc, dwUser);
}

void RobotSdk::SetCallbackHandleMessage(funcCallbackHandleMessage cbFunc, unsigned long dwUser)
{
    pRobotSdkImpl->SetCallbackHandleMessage(cbFunc, dwUser);
}
int RobotSdk::Open()
{
    RecodeVersion("./log/version.log", ENM_DVS_SDK, ROBOT_SDK_VERSION, __DATE__);
    return pRobotSdkImpl->Open();
}
void RobotSdk::Close()
{
    pRobotSdkImpl->Close();
}

int RobotSdk::GetUnsDateTime(unsigned int& seconds)
{
    return pRobotSdkImpl->GetUnsDateTime(seconds);
}

int RobotSdk::GetRobotName(char* robotName, int size)
{
    return pRobotSdkImpl->GetRobotName(robotName, size);
}

int RobotSdk::GetPipeGallery(const char* galleryName, TsPipeGallery& pipeGallery)
{
    return pRobotSdkImpl->GetPipeGallery(galleryName, pipeGallery);
}

int RobotSdk::GetPipeGallery(const ushort galleryID, TsPipeGallery& pipeGallery)
{
    return pRobotSdkImpl->GetPipeGallery(galleryID, pipeGallery);
}
int RobotSdk::GetPipeGallery(ushort queryPos, TsPipeGalleryQueryResult& queryResult)
{
    return pRobotSdkImpl->GetPipeGallery(queryPos, queryResult);
}

int RobotSdk::SetRoadbase(const TsRoadbase& roadbase)
{
    return pRobotSdkImpl->SetRoadbase(roadbase);
}

int RobotSdk::AddRoadbaseS2e(const TsRoadbaseS2E& roadbaseS2E, ushort& s2eID)
{
	return pRobotSdkImpl->AddRoadbaseS2e(roadbaseS2E, s2eID);
}

int RobotSdk::NotifyCarStatus(const TsCarStatus & carStatus)
{
    return pRobotSdkImpl->NotifyCarStatus(carStatus);
}

int RobotSdk::NotifyBatteryInfo(const TsBatteryInfo & batteryInfo)
{
    return pRobotSdkImpl->NotifyBatteryInfo(batteryInfo);
}

int RobotSdk::NotifyRunningLog(const TsRobotRunningLog & runningStatus)
{
    return pRobotSdkImpl->NotifyRunningLog(runningStatus);
}

int RobotSdk::NotifyArmStatus(const TsRobotArmStatus & armStatus)
{
    return pRobotSdkImpl->NotifyArmStatus(armStatus);
}
int RobotSdk::NotifyPtzStatus(const TsRobotPtzStatus & ptzStatus)
{
    return pRobotSdkImpl->NotifyPtzStatus(ptzStatus);
}

int RobotSdk::NotifyAlarmInfo(const TsAlarmInfo & alarmInfo)
{
    return pRobotSdkImpl->NotifyAlarmInfo(alarmInfo);
}

int RobotSdk::NotifyTourStatus(const TsTourStatus & tourStatus)
{
    return pRobotSdkImpl->NotifyTourStatus(tourStatus);
}

int RobotSdk::NotifyThermal(const TsRobotThermal & robotThermal)
{
    return pRobotSdkImpl->NotifyThermal(robotThermal);
}

int RobotSdk::GetRoadbase(ushort galleryID, ushort queryPos, TsRoadbaseQueryResult & queryResult)
{
    return pRobotSdkImpl->GetRoadbase(galleryID, queryPos, queryResult);
}

int RobotSdk::RoadbaseCtrl(unsigned short groupID, unsigned char roadbaseID, unsigned short roadbaseType, unsigned short action)
{
    return pRobotSdkImpl->RoadbaseCtrl(groupID, roadbaseID, roadbaseType, action);
}

int RobotSdk::GetTourStation(unsigned short* arrID, unsigned short num, TsTourStationQueryResult & queryResult)
{
    return pRobotSdkImpl->GetTourStation(arrID, num, queryResult);
}
int RobotSdk::GetTourLine(unsigned short lineID, TsTourLine & tourLine)
{
    return pRobotSdkImpl->GetTourLine(lineID, tourLine);
}
int RobotSdk::UploadTourReport(const TsTourStatus & tourStatus, const char* reportFile, funcCallbackFileTransfer cbFun, unsigned long dwUser, bool singleStation)
{
    return pRobotSdkImpl->UploadTourReport(tourStatus, reportFile, cbFun, dwUser, singleStation);
}

int RobotSdk::Snapshot(unsigned short channelID, unsigned short streamID, TsMediaFrame & mediaFrame, unsigned short timeout)
{
    return RobotSdkImpl::Snapshot(channelID, streamID, mediaFrame, timeout);
}

int RobotSdk::Snapshot(unsigned short channelID, unsigned short streamID, const char* jpgPath)
{
    return RobotSdkImpl::Snapshot(channelID, streamID, jpgPath);
}
