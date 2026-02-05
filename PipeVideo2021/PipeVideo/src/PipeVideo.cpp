#include "PipeVideo.h"
#include "Hardware.h"
#include "SrodPipeVideoDefine.pb.h"
#include "SrodLicenseDefine.pb.h"
#include "HandleManager.h"
#include "MediaFileNameRule.h"
#include "OSHelper.h"
#include "StringHelper.h"


PipeVideo* PipeVideo::m_instance = nullptr;


const string KEY_CABLE_CAR_SN = "cable_car_sn";
const string KEY_CAR_SN = "car_sn";

int CALLBACK LicenseCallbackInPipeVideo(
    void* pUser,
    int type,
    int error,
    void* pInParam,
    int inLength,
    void* pOutParam,
    int* outLength
)
{
    PipeVideo* pPV = (PipeVideo*)pUser;
    pPV->OnLicenseCB(type, error, pInParam, inLength);
    return 0;
}

int CALLBACK DeviceCallbackInPipeVideo(
    void* pUser,
    int type,
    int error,
    void* pInParam,
    int inLength,
    void* pOutParam,
    int* outLength
)
{
    PipeVideo* pPV = (PipeVideo*)pUser;
    pPV->OnDeviceCB(type, error, pInParam, inLength);
    return 0;
}


PipeVideo::PipeVideo()
{
    m_pCallback = nullptr;
    m_pUser = nullptr;
    m_dataService = nullptr;
    m_recordPlayer = nullptr;
}

PipeVideo::~PipeVideo()
{

}

PipeVideo* PipeVideo::Instance()
{
    if (m_instance == nullptr)
        m_instance = new PipeVideo();
    return m_instance;
}

PipeVideo* PipeVideo::GetInstance()
{
    return m_instance;
}

void PipeVideo::ClearPV()
{
    if (m_instance != nullptr)
        delete m_instance;
    m_instance = nullptr;
}

void PipeVideo::ClosePV()
{
    if (m_instance == nullptr)
        return;

    if (m_dataService != nullptr)
    {
        m_dataService->CloseDB();
        delete m_dataService;
        m_dataService = nullptr;
    }
}

bool PipeVideo::LoadConfig(Srod::PipeVideo::PVConfig& config)
{
    return m_configSrv.LoadConfig(config);
}

bool PipeVideo::SaveConfig(Srod::PipeVideo::PVConfig& config)
{
    return m_configSrv.SaveConfig(config);
}

bool PipeVideo::SaveCalib(int index, Srod::Device::CalibratingParam & param)
{
    return m_configSrv.UpdateCalib(index, param);
}

bool PipeVideo::GetCalib(int index, void* p_pConfig, int p_length)
{
    return m_configSrv.GetCalib(index, p_pConfig, p_length);
}

void PipeVideo::StartService(lpPipeVideoCallback pCallback, void* pUser)
{
    m_pCallback = pCallback;
    m_pUser = pUser;

    Srod::PipeVideo::PVConfig config;
    m_configSrv.LoadConfig(config);

    Srod::PipeVideo::Title title;
    m_titleSrv.GetTitle(config.current_title_id(), title);
    m_titleSrv.SetCurrentTitle(title);

    PrepareAnonymousUser();

    Srod::License::LicenseCustomData data;
    GenLicenseCustomDataFromDevice(data);

    m_licenseSrv.StartService(data, LicenseCallbackInPipeVideo, this);
}

void PipeVideo::StopService()
{
    m_licenseSrv.StopService();
}

int PipeVideo::InitWincanVX(lpWincanVXCallback p_func, void* p_user, const char* p_serial, int p_baud)
{
    return m_wincanObj.InitWincanVX(p_func, p_user, p_serial, p_baud);
}

void PipeVideo::UninitWincanVX()
{
    m_wincanObj.UninitWincanVX();
}

void PipeVideo::SendWincanStatus(void* p_buf, int p_len)
{
    m_wincanObj.WincanVXStatus(p_buf, p_len);
}

void PipeVideo::PrepareAnonymousUser()
{
    string cpuId = Hardware::GetCpuId();

    Srod::PipeVideo::User user;
    bool ok = m_userSrv.GetAnonymousUser(user);
    if (!ok)
        ok = m_userSrv.CreateAnonymousUser(cpuId);
}

void PipeVideo::PrepareDeviceInfo(Srod::Device::DeviceInfo& deviceInfo)
{
    Srod::PipeVideo::PVConfig config;
    m_configSrv.LoadConfig(config);

    deviceInfo.set_device_type(config.device_type());
    deviceInfo.set_cable_car_ip(config.cable_car_ip());
    deviceInfo.set_cable_car_port(config.cable_car_port());
    deviceInfo.set_car_ip(config.car_ip());
    deviceInfo.set_car_port(config.car_port());
    deviceInfo.set_ptz_ip(config.ptz_ip());
    deviceInfo.set_ptz_port(config.ptz_port());
    deviceInfo.set_front_camera_ip(config.front_camera_ip());
    deviceInfo.set_front_camera_port(config.front_camera_port());
    deviceInfo.set_front_camera_username(config.front_camera_username());
    deviceInfo.set_front_camera_password(config.front_camera_password());
    deviceInfo.set_back_camera_ip(config.back_camera_ip());
    deviceInfo.set_back_camera_port(config.back_camera_port());
    deviceInfo.set_back_camera_username(config.back_camera_username());
    deviceInfo.set_back_camera_password(config.back_camera_password());
    deviceInfo.set_cable_car_com(config.cable_car_com());
    deviceInfo.set_cable_car_baudrate(config.cable_car_baudrate());
    deviceInfo.set_car_com(config.car_com());
    deviceInfo.set_car_baudrate(config.car_baudrate());
    deviceInfo.set_joystick_com(config.joystick_com());
    deviceInfo.set_joystick_baudrate(config.joystick_baudrate());
    deviceInfo.set_ptz_type(config.ptz_type());
}

int PipeVideo::GenLicenseCustomDataFromDevice(Srod::License::LicenseCustomData& data)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;

    Srod::Device::CableCarAttribute cableCarAttr;
    ret = m_deviceSrv.GetCableCarAttribute(cableCarAttr);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    Srod::Device::CarAttribute carAttr;
    ret = m_deviceSrv.GetCarAttribute(carAttr);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    Srod::License::KeyValue* pkv = nullptr;
    if (!cableCarAttr.product_id().empty())
    {
        pkv = data.add_datas();
        pkv->set_key(KEY_CABLE_CAR_SN);
        pkv->set_value(cableCarAttr.product_id());
    }
    if (!carAttr.product_id().empty())
    {
        pkv = data.add_datas();
        pkv->set_key(KEY_CAR_SN);
        pkv->set_value(carAttr.product_id());
    }

    return ret;
}

void PipeVideo::GenMediaSourceFromConfig(Srod::Media::MediaSourceInfo& mediaSource)
{
    Srod::PipeVideo::PVConfig config;
    m_configSrv.LoadConfig(config);
    int camera = m_deviceSrv.GetCurrentCamera();
    string url;
    if (config.device_type() == "Digital")
    {
        if (camera == 0)
        {
            url = "rtsp://" + config.front_camera_ip() + ":" + std::to_string(config.front_camera_port());
            mediaSource.set_url(url);
            mediaSource.set_username(config.front_camera_username());
            mediaSource.set_password(config.front_camera_password());
        }

        else
        {
            url = "rtsp://" + config.back_camera_ip() + ":" + std::to_string(config.back_camera_port());
            mediaSource.set_url(url);
            mediaSource.set_username(config.back_camera_username());
            mediaSource.set_password(config.back_camera_password());
        }
    }
    else
    {
        url = "qcap://";
        mediaSource.set_url(url);
    }
    mediaSource.set_stream_type(Srod::Media::MEDIA_STREAM_TYPE::STREAM_MAIN);
}

std::string PipeVideo::GenRecordOrImageName(bool bRecord)
{
    string file;
    MediaFileNameRule rule;
    Srod::PipeVideo::User user;
    m_userSrv.GetLoginUser(user);
    Srod::PipeVideo::PVConfig config;
    m_configSrv.LoadConfig(config);
    Srod::PipeVideo::Title title;
    m_titleSrv.GetCurrentTitle(title);
    file = bRecord ? rule.GenRecordName(user, config, title) : rule.GenImageName(user, config, title);
    string dir = file.substr(0, file.rfind('\\') + 1);
    OSHelper::CreateDir(StringHelper::UTF8ToGB(dir));
    return file;
}

int PipeVideo::Login(string userName, string password)
{
    Srod::PipeVideo::User user;
    bool ok = false;
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    if (userName.empty())
    {
        PrepareAnonymousUser();
        ok = m_userSrv.GetAnonymousUser(user);
        userName = user.username();
        password = user.password();
    }
    ret = m_userSrv.Login(userName, password);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    user.Clear();
    m_userSrv.GetLoginUser(user);
    m_titleSrv.SetUser(user.username(), user.user_type());
    m_osdSrv.SetUser(user.username(), user.user_type());
    m_recordSrv.SetUser(user.username(), user.user_type());
    Srod::PipeVideo::PVConfig config;
    m_configSrv.LoadConfig(config);
    m_recordSrv.SetDataDir(config.data_dir());
    Srod::PipeVideo::UserList users;
    m_userSrv.UserOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_QUERY, user, users);
    for (int i = 0; i < users.users_size(); i++)
        m_recordSrv.AddUserFilter(users.mutable_users(i)->username());

    return ret;
}

int PipeVideo::Logout()
{
    m_userSrv.Logout();
    return 0;
}

int PipeVideo::UserOperation(int opType, Srod::PipeVideo::User& inUser, Srod::PipeVideo::UserList& outUsers)
{
    int ret = m_userSrv.UserOperation(opType, inUser, outUsers);
    return ret;
}

bool PipeVideo::GetCurrentUser(Srod::PipeVideo::User& user)
{
    return m_userSrv.GetLoginUser(user);
}

int PipeVideo::GenerateMachineCode(char* szMachineCode, int* length)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;

    Srod::License::LicenseCustomData data;
    ret = GenLicenseCustomDataFromDevice(data);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    return m_licenseSrv.GenerateMachineCode(data, szMachineCode, length);
}

int PipeVideo::Register(char* szRegisterCode, void* licenseInfo, int* length)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;

    Srod::License::LicenseCustomData data;
    ret = GenLicenseCustomDataFromDevice(data);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    return m_licenseSrv.Register(data, szRegisterCode, licenseInfo, length);
}

int PipeVideo::OnLicenseCB(int type, int error, void* pInParam, int inLength)
{
    switch (type)
    {
    case Srod::CallBackType::CB_LICENSE_INFO:
        break;
    default:
        break;
    }

    if (m_pCallback)
        m_pCallback(m_pUser, -1, type, error, pInParam, inLength, nullptr, nullptr);

    return 0;
}

int PipeVideo::TitleOperation(int opType, Srod::PipeVideo::Title& inObj, Srod::PipeVideo::TitleList& outObjs)
{
    bool bRecording = m_mediaPlayer.IsRecording();
    Srod::PipeVideo::Title curTitle;
    m_titleSrv.GetCurrentTitle(curTitle);
    if (opType == Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_DELETE
            || opType == Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_UPDATE)
    {
        if (bRecording && inObj.id() == curTitle.id())
            return Srod::Error::SROD_ERR_IN_USE;
    }

    int ret = m_titleSrv.TitleOperation(opType, inObj, outObjs);
    return ret;
}

int PipeVideo::SetCurrentTitle(Srod::PipeVideo::Title& title)
{
    bool bRecording = m_mediaPlayer.IsRecording();
    if (bRecording)
        return Srod::Error::SROD_ERR_IN_USE;

    bool ok = m_titleSrv.SetCurrentTitle(title);

    Srod::PipeVideo::PVConfig config;
    m_configSrv.LoadConfig(config);
    config.set_current_title_id(title.id());
    //是在这里保存还是在上层应用显式调用保存？在这里保存会造成与上层应用缓存的配置不一致。
    //m_configSrv.SaveConfig(config);

    return Srod::Error::SROD_ERR_SUCCESS;
}

bool PipeVideo::GetCurrentTitle(Srod::PipeVideo::Title& title)
{
    return m_titleSrv.GetCurrentTitle(title);
}

int PipeVideo::VideoOsdOperation(int opType, Srod::PipeVideo::VideoOSD& inObj, Srod::PipeVideo::VideoOSDList& outObjs)
{
    int ret = m_osdSrv.VideoOsdOperation(opType, inObj, outObjs);
    return ret;
}

int PipeVideo::VideoRecordOperation(int opType, Srod::PipeVideo::VideoRecord& inObj, Srod::PipeVideo::VideoRecordList& outObjs)
{
    int ret = m_recordSrv.VideoRecordOperation(opType, inObj, outObjs);
    return ret;
}

int PipeVideo::ImageOperation(int opType, Srod::PipeVideo::Image& inObj, Srod::PipeVideo::ImageList& outObjs)
{
    int ret = m_recordSrv.ImageOperation(opType, inObj, outObjs);
    return ret;
}

int PipeVideo::BugOperation(int opType, Srod::PipeVideo::Bug& inObj, Srod::PipeVideo::BugList& outObjs)
{
    int ret = m_recordSrv.BugOperation(opType, inObj, outObjs);
    return ret;
}

int PipeVideo::InitPlayback(unsigned long wndId, lpPipeVideoCallback lpCallback, void* pUser)
{
    m_recordPlayer = new RecordPlayer();
    return m_recordPlayer->InitPlayback(wndId, lpCallback, pUser);
}

void PipeVideo::UninitPlayback()
{
    if (m_recordPlayer == nullptr)
        return;
    m_recordPlayer->UninitPlayback();
}

int PipeVideo::StartPlayback(Srod::PipeVideo::VideoRecord record)
{
    if (m_recordPlayer == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    int ret = m_recordPlayer->StartPlayback(record);
    return ret;
}

int PipeVideo::StopPlayback()
{
    if (m_recordPlayer == nullptr)
        return Srod::Error::SROD_ERR_NOT_FOUND;
    int ret = m_recordPlayer->StopPlayback();
    return ret;
}

int PipeVideo::PlaybackSnapshot(const char* fileName, Srod::PipeVideo::Image& image)
{
    if (m_recordPlayer == nullptr)
        return Srod::Error::SROD_ERR_NOT_FOUND;

    string file(fileName);
    if (fileName == nullptr || strcmp(fileName, "") == 0)
        file = GenRecordOrImageName(false);

    Srod::Playback::SnapshotInfo snap;
    int ret = m_recordPlayer->Snapshot((char*)file.c_str(), snap);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    /*
    Srod::PipeVideo::VideoRecord record;
    pPlayer->GetPlayingRecord(record);
    Srod::PipeVideo::User user;
    m_userSrv.GetLoginUser(user);
    Srod::PipeVideo::ImageList outObjs;

    long long now = std::chrono::time_point_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now()).time_since_epoch().count();
    image.set_id(to_string(now));
    image.set_username(user.username());
    image.set_file_name(file);
    image.set_video_id(record.id());
    image.set_time_in_video(snap.play_time());
    image.set_updated_ts(std::chrono::time_point_cast<std::chrono::milliseconds>(std::chrono::system_clock::now()).time_since_epoch().count());

    ret = m_recordSrv.ImageOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_CREATE, image, outObjs);
    */
    return ret;
}

int PipeVideo::PlaybackCtrl(Srod::Playback::PlaybackCtrlParam ctrl)
{
    if (m_recordPlayer == nullptr)
        return Srod::Error::SROD_ERR_NOT_FOUND;

    int ret = m_recordPlayer->PlaybackCtrl(ctrl);
    return ret;
}

int PipeVideo::OpenDevice(int p_type)
{
    Srod::Device::DeviceInfo deviceInfo;
    PrepareDeviceInfo(deviceInfo);
    int ret = m_deviceSrv.OpenDevice(deviceInfo, DeviceCallbackInPipeVideo, this, p_type);
    return ret;
}

int PipeVideo::CloseDevice()
{
    int ret = m_deviceSrv.CloseDevice();
    return ret;
}

int PipeVideo::OnDeviceCB(int type, int error, void* pInParam, int inLength)
{
    bool bModify = false;
    switch (type)
    {
    case Srod::CallBackType::CB_CABLE_CAR_CTRL:
        break;
    case Srod::CallBackType::CB_CABLE_CAR_ATTRIBUTE:
        break;
    case Srod::CallBackType::CB_CABLE_CAR_STATUS:
        bModify = true;
        break;
    case Srod::CallBackType::CB_CAR_CTRL:
        break;
    case Srod::CallBackType::CB_CAR_ATTRIBUTE:
        break;
    case Srod::CallBackType::CB_CAR_STATUS:
        bModify = true;
        break;
    case Srod::CallBackType::CB_PTZ_CTRL:
        break;
    case Srod::CallBackType::CB_PTZ_ATTRIBUTE:
        break;
    case Srod::CallBackType::CB_PTZ_STATUS:
        break;
    case 1024:
        break;

    default:
        break;
    }

    if (bModify)
    {
        int ret = Srod::Error::SROD_ERR_SUCCESS;
        Srod::License::LicenseCustomData data;
        ret = GenLicenseCustomDataFromDevice(data);
        m_licenseSrv.ModifyCustomData(data);
    }

    if (m_pCallback)
        m_pCallback(m_pUser, 0, type, error, pInParam, inLength, nullptr, nullptr);

    return 0;
}

int PipeVideo::SetDeviceCallback(int p_type, lpDeviceConnectCallback p_lpCallback, void* p_pUser)
{
    return m_deviceSrv.SetDeviceCallback(p_type, p_lpCallback, p_pUser);
}

void PipeVideo::GetDeviceAttribute(int p_type)
{
    m_deviceSrv.GetDeviceAttribute(p_type);
}

int PipeVideo::CableCarCtrl(Srod::Device::CableCarCtrlParam param)
{
    int ret = m_deviceSrv.CableCarCtrl(param);
    return ret;
}

int PipeVideo::CableCarAttribute(Srod::Device::CableCarAttributeParam& inParam, Srod::Device::CableCarAttribute& outAttribute)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    if (inParam.op() == Srod::Device::OPERATION_TYPE::OP_GET)
        ret = m_deviceSrv.SetCableCarAttribute(inParam);
    else
        ret = m_deviceSrv.SetCableCarAttribute(inParam);

    return ret;
}

int PipeVideo::CarCtrl(Srod::Device::CarCtrlParam param)
{
    int ret = m_deviceSrv.CarCtrl(param);
    if (param.type() == Srod::Device::CAR_CTRL::CAR_CTRL_CAMERA_SWITCH)
    {
        Srod::Device::DeviceInfo device;
        m_deviceSrv.GetDeviceInfo(device);
        if (device.device_type() == "Digital")
            m_mediaPlayer.ReStartPlay();
    }

    return ret;
}

int PipeVideo::CarAttribute(Srod::Device::CarAttributeParam& inParam, Srod::Device::CarAttribute& outAttribute)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    if (inParam.op() == Srod::Device::OPERATION_TYPE::OP_GET)
        ret = m_deviceSrv.SetCarAttribute(inParam);
    else
        ret = m_deviceSrv.SetCarAttribute(inParam);

    return ret;
}

int PipeVideo::PtzCtrl(Srod::Device::PtzCtrlParam param)
{
    int ret = m_deviceSrv.PtzCtrl(param);
    return ret;
}

int PipeVideo::PtzAttribute(Srod::Device::PtzAttributeParam& inParam, Srod::Device::PtzAttribute& outAttribute)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    if (inParam.op() == Srod::Device::OPERATION_TYPE::OP_GET)
        ret = m_deviceSrv.SetPtzAttribute(inParam);
    else
        ret = m_deviceSrv.SetPtzAttribute(inParam);

    return ret;
}

int PipeVideo::ChangeSerial(int p_type, const char* p_cablecar, int p_cablelen, const char* p_car, int p_carlen)
{
    return m_deviceSrv.ChangeSerial(p_type, p_cablecar, p_cablelen, p_car, p_carlen);
}

int PipeVideo::JoystickInit(int p_type, lpJoystickCallback p_func, void* p_user, const char* p_serial, int p_baud)
{
    return m_deviceSrv.JoystickInit(p_type, p_func, p_user, p_serial, p_baud);
}

void PipeVideo::JoystickUninit()
{
    m_deviceSrv.JoystickUninit();
}

int PipeVideo::JoystickStart()
{
    return m_deviceSrv.JoystickStart();
}

void PipeVideo::JoystickStop()
{
    m_deviceSrv.JoystickStop();
}

int PipeVideo::SetSerialPort(int p_type, const char* p_serial, int p_baud)
{
    return m_deviceSrv.SetSerialPort(p_type, p_serial, p_baud);
}

void PipeVideo::JoystickStatus(void* p_pInParam, int p_inLength)
{
    m_deviceSrv.JoystickStatus(p_pInParam, p_inLength);
}

void PipeVideo::JoystickChannel(int p_channel)
{
    m_deviceSrv.JoystickChannel(p_channel);
}

int PipeVideo::GetJoystickChannel()
{
    return m_deviceSrv.GetJoystickChannel();
}

int PipeVideo::CameraCtrl(Srod::Media::CameraCtrlParam& param)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;
    ret = m_mediaPlayer.CameraCtrl(param);

    return ret;
}

int PipeVideo::StartLivePlay(int* handle, unsigned long wndId, lpPipeVideoCallback lpCallback, void* pUser)
{
    MediaPlayer* pPlayer = new MediaPlayer();
    *handle = HandleManager::Instance()->GenIdleHandle(pPlayer);

    Srod::Media::MediaSourceInfo mediaSource;
    GenMediaSourceFromConfig(mediaSource);
    int ret = pPlayer->StartPlay(*handle, mediaSource, wndId, lpCallback, pUser);
    return ret;
}

int PipeVideo::StopLivePlay(int handle)
{
    MediaPlayer* pPlayer = (MediaPlayer*)HandleManager::Instance()->GetValue(handle);
    if (pPlayer == nullptr)
        return Srod::Error::SROD_ERR_NOT_FOUND;

    int ret = pPlayer->StopPlay();
    HandleManager::Instance()->RemoveValue(handle);
    delete pPlayer;
    return ret;
}

int PipeVideo::StartRecord(int handle, Srod::PipeVideo::VideoRecord& record)
{
    MediaPlayer* pPlayer = (MediaPlayer*)HandleManager::Instance()->GetValue(handle);
    if (pPlayer == nullptr)
        return Srod::Error::SROD_ERR_NOT_FOUND;

    return pPlayer->StartRecord(record);

    /*string file = GenRecordOrImageName(true);
    Srod::PipeVideo::User user;
    m_userSrv.GetLoginUser(user);
    long long now = std::chrono::time_point_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now()).time_since_epoch().count();

    record.set_id(to_string(now));
    record.set_username(user.username());
    record.set_file_name(file);
    record.set_updated_ts(std::chrono::time_point_cast<std::chrono::milliseconds>(std::chrono::system_clock::now()).time_since_epoch().count());

    Srod::PipeVideo::VideoRecordList outObjs;
    m_recordSrv.VideoRecordOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_CREATE, record, outObjs);

    return ret;*/
}

int PipeVideo::PauseRecord(int handle, bool pause)
{
    MediaPlayer* pPlayer = (MediaPlayer*)HandleManager::Instance()->GetValue(handle);
    if (pPlayer == nullptr)
        return Srod::Error::SROD_ERR_NOT_FOUND;

    int ret = pPlayer->PauseRecord(pause);
    return ret;
}

int PipeVideo::StopRecord(int handle)
{
    MediaPlayer* pPlayer = (MediaPlayer*)HandleManager::Instance()->GetValue(handle);
    if (pPlayer == nullptr)
        return Srod::Error::SROD_ERR_NOT_FOUND;

    int ret = pPlayer->StopRecord();
    return ret;
}

int PipeVideo::LiveSnapshot(int handle, Srod::PipeVideo::Image& image)
{
    MediaPlayer* pPlayer = (MediaPlayer*)HandleManager::Instance()->GetValue(handle);
    if (pPlayer == nullptr)
        return Srod::Error::SROD_ERR_NOT_FOUND;

    string file = GenRecordOrImageName(false);
    Srod::PipeVideo::User user;
    m_userSrv.GetLoginUser(user);

    int recordTime = 0;
    int ret = pPlayer->Snapshot((char*)file.c_str(), recordTime);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;

    if (!pPlayer->IsRecording())
        return ret;
    /*
    Srod::PipeVideo::VideoRecord record;
    pPlayer->GetRecordingRecord(record);

    long long now = std::chrono::time_point_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now()).time_since_epoch().count();
    image.set_id(to_string(now));
    image.set_username(user.username());
    image.set_file_name(file);
    image.set_video_id(record.id());
    image.set_time_in_video(recordTime);
    image.set_updated_ts(std::chrono::time_point_cast<std::chrono::milliseconds>(std::chrono::system_clock::now()).time_since_epoch().count());
    Srod::PipeVideo::ImageList outObjs;
    ret = m_recordSrv.ImageOperation(Srod::PipeVideo::RESOURCE_OPERATION_TYPE::RESOURCE_OP_CREATE, image, outObjs);
    */
    return ret;
}

int PipeVideo::InitDataService(int p_type, const char* p_db)
{
    if (m_dataService == nullptr)
        m_dataService = new DataService();
    return m_dataService->OpenDB(p_type, p_db);
}

int PipeVideo::InitTitleService(const char* p_titledb)
{
    if (m_dataService == nullptr)
        m_dataService = new DataService();
    return m_dataService->OpenTitleDB(p_titledb);
}

void PipeVideo::UninitDataService()
{
    if (m_dataService == nullptr)
        return;
    m_dataService->CloseDB();
    delete m_dataService;
    m_dataService = nullptr;
}

int PipeVideo::InsertBug(int p_type, const Srod::PipeVideo::Bug p_bug)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    int ret = 0;
    if (p_type == 1)
        ret = m_dataService->InsertBug(p_bug);
    else if (p_type == 2)
        ret = m_dataService->InsertBug_en(p_bug);
    return ret;
}

int PipeVideo::QueryBug(int p_type, const char* p_name, Srod::PipeVideo::Bug &p_bug)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    int ret = 0;
    if (p_type == 1)
        ret = m_dataService->QueryBug(p_name, p_bug);
    else if (p_type == 2)
        ret = m_dataService->QueryBug_en(p_name, p_bug);
    return ret;
}

int PipeVideo::UpdateBug(int p_type, const Srod::PipeVideo::Bug p_bug)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    int ret = 0;
    if (p_type == 1)
        ret = m_dataService->UpdateBug(p_bug);
    else if (p_type == 2)
        ret = m_dataService->UpdateBug_en(p_bug);
    return ret;
}

int PipeVideo::DeleteBug(int p_type, const char* p_name)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    return m_dataService->DeleteBug(p_type, p_name);
}

int PipeVideo::QueryAllBugs(int p_type, const char* p_name, Srod::PipeVideo::BugList & p_bugs)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    int ret = 0;
    if (p_type == 1)
        ret = m_dataService->QueryAllBugs(p_name, p_bugs);
    else if (p_type == 2)
        ret = m_dataService->QueryAllBugs_en(p_name, p_bugs);
    return ret;
}

int PipeVideo::InsertTask(const char* p_db, const Srod::PipeVideo::Title & p_title)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    return m_dataService->InsertTitle(p_db, p_title);
}

int PipeVideo::QueryTask(Srod::PipeVideo::Title & p_title)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    return m_dataService->QueryTitle(p_title);
}

int PipeVideo::InsertReport(const char* p_db, const char* imagepath)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    return m_dataService->InsertReport(p_db, imagepath);
}

int PipeVideo::DeleteReport()
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    return m_dataService->DeleteReport();
}

int PipeVideo::InsertSurPos(const char* p_db, double meter, double height, int time)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    return m_dataService->InsertSurPos(p_db, meter, height, time);
}

int PipeVideo::QueryAllSurPos(Srod::PipeVideo::SlopeList & slopelist)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    return m_dataService->QueryAllSurPos(slopelist);
}

int PipeVideo::UpdateTitle(double pipeLength)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    return m_dataService->UpdateTitle(pipeLength);
}

int PipeVideo::SortReport(int p_type, Srod::PipeVideo::BugList & p_bugs)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    return m_dataService->OrderByAsc(p_bugs);
}

void PipeVideo::GetSystemPower(void* p_outParam, int* p_outLen)
{
    m_systemService.GetSystemPower(p_outParam, p_outLen);
}

int PipeVideo::UsbCameraCtrl(int p_type, std::string cmd, int p_len)
{
    int ret = m_deviceSrv.UsbCameraCtrl(p_type, cmd, p_len);
    return ret;
}

int PipeVideo::InsertMovie(const Srod::PipeVideo::Title & p_title)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    m_dataService->InsertMovie(p_title);
    m_dataService->InsertMovieTest(p_title);
    return 0;
}

int PipeVideo::InsertBugOther(const Srod::PipeVideo::Bug p_bug)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    int ret = 0;
    ret = m_dataService->InsertBugToCr(p_bug);
    return ret;
}

int PipeVideo::QueryBugOther(const char* p_name, Srod::PipeVideo::Bug & p_bug)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    int ret = 0;
    ret = m_dataService->QueryBugToCr(p_name, p_bug);
    return ret;
}

int PipeVideo::UpdateBugOther(const Srod::PipeVideo::Bug p_bug)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    int ret = 0;
    ret = m_dataService->UpdateBugToCr(p_bug);
    return ret;
}

int PipeVideo::QueryDbByJpg(const char* p_name, Srod::PipeVideo::Bug & p_bug)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    int ret = 0;
    ret = m_dataService->QueryDbByJpg(p_name, p_bug);
    return ret;
}

int PipeVideo::DeleteBugOther(const char* p_name)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    return m_dataService->DeleteBugToCr(p_name);
}

int PipeVideo::DeleteMovie(const char* p_name)
{
    if (m_dataService == nullptr)
        return Srod::Error::SROD_ERR_NOT_READY;
    m_dataService->DeleteMovie(p_name);
    m_dataService->DeleteMovieTest(p_name);
    return 0;
}

