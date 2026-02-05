#pragma once
#include "./../include/SrodCallback.h"
#include "../common/protocpp/SrodPipeVideoDefine.pb.h"
#include "../common/protocpp/SrodPlaybackDefine.pb.h"
#include "../common/protocpp/SrodDeviceDefine.pb.h"
#include "../common/protocpp/SrodMediaDefine.pb.h"
#include <string>
#include "../common/protocpp/SrodLicenseDefine.pb.h"

using namespace std;

class PV
{
public:
	PV();
	static PV* Instance();
	int Init();
	void UnInit();
	int LoadConfig(Srod::PipeVideo::PVConfig& config);
	int SaveConfig(Srod::PipeVideo::PVConfig& config);

	int StartService(lpPipeVideoCallback pCallback, void* pUser);
	int StopService();
	int OnPipeVideoCB(int handle, int type, int error, void* pInParam, int inLength, void* pOutParam, int* outLength);

	int Login(string userName, string password);
	int Logout();
	int UserOperation(int opType, Srod::PipeVideo::User& inObj, Srod::PipeVideo::UserList& outObjs);
	bool GetCurrentUser(Srod::PipeVideo::User& user);

	int GenerateMachineCode(string& strMachineCode);
	int Register(string strRegisterCode, Srod::License::LicenseInfo& licenseInfo);

	int TitleOperation(int opType, Srod::PipeVideo::Title& inObj, Srod::PipeVideo::TitleList& outObjs);
	int SetCurrentTitle(Srod::PipeVideo::Title& title);
	bool GetCurrentTitle(Srod::PipeVideo::Title& title);

	int VideoOsdOperation(int opType, Srod::PipeVideo::VideoOSD& inObj, Srod::PipeVideo::VideoOSDList& outObjs);

	int VideoRecordOperation(int opType, Srod::PipeVideo::VideoRecord& inObj, Srod::PipeVideo::VideoRecordList& outObjs);
	int ImageOperation(int opType, Srod::PipeVideo::Image& inObj, Srod::PipeVideo::ImageList& outObjs);
	int BugOperation(int opType, Srod::PipeVideo::Bug& inObj, Srod::PipeVideo::BugList& outObjs);

	int StartPlayback(Srod::PipeVideo::VideoRecord record, unsigned long wndId);
	int StopPlayback();
	int PlaybackSnapshot(Srod::PipeVideo::Image& image);
	int PlaybackCtrl(Srod::Playback::PlaybackCtrlParam param);

	int OpenDevice();
	int CloseDevice();
	int CableCarCtrl(Srod::Device::CableCarCtrlParam param);
	int CableCarAttribute(Srod::Device::CableCarAttributeParam& inParam, Srod::Device::CableCarAttribute& outAttribute);
	int CarCtrl(Srod::Device::CarCtrlParam param);
	int CarAttribute(Srod::Device::CarAttributeParam& inParam, Srod::Device::CarAttribute& outAttribute);
	int PtzCtrl(Srod::Device::PtzCtrlParam param);
	int PtzAttribute(Srod::Device::PtzAttributeParam& inParam, Srod::Device::PtzAttribute& outAttribute);

	int CameraCtrl(Srod::Media::CameraCtrlParam& param);
	int StartLivePlay(unsigned long wndId);
	int StopLivePlay();
	int StartRecord(Srod::PipeVideo::VideoRecord& record);
	int PauseRecord(bool pause);
	int StopRecord();
	int LiveSnapshot(Srod::PipeVideo::Image& image);
	void GetCableCarAttribute(Srod::Device::CableCarAttribute& cableCarAttribute);
	void GetCableCarStatus(Srod::Device::CableCarStatus& cableCarStatus);
	void GetCarAttribute(Srod::Device::CarAttribute& carAttribute);
	void GetCarStatus(Srod::Device::CarStatus& carStatus);
	void GetPtzAttribute(Srod::Device::PtzAttribute& ptzAttribute);
	void GetPtzStatus(Srod::Device::PtzStatus& ptzStatus);
	void GetPlaybackStatus(Srod::Playback::PlaybackStatus& playbackStatus);
private:
	static PV* m_instance;
	lpPipeVideoCallback m_pCallback;
	void* m_pUser;
	int m_playbackHandle;
	int m_liveHandle;
	Srod::Device::CableCarAttribute m_cableCarAttribute;
	Srod::Device::CableCarStatus m_cableCarStatus;
	Srod::Device::CarAttribute m_carAttribute;
	Srod::Device::CarStatus m_carStatus;
	Srod::Device::PtzAttribute m_ptzAttribute;
	Srod::Device::PtzStatus m_ptzStatus;
	Srod::Playback::PlaybackStatus m_playbackStatus;
};

