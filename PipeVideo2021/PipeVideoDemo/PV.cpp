#include "PV.h"
#include "../common/protocpp/SrodPipeVideoDefine.pb.h"
#include "../common/protocpp/SrodLicenseDefine.pb.h"
#include "../utility/StringHelper.h"
#include "../include/SrodPipeVideoApi.h"
#include "../common/protocpp/SrodError.pb.h"
#include "../common/protocpp/SrodCallbackType.pb.h"

#define MAX_BUF_SIZE 10240

PV* PV::m_instance = nullptr;


const string KEY_CABLE_CAR_SN = "cable_car_sn";
const string KEY_CAR_SN = "car_sn";


int CALLBACK PipeVideoCallbackInPV(
	void* pUser,
	int handle,
	int type,
	int error,
	void* pInParam,
	int inLength,
	void* pOutParam,
	int* outLength
)
{
    PV* pDlg = (PV*)pUser;
	pDlg->OnPipeVideoCB(handle, type, error, pInParam, inLength, pOutParam, outLength);
	return 0;
}

int PV::OnPipeVideoCB(int handle, int type, int error, void* pInParam, int inLength, void* pOutParam, int* outLength)
{
	switch (type)
	{
	case Srod::CallBackType::CB_CABLE_CAR_CTRL:
		break;
	case Srod::CallBackType::CB_CABLE_CAR_ATTRIBUTE:
		m_cableCarAttribute.ParseFromArray(pInParam, inLength);
		break;
	case Srod::CallBackType::CB_CABLE_CAR_STATUS:
		m_cableCarStatus.ParseFromArray(pInParam, inLength);
		break;
	case Srod::CallBackType::CB_CAR_CTRL:
		break;
	case Srod::CallBackType::CB_CAR_ATTRIBUTE:
		m_carAttribute.ParseFromArray(pInParam, inLength);
		break;
	case Srod::CallBackType::CB_CAR_STATUS:
		m_carStatus.ParseFromArray(pInParam, inLength);
		break;
	case Srod::CallBackType::CB_PTZ_CTRL:
		break;
	case Srod::CallBackType::CB_PTZ_ATTRIBUTE:
		m_ptzAttribute.ParseFromArray(pInParam, inLength);
		break;
	case Srod::CallBackType::CB_PTZ_STATUS:
		m_ptzStatus.ParseFromArray(pInParam, inLength);
		break;
	case Srod::CallBackType::CB_PLAYBACK_STATUS:
		m_playbackStatus.ParseFromArray(pInParam, inLength);
		break;
	default:
		break;
	}

	if (m_pCallback)
		m_pCallback(m_pUser, handle, type, error, pInParam, inLength, nullptr, nullptr);

	return 0;
}

PV::PV()
{
	m_pCallback = nullptr;
	m_pUser = nullptr;
	m_playbackHandle = -1;
	m_liveHandle = -1;
}

PV* PV::Instance()
{
    if (m_instance == nullptr)
        m_instance = new PV();
    return m_instance;
}

int PV::Init()
{
	int ret = SROD_PV_Init();
	return ret;
}

void PV::UnInit()
{
	SROD_PV_UnInit();
}

int PV::LoadConfig(Srod::PipeVideo::PVConfig& config)
{
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
    int ret = SROD_PV_LoadConfig(pBufOut, &length);
    config.ParseFromArray(pBufOut, length);
	delete[]pBufOut;
	return ret;
}

int PV::SaveConfig(Srod::PipeVideo::PVConfig& config)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
    int size = config.ByteSizeLong();
    config.SerializeToArray(pBufIn, length);
	int ret = SROD_PV_SaveConfig(pBufIn, size);
    delete[]pBufIn;
	return ret;
}

int PV::StartService(lpPipeVideoCallback pCallback, void* pUser)
{
    m_pCallback = pCallback;
    m_pUser = pUser;

    int ret = SROD_PV_StartService(PipeVideoCallbackInPV, this);
	return ret;
}

int PV::StopService()
{
    int ret = SROD_PV_StopService();
	return ret;
}

int PV::Login(string userName, string password)
{
    int ret = SROD_PV_Login(userName.c_str(), (char*)password.c_str());

    return ret;
}

int PV::Logout()
{
    int ret = SROD_PV_Logout();

	return ret;
}

int PV::UserOperation(int opType, Srod::PipeVideo::User& inObj, Srod::PipeVideo::UserList& outUsers)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = inObj.ByteSizeLong();
	inObj.SerializeToArray(pBufIn, length);
    int ret = SROD_PV_UserOperation(opType, pBufIn, size, pBufOut, &length);
    outUsers.ParseFromArray(pBufOut, length);
	delete[]pBufIn;
	delete[]pBufOut;

    return ret;
}

bool PV::GetCurrentUser(Srod::PipeVideo::User& user)
{
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
    int ret = SROD_PV_GetCurrentUser(pBufOut, &length);
    user.ParseFromArray(pBufOut, length);
	delete[]pBufOut;

	return ret;
}

int PV::GenerateMachineCode(string& strMachineCode)
{
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
    int ret = SROD_PV_GenerateMachineCode(pBufOut, &length);
    strMachineCode = pBufOut;
	delete[]pBufOut;

	return ret;
}

int PV::Register(string strRegisterCode, Srod::License::LicenseInfo& licenseInfo)
{
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;

    int ret = SROD_PV_Register((char*)strRegisterCode.c_str(), pBufOut, &length);
    licenseInfo.ParseFromArray(pBufOut, length);
	delete[]pBufOut;
	return ret;
}

int PV::TitleOperation(int opType, Srod::PipeVideo::Title& inObj, Srod::PipeVideo::TitleList& outObjs)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = inObj.ByteSizeLong();
    inObj.SerializeToArray(pBufIn, length);
    int ret = SROD_PV_TitleOperation(opType, pBufIn, size, pBufOut, &length);
    outObjs.ParseFromArray(pBufOut, length);
	delete[]pBufIn;
	delete[]pBufOut;
	return ret;
}

int PV::SetCurrentTitle(Srod::PipeVideo::Title& title)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = title.ByteSizeLong();
    title.SerializeToArray(pBufIn, length);
    int ret = SROD_PV_SetCurrentTitle(pBufIn, size);
	delete[]pBufIn;
	return ret;
}

bool PV::GetCurrentTitle(Srod::PipeVideo::Title& title)
{
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
    int ret = SROD_PV_GetCurrentTitle(pBufOut, &length);
    title.ParseFromArray(pBufOut, length);
	delete[]pBufOut;
	return ret;
}

int PV::VideoOsdOperation(int opType, Srod::PipeVideo::VideoOSD& inObj, Srod::PipeVideo::VideoOSDList& outObjs)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = inObj.ByteSizeLong();
	inObj.SerializeToArray(pBufIn, length);
	int ret = SROD_PV_VideoOSDOperation(opType, pBufIn, size, pBufOut, &length);
	outObjs.ParseFromArray(pBufOut, length);
	delete[]pBufIn;
	delete[]pBufOut;
	return ret;
}

int PV::VideoRecordOperation(int opType, Srod::PipeVideo::VideoRecord& inObj, Srod::PipeVideo::VideoRecordList& outObjs)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = inObj.ByteSizeLong();
	inObj.SerializeToArray(pBufIn, length);
	int ret = SROD_PV_VideoRecordOperation(opType, pBufIn, size, pBufOut, &length);
	outObjs.ParseFromArray(pBufOut, length);
	delete[]pBufIn;
	delete[]pBufOut;
	return ret;
}

int PV::ImageOperation(int opType, Srod::PipeVideo::Image& inObj, Srod::PipeVideo::ImageList& outObjs)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = inObj.ByteSizeLong();
	inObj.SerializeToArray(pBufIn, length);
	int ret = SROD_PV_ImageOperation(opType, pBufIn, size, pBufOut, &length);
	outObjs.ParseFromArray(pBufOut, length);
	delete[]pBufIn;
	delete[]pBufOut;
	return ret;
}

int PV::BugOperation(int opType, Srod::PipeVideo::Bug& inObj, Srod::PipeVideo::BugList& outObjs)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = inObj.ByteSizeLong();
	inObj.SerializeToArray(pBufIn, length);
	int ret = SROD_PV_BugOperation(opType, pBufIn, size, pBufOut, &length);
	outObjs.ParseFromArray(pBufOut, length);
	delete[]pBufIn;
	delete[]pBufOut;
	return ret;
}

int PV::StartPlayback(Srod::PipeVideo::VideoRecord record, unsigned long wndId)
{
	if (m_playbackHandle != -1)
		return 0;
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = record.ByteSizeLong();
	record.SerializeToArray(pBufIn, length);
	int ret = SROD_PV_StartPlayback(&m_playbackHandle, pBufIn, size, wndId, PipeVideoCallbackInPV, this);
	delete[]pBufIn;
	return ret;
}

int PV::StopPlayback()
{
	if (m_playbackHandle == -1)
		return 0;
	int ret = SROD_PV_StopPlayback(m_playbackHandle);
	m_playbackStatus.Clear();
	m_playbackHandle = -1;
    return ret;
}

int PV::PlaybackSnapshot(Srod::PipeVideo::Image& image)
{
	if (m_playbackHandle == -1)
		return 0;
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	Srod::Playback::SnapshotInfo snap;
	int ret = SROD_PV_PlaybackSnapshot(m_playbackHandle, nullptr, pBufOut, &length);
	image.ParseFromArray(pBufOut, length);
	delete[]pBufOut;
    return ret;
}

int PV::PlaybackCtrl(Srod::Playback::PlaybackCtrlParam param)
{
	if (m_playbackHandle == -1)
		return 0;
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = param.ByteSizeLong();
	param.SerializeToArray(pBufIn, length);
	int ret = SROD_PV_PlaybackCtrl(m_playbackHandle, pBufIn, size);
	delete[]pBufIn;
	return ret;
}

int PV::OpenDevice()
{
    int ret = SROD_PV_OpenDevice();
    return ret;
}

int PV::CloseDevice()
{
    int ret = SROD_PV_CloseDevice();
    return ret;
}

int PV::CableCarCtrl(Srod::Device::CableCarCtrlParam param)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = param.ByteSizeLong();
	param.SerializeToArray(pBufIn, length);
	int ret = SROD_PV_CableCarCtrl(pBufIn, size);
	delete[]pBufIn;
	return ret;
}

int PV::CableCarAttribute(Srod::Device::CableCarAttributeParam& inParam, Srod::Device::CableCarAttribute& outAttribute)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = inParam.ByteSizeLong();
	inParam.SerializeToArray(pBufIn, length);
	int ret = SROD_PV_CableCarAttribute(pBufIn, size, pBufOut, &length);
	outAttribute.ParseFromArray(pBufOut, length);
	delete[]pBufIn;
	delete[]pBufOut;

    return ret;
}

int PV::CarCtrl(Srod::Device::CarCtrlParam param)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = param.ByteSizeLong();
	param.SerializeToArray(pBufIn, length);
	int ret = SROD_PV_CarCtrl(pBufIn, size);
	delete[]pBufIn;

    return ret;
}

int PV::CarAttribute(Srod::Device::CarAttributeParam& inParam, Srod::Device::CarAttribute& outAttribute)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = inParam.ByteSizeLong();
	inParam.SerializeToArray(pBufIn, length);
	int ret = SROD_PV_CarAttribute(pBufIn, size, pBufOut, &length);
	outAttribute.ParseFromArray(pBufOut, length);
	delete[]pBufIn;
	delete[]pBufOut;

	return ret;
}

int PV::PtzCtrl(Srod::Device::PtzCtrlParam param)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = param.ByteSizeLong();
	param.SerializeToArray(pBufIn, length);
	int ret = SROD_PV_PtzCtrl(pBufIn, size);
	delete[]pBufIn;

	return ret;
}

int PV::PtzAttribute(Srod::Device::PtzAttributeParam& inParam, Srod::Device::PtzAttribute& outAttribute)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = inParam.ByteSizeLong();
	inParam.SerializeToArray(pBufIn, length);
	int ret = SROD_PV_PtzAttribute(pBufIn, size, pBufOut, &length);
	outAttribute.ParseFromArray(pBufOut, length);
	delete[]pBufIn;
	delete[]pBufOut;

	return ret;
}

int PV::CameraCtrl(Srod::Media::CameraCtrlParam& param)
{
	char* pBufIn = new char[MAX_BUF_SIZE];
	memset(pBufIn, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int size = param.ByteSizeLong();
	param.SerializeToArray(pBufIn, length);
	int ret = SROD_PV_CameraCtrl(pBufIn, length);
	delete[]pBufIn;

	return ret;
}

int PV::StartLivePlay(unsigned long wndId)
{
	int ret = SROD_PV_StartLivePlay(&m_liveHandle, wndId, PipeVideoCallbackInPV, this);
	return ret;
}

int PV::StopLivePlay()
{
	int ret = SROD_PV_StopLivePlay(m_liveHandle);
	m_liveHandle = -1;
	return ret;
}

int PV::StartRecord(Srod::PipeVideo::VideoRecord& record)
{
	if (m_liveHandle == -1)
		return 0;
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
    int ret = SROD_PV_StartRecord(m_liveHandle, pBufOut, &length);
	record.ParseFromArray(pBufOut, length);
	delete[]pBufOut;

	return ret;
}

int PV::PauseRecord(bool pause)
{
	if (m_liveHandle == -1)
		return 0;
	int ret = SROD_PV_PauseRecord(m_liveHandle, pause);
    return ret;
}

int PV::StopRecord()
{
	if (m_liveHandle == -1)
		return 0;
	int ret = SROD_PV_StopRecord(m_liveHandle);
	return ret;
}

int PV::LiveSnapshot(Srod::PipeVideo::Image& image)
{
	if (m_liveHandle == -1)
		return 0;
	char* pBufOut = new char[MAX_BUF_SIZE];
	memset(pBufOut, 0, MAX_BUF_SIZE);
	int length = MAX_BUF_SIZE;
	int ret = SROD_PV_LiveSnapshot(m_liveHandle, pBufOut, &length);
	image.ParseFromArray(pBufOut, length);
	delete[]pBufOut;

	return ret;
}

void PV::GetCableCarAttribute(Srod::Device::CableCarAttribute& cableCarAttribute)
{
	cableCarAttribute = m_cableCarAttribute;
}

void PV::GetCableCarStatus(Srod::Device::CableCarStatus& cableCarStatus)
{
	cableCarStatus = m_cableCarStatus;
}

void PV::GetCarAttribute(Srod::Device::CarAttribute& carAttribute)
{
	carAttribute = m_carAttribute;
}

void PV::GetCarStatus(Srod::Device::CarStatus& carStatus)
{
	carStatus = m_carStatus;
}

void PV::GetPtzAttribute(Srod::Device::PtzAttribute& ptzAttribute)
{
	ptzAttribute = m_ptzAttribute;
}

void PV::GetPtzStatus(Srod::Device::PtzStatus& ptzStatus)
{
	ptzStatus = m_ptzStatus;
}

void PV::GetPlaybackStatus(Srod::Playback::PlaybackStatus& playbackStatus)
{
	playbackStatus = m_playbackStatus;
}

