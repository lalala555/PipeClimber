#include "SrodLicenseApi.h"
#include "SrodError.pb.h"
#include "SrodPipeVideoDefine.pb.h"
#include "SrodPlaybackDefine.pb.h"
#include "SrodDeviceDefine.pb.h"
#include "SrodMediaDefine.pb.h"
#include "SrodError.pb.h"
#include "PBSerializer.h"
#include "PipeVideo.h"
#include "SrodPipeVideoApi.h"



SROD_C_API int SROD_PV_Init()
{
    PipeVideo::Instance();
    return Srod::Error::SROD_ERR_SUCCESS;
}

SROD_C_API void SROD_PV_UnInit()
{
    if (PipeVideo::GetInstance() != nullptr)
        PipeVideo::GetInstance()->ClosePV();
    PipeVideo::ClearPV();
    return;
}

SROD_C_API int SROD_PV_StartService(lpPipeVideoCallback p_lpCallback, void* p_pUser)
{
    PipeVideo::Instance()->StartService(p_lpCallback, p_pUser);
    return Srod::Error::SROD_ERR_SUCCESS;
}

SROD_C_API int SROD_PV_StopService()
{
    PipeVideo::Instance()->StopService();

    return Srod::Error::SROD_ERR_SUCCESS;
}

SROD_C_API int SROD_PV_LoadConfig(void* p_pConfig, int* p_length)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::PVConfig config;
    bool ok = PipeVideo::Instance()->LoadConfig(config);
    ret = PBSerializer<Srod::PipeVideo::PVConfig>::SerializeToArray(config, p_pConfig, p_length);

    return ret;
}

SROD_C_API int SROD_PV_SaveConfig(void* p_pConfig, int p_length)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::PVConfig config;
    ret = PBSerializer<Srod::PipeVideo::PVConfig>::ParseFromArray(config, p_pConfig, p_length);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    bool ok = PipeVideo::Instance()->SaveConfig(config);

    return ret;
}

SROD_C_API int SROD_PV_SaveCalib(int index, void* p_pConfig, int p_length)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::Device::CalibratingParam param;
    ret = PBSerializer<Srod::Device::CalibratingParam>::ParseFromArray(param, p_pConfig, p_length);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    bool ok = PipeVideo::Instance()->SaveCalib(index, param);

    return ret;
}

SROD_C_API int SROD_PV_GetCalib(int index, void* p_pConfig, int p_length)
{
    return PipeVideo::Instance()->GetCalib(index, p_pConfig,  p_length);
}

SROD_C_API int SROD_PV_Login(const char* p_szUsername, char* p_szPassword)
{
    string userName;
    string password;
    if (p_szUsername)
        userName = p_szUsername;
    if (p_szPassword)
        password = p_szPassword;
    int ret = PipeVideo::Instance()->Login(userName, password);
    return ret;
}

SROD_C_API int SROD_PV_Logout()
{
    PipeVideo::Instance()->Logout();

    return Srod::Error::SROD_ERR_SUCCESS;
}

SROD_C_API int SROD_PV_GetCurrentUser(void* p_pOutParam, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::User user;
    bool ok = PipeVideo::Instance()->GetCurrentUser(user);
    if (!ok)
        return Srod::Error::SROD_ERR_FAILED;

    ret = PBSerializer<Srod::PipeVideo::User>::SerializeToArray(user, p_pOutParam, p_outLength);
    return ret;
}

SROD_C_API int SROD_PV_UserOperation(int p_opType, void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::User inUser;
    Srod::PipeVideo::UserList outUsers;
    bool ok = false;
    if (p_opType != Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY)
    {
        ret = PBSerializer<Srod::PipeVideo::User>::ParseFromArray(inUser, p_pInParam, p_inLength);
        if (ret != Srod::Error::SROD_ERR_SUCCESS)
            return ret;
    }

    ret = PipeVideo::Instance()->UserOperation(p_opType, inUser, outUsers);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    if (p_opType == Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY)
        ret = PBSerializer<Srod::PipeVideo::UserList>::SerializeToArray(outUsers, p_pOutParam, p_outLength);

    return ret;
}

SROD_C_API int SROD_PV_GenerateMachineCode(char* p_szMachineCode, int* p_length)
{
    int ret = PipeVideo::Instance()->GenerateMachineCode(p_szMachineCode, p_length);
    return ret;
}

SROD_C_API int SROD_PV_Register(char* p_szRegisterCode, void* p_licenseInfo, int* p_length)
{
    int ret = PipeVideo::Instance()->Register(p_szRegisterCode, p_licenseInfo, p_length);
    return ret;
}

SROD_C_API int SROD_PV_TitleOperation(int p_opType, void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::Title inTitle;
    Srod::PipeVideo::TitleList outTitles;
    if (p_opType != Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY)
    {
        ret = PBSerializer<Srod::PipeVideo::Title>::ParseFromArray(inTitle, p_pInParam, p_inLength);
        if (ret != Srod::Error::SROD_ERR_SUCCESS)
            return ret;
    }

    ret = PipeVideo::Instance()->TitleOperation(p_opType, inTitle, outTitles);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    if (p_opType == Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY)
        ret = PBSerializer<Srod::PipeVideo::TitleList>::SerializeToArray(outTitles, p_pOutParam, p_outLength);

    return ret;
}

SROD_C_API int SROD_PV_SetCurrentTitle(void* p_pInParam, int p_inLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::Title title;
    ret = PBSerializer<Srod::PipeVideo::Title>::ParseFromArray(title, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    ret = PipeVideo::Instance()->SetCurrentTitle(title);
    return ret;
}

SROD_C_API int SROD_PV_GetCurrentTitle(void* p_pOutParam, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::Title title;
    bool ok = PipeVideo::Instance()->GetCurrentTitle(title);
    if (!ok)
        return Srod::Error::SROD_ERR_FAILED;

    ret = PBSerializer<Srod::PipeVideo::Title>::SerializeToArray(title, p_pOutParam, p_outLength);
    return ret;
}

SROD_C_API int SROD_PV_VideoOSDOperation(int p_opType, void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::VideoOSD inOsd;
    Srod::PipeVideo::VideoOSDList outOsds;
    if (p_opType != Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY)
    {
        ret = PBSerializer<Srod::PipeVideo::VideoOSD>::ParseFromArray(inOsd, p_pInParam, p_inLength);
        //osd多条时切换后添加备注时暂时有误，暂时屏蔽
        //if (ret != Srod::Error::SROD_ERR_SUCCESS)
        // return ret;
    }

    ret = PipeVideo::Instance()->VideoOsdOperation(p_opType, inOsd, outOsds);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    if (p_opType == Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY)
        ret = PBSerializer<Srod::PipeVideo::VideoOSDList>::SerializeToArray(outOsds, p_pOutParam, p_outLength);
    return ret;
}

SROD_C_API int SROD_PV_VideoRecordOperation(int p_opType, void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::VideoRecord inRecord;
    Srod::PipeVideo::VideoRecordList outRecords;
    if (p_opType != Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY)
    {
        ret = PBSerializer<Srod::PipeVideo::VideoRecord>::ParseFromArray(inRecord, p_pInParam, p_inLength);
        if (ret != Srod::Error::SROD_ERR_SUCCESS)
            return ret;
    }

    ret = PipeVideo::Instance()->VideoRecordOperation(p_opType, inRecord, outRecords);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    if (p_opType == Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY)
        ret = PBSerializer<Srod::PipeVideo::VideoRecordList>::SerializeToArray(outRecords, p_pOutParam, p_outLength);
    return ret;
}

SROD_C_API int SROD_PV_ImageOperation(int p_opType, void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::Image inImage;
    Srod::PipeVideo::ImageList outImages;
    if (p_opType != Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY)
    {
        ret = PBSerializer<Srod::PipeVideo::Image>::ParseFromArray(inImage, p_pInParam, p_inLength);
        if (ret != Srod::Error::SROD_ERR_SUCCESS)
            return ret;
    }

    ret = PipeVideo::Instance()->ImageOperation(p_opType, inImage, outImages);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    if (p_opType == Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY)
        ret = PBSerializer<Srod::PipeVideo::ImageList>::SerializeToArray(outImages, p_pOutParam, p_outLength);
    return ret;
}

SROD_C_API int SROD_PV_BugOperation(int p_opType, void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::Bug inBug;
    Srod::PipeVideo::BugList outBugs;
    if (p_opType != Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY)
    {
        ret = PBSerializer<Srod::PipeVideo::Bug>::ParseFromArray(inBug, p_pInParam, p_inLength);
        if (ret != Srod::Error::SROD_ERR_SUCCESS)
            return ret;
    }

    ret = PipeVideo::Instance()->BugOperation(p_opType, inBug, outBugs);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    if (p_opType == Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY)
        ret = PBSerializer<Srod::PipeVideo::BugList>::SerializeToArray(outBugs, p_pOutParam, p_outLength);
    return ret;
}

SROD_C_API int SROD_PV_InitPlayback(unsigned long p_wndId, lpPipeVideoCallback p_lpCallback, void* p_pUser)
{
    return PipeVideo::Instance()->InitPlayback(p_wndId, p_lpCallback, p_pUser);
}

SROD_C_API void SROD_PV_UninitPlayback()
{
    PipeVideo::Instance()->UninitPlayback();
}

SROD_C_API int SROD_PV_StartPlayback(void* p_pInParam, int p_inLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::VideoRecord record;
    ret = PBSerializer<Srod::PipeVideo::VideoRecord>::ParseFromArray(record, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    ret = PipeVideo::Instance()->StartPlayback(record);
    return ret;
}

SROD_C_API int SROD_PV_StopPlayback()
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    ret = PipeVideo::Instance()->StopPlayback();
    return ret;
}

SROD_C_API int SROD_PV_PlaybackSnapshot(const char* p_fileName, void* p_pOutParam, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::Image image;
    ret = PipeVideo::Instance()->PlaybackSnapshot(p_fileName, image);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    ret = PBSerializer<Srod::PipeVideo::Image>::SerializeToArray(image, p_pOutParam, p_outLength);
    return ret;
}

SROD_C_API int SROD_PV_PlaybackCtrl(void* p_pInParam, int p_inLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::Playback::PlaybackCtrlParam ctrl;
    ret = PBSerializer<Srod::Playback::PlaybackCtrlParam>::ParseFromArray(ctrl, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    ret = PipeVideo::Instance()->PlaybackCtrl(ctrl);
    return ret;
}

SROD_C_API int SROD_PV_OpenDevice(int p_type)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    ret = PipeVideo::Instance()->OpenDevice(p_type);
    return ret;
}

SROD_C_API int SROD_PV_CloseDevice()
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    ret = PipeVideo::Instance()->CloseDevice();
    return ret;
}

SROD_C_API void SROD_PV_GetDeviceAttribute(int p_type)
{
    PipeVideo::Instance()->GetDeviceAttribute(p_type);
}

SROD_C_API int SROD_PV_CableCarCtrl(void* p_pInParam, int p_inLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::Device::CableCarCtrlParam param;
    ret = PBSerializer<Srod::Device::CableCarCtrlParam>::ParseFromArray(param, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    ret = PipeVideo::Instance()->CableCarCtrl(param);
    return ret;
}

SROD_C_API int SROD_PV_CableCarAttribute(void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::Device::CableCarAttributeParam inParam;
    ret = PBSerializer<Srod::Device::CableCarAttributeParam>::ParseFromArray(inParam, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    Srod::Device::CableCarAttribute attribute;
    ret = PipeVideo::Instance()->CableCarAttribute(inParam, attribute);
    /*if (inParam.op() == Srod::Device::OPERATION_TYPE::OP_GET)
        ret = PBSerializer<Srod::Device::CableCarAttribute>::SerializeToArray(attribute, p_pOutParam, p_outLength);*/

    return ret;
}

SROD_C_API int SROD_PV_CarCtrl(void* p_pInParam, int p_inLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::Device::CarCtrlParam param;
    ret = PBSerializer<Srod::Device::CarCtrlParam>::ParseFromArray(param, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    ret = PipeVideo::Instance()->CarCtrl(param);
    return ret;
}

SROD_C_API int SROD_PV_CarAttribute(void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::Device::CarAttributeParam inParam;
    ret = PBSerializer<Srod::Device::CarAttributeParam>::ParseFromArray(inParam, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    Srod::Device::CarAttribute attribute;
    ret = PipeVideo::Instance()->CarAttribute(inParam, attribute);
    //if (inParam.op() == Srod::Device::OPERATION_TYPE::OP_GET)
    //    ret = PBSerializer<Srod::Device::CarAttribute>::SerializeToArray(attribute, p_pOutParam, p_outLength);

    return ret;
}

SROD_C_API int SROD_PV_PtzCtrl(void* p_pInParam, int p_inLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::Device::PtzCtrlParam param;
    ret = PBSerializer<Srod::Device::PtzCtrlParam>::ParseFromArray(param, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    ret = PipeVideo::Instance()->PtzCtrl(param);
    return ret;
}

SROD_C_API int SROD_PV_PtzAttribute(void* p_pInParam, int p_inLength, void* p_pOutParam, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::Device::PtzAttributeParam inParam;
    ret = PBSerializer<Srod::Device::PtzAttributeParam>::ParseFromArray(inParam, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    Srod::Device::PtzAttribute attribute;
    ret = PipeVideo::Instance()->PtzAttribute(inParam, attribute);
    /*if (inParam.op() == Srod::Device::OPERATION_TYPE::OP_GET)
        ret = PBSerializer<Srod::Device::PtzAttribute>::SerializeToArray(attribute, p_pOutParam, p_outLength);*/

    return ret;
}

SROD_C_API int SROD_PV_ChangeSerial(int p_type, const char* p_cablecar, int p_cablelen, const char* p_car, int p_carlen)
{
    return PipeVideo::Instance()->ChangeSerial(p_type, p_cablecar, p_cablelen, p_car, p_carlen);
}

SROD_C_API int SROD_PV_InitJoystick(int p_type, lpJoystickCallback p_func, void* p_user, const char* p_serial, int p_baud)
{
    return PipeVideo::Instance()->JoystickInit(p_type, p_func, p_user, p_serial, p_baud);
}

SROD_C_API void SROD_PV_UnInitJoystick()
{
    PipeVideo::Instance()->JoystickUninit();
}

SROD_C_API int SROD_PV_StartJoystick()
{
    return PipeVideo::Instance()->JoystickStart();
}

SROD_C_API void SROD_PV_StopJoystick()
{
    PipeVideo::Instance()->JoystickStop();
}

SROD_C_API int SROD_PV_SetJoystick(int p_type, const char* p_serial, int p_baud)
{
    return PipeVideo::Instance()->SetSerialPort(p_type, p_serial, p_baud);
}

SROD_C_API void SROD_PV_JoystickStatus(void* p_pInParam, int p_inLength)
{
    PipeVideo::Instance()->JoystickStatus(p_pInParam, p_inLength);
}

SROD_C_API void SROD_PV_JoystickChannel(int p_channel)
{
    PipeVideo::Instance()->JoystickChannel(p_channel);
}

SROD_C_API int SROD_PV_GetJoystickChannel()
{
    return PipeVideo::Instance()->GetJoystickChannel();
}

SROD_C_API int SROD_PV_CameraCtrl(void* p_pInParam, int p_inLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::Media::CameraCtrlParam inParam;
    ret = PBSerializer<Srod::Media::CameraCtrlParam>::ParseFromArray(inParam, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    ret = PipeVideo::Instance()->CameraCtrl(inParam);
    return ret;
}

SROD_C_API int SROD_PV_StartLivePlay(int* p_handle, unsigned long p_wndId, lpPipeVideoCallback p_lpCallback, void* p_pUser)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    ret = PipeVideo::Instance()->StartLivePlay(p_handle, p_wndId, p_lpCallback, p_pUser);
    return ret;
}

SROD_C_API int SROD_PV_StopLivePlay(int p_handle)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    ret = PipeVideo::Instance()->StopLivePlay(p_handle);
    return ret;
}

SROD_C_API int SROD_PV_StartRecord(int p_handle, void* p_pOutParam, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::VideoRecord record;
    ret = PipeVideo::Instance()->StartRecord(p_handle, record);
    ret = PBSerializer<Srod::PipeVideo::VideoRecord>::SerializeToArray(record, p_pOutParam, p_outLength);
    return ret;
}

SROD_C_API int SROD_PV_PauseRecord(int p_handle, bool p_pause)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    ret = PipeVideo::Instance()->PauseRecord(p_handle, p_pause);
    return ret;
}

SROD_C_API int SROD_PV_StopRecord(int p_handle)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    ret = PipeVideo::Instance()->StopRecord(p_handle);
    return ret;
}

SROD_C_API int SROD_PV_LiveSnapshot(int p_handle, void* p_pOutParam, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    Srod::PipeVideo::Image image;
    ret = PipeVideo::Instance()->LiveSnapshot(p_handle, image);
    ret = PBSerializer<Srod::PipeVideo::Image>::SerializeToArray(image, p_pOutParam, p_outLength);
    return ret;
}

SROD_C_API int SROD_PV_InitDataService(int p_type, const char* p_db)
{
    if (p_db == nullptr)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    return PipeVideo::Instance()->InitDataService(p_type, p_db);
}

SROD_C_API int SROD_PV_InitTitleService(const char* p_titledb)
{
    if (p_titledb == nullptr)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    return PipeVideo::Instance()->InitTitleService(p_titledb);
}
void SROD_PV_UninitDataService()
{
    return PipeVideo::Instance()->UninitDataService();
}

SROD_C_API int SROD_PV_InsertBug(int p_type, void* p_pInParam, int p_inLength)
{
    Srod::PipeVideo::Bug inParam;
    int ret = PBSerializer<Srod::PipeVideo::Bug>::ParseFromArray(inParam, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    return PipeVideo::Instance()->InsertBug(p_type, inParam);
}

SROD_C_API int SROD_PV_InsertBugOther(void* p_pInParam, int p_inLength)
{
    Srod::PipeVideo::Bug inParam;
    int ret = PBSerializer<Srod::PipeVideo::Bug>::ParseFromArray(inParam, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    return PipeVideo::Instance()->InsertBugOther(inParam);
}

SROD_C_API int SROD_PV_QueryBug(int p_type, const char* p_name, void* p_pOutParam, int* p_outLength)
{
    Srod::PipeVideo::Bug inParam;
    int ret = PipeVideo::Instance()->QueryBug(p_type, p_name, inParam);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    if (inParam.SerializeToArray(p_pOutParam, *p_outLength))
    {
        *p_outLength = inParam.ByteSizeLong();
        return Srod::Error::SROD_ERR_SUCCESS;
    }
    else
    {
        *p_outLength = 0;
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    }
}

SROD_C_API int SROD_PV_QueryBugOther(const char* p_name, void* p_pOutParam, int* p_outLength)
{
    Srod::PipeVideo::Bug inParam;
    int ret = PipeVideo::Instance()->QueryBugOther( p_name, inParam);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    if (inParam.SerializeToArray(p_pOutParam, *p_outLength))
    {
        *p_outLength = inParam.ByteSizeLong();
        return Srod::Error::SROD_ERR_SUCCESS;
    }
    else
    {
        *p_outLength = 0;
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    }
}
SROD_C_API int SROD_PV_QueryDbByJpg(const char* p_name, void* p_pOutParam, int* p_outLength)
{
    Srod::PipeVideo::Bug inParam;
    int ret = PipeVideo::Instance()->QueryDbByJpg(p_name, inParam);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    if (inParam.SerializeToArray(p_pOutParam, *p_outLength))
    {
        *p_outLength = inParam.ByteSizeLong();
        return Srod::Error::SROD_ERR_SUCCESS;
    }
    else
    {
        *p_outLength = 0;
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    }
}
int SROD_PV_SortBug(int p_type, void* p_pOutParam, int* p_outLength)
{
    Srod::PipeVideo::BugList inParam;
    int ret = PipeVideo::Instance()->SortReport(p_type, inParam);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    if (inParam.SerializeToArray(p_pOutParam, *p_outLength))
    {
        *p_outLength = inParam.ByteSizeLong();
        return Srod::Error::SROD_ERR_SUCCESS;
    }
    else
    {
        *p_outLength = 0;
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    }
}

SROD_C_API int SROD_PV_UpdateBug(int p_type, void* p_pInParam, int p_inLength)
{
    Srod::PipeVideo::Bug inParam;
    int ret = PBSerializer<Srod::PipeVideo::Bug>::ParseFromArray(inParam, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    return PipeVideo::Instance()->UpdateBug(p_type, inParam);
}

SROD_C_API int SROD_PV_UpdateBugOther(void* p_pInParam, int p_inLength)
{
    Srod::PipeVideo::Bug inParam;
    int ret = PBSerializer<Srod::PipeVideo::Bug>::ParseFromArray(inParam, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    return PipeVideo::Instance()->UpdateBugOther(inParam);
}

SROD_C_API int SROD_PV_DeleteBug(int p_type, const char* p_name)
{
    if (p_name == nullptr)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    return PipeVideo::Instance()->DeleteBug(p_type, p_name);
}

SROD_C_API int SROD_PV_DeleteBugOther(const char* p_name)
{
    if (p_name == nullptr)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    return PipeVideo::Instance()->DeleteBugOther(p_name);
}
int SROD_PV_DeleteReport()
{
    return PipeVideo::Instance()->DeleteReport();
}

SROD_C_API int SROD_PV_QueryAllBugs(int p_type, const char* p_name, void* p_pOutParam, int* p_outLength)
{
    Srod::PipeVideo::BugList inParam;
    int ret = PipeVideo::Instance()->QueryAllBugs(p_type, p_name, inParam);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    if (inParam.SerializeToArray(p_pOutParam, *p_outLength))
    {
        *p_outLength = inParam.ByteSizeLong();
        return Srod::Error::SROD_ERR_SUCCESS;
    }
    else
    {
        *p_outLength = 0;
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    }
}

SROD_C_API int SROD_PV_InsertTitle(const char* p_db, void* p_pInParam, int p_inLength)
{
    Srod::PipeVideo::Title inParam;
    int ret = PBSerializer<Srod::PipeVideo::Title>::ParseFromArray(inParam, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    return PipeVideo::Instance()->InsertTask(p_db, inParam);
}

SROD_C_API int SROD_PV_InsertMovie(void* p_pInParam, int p_inLength)
{
    Srod::PipeVideo::Title inParam;
    int ret = PBSerializer<Srod::PipeVideo::Title>::ParseFromArray(inParam, p_pInParam, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    return PipeVideo::Instance()->InsertMovie(inParam);
}

SROD_C_API int SROD_PV_DeleteMovie(const char* p_name)
{
    if (p_name == nullptr)
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    return PipeVideo::Instance()->DeleteMovie(p_name);
}
int SROD_PV_UpdateTitle(double pipeLength)
{
    return PipeVideo::Instance()->UpdateTitle(pipeLength);
}

SROD_C_API int SROD_PV_InsertReport(const char* p_db, const char* imagepath)
{
    return PipeVideo::Instance()->InsertReport(p_db, imagepath);
}

SROD_C_API int SROD_PV_InsertSurPos(const char* p_db, double meter, double height, int time)
{
    return PipeVideo::Instance()->InsertSurPos(p_db, meter, height, time);
}

SROD_C_API int SROD_PV_QueryAllSurPos(void* p_pOutParam, int* p_outLength)
{

    Srod::PipeVideo::SlopeList inParam;
    int ret = PipeVideo::Instance()->QueryAllSurPos(inParam);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    if (inParam.SerializeToArray(p_pOutParam, *p_outLength))
    {
        *p_outLength = inParam.ByteSizeLong();
        return Srod::Error::SROD_ERR_SUCCESS;
    }
    else
    {
        *p_outLength = 0;
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    }
}

SROD_C_API int SROD_PV_QueryTitle(void* p_pOutParam, int* p_outLength)
{
    Srod::PipeVideo::Title inParam;
    int ret = PipeVideo::Instance()->QueryTask(inParam);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    if (inParam.SerializeToArray(p_pOutParam, *p_outLength))
    {
        *p_outLength = inParam.ByteSizeLong();
        return Srod::Error::SROD_ERR_SUCCESS;
    }
    else
    {
        *p_outLength = 0;
        return Srod::Error::SROD_ERR_INVALID_PARAM;
    }
}

SROD_C_API int SROD_PV_SetDeviceCallback(int p_type, lpDeviceConnectCallback p_lpCallback, void* p_pUser)
{
    return PipeVideo::Instance()->SetDeviceCallback(p_type, p_lpCallback, p_pUser);
}

SROD_C_API void SROD_PV_GetPowerStatus(void* p_pOutParam, int* p_outLength)
{
    PipeVideo::Instance()->GetSystemPower(p_pOutParam, p_outLength);
}

SROD_C_API int SROD_PV_InitWincanVX(lpWincanVXCallback p_func, void* p_user, const char* p_serial, int p_baud)
{
    return PipeVideo::Instance()->InitWincanVX(p_func, p_user, p_serial, p_baud);
}

SROD_C_API void SROD_PV_UnInitWincanVX()
{
    PipeVideo::Instance()->UninitWincanVX();
}

SROD_C_API void SROD_PV_WincanVXStatus(void* p_buf, int p_len)
{
    PipeVideo::Instance()->SendWincanStatus(p_buf, p_len);
}

SROD_C_API int SROD_PV_UsbPtzCtrl(int p_type, std::string cmd, int p_len)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    ret = PipeVideo::Instance()->UsbCameraCtrl(p_type, cmd, p_len);
    return ret;
}
