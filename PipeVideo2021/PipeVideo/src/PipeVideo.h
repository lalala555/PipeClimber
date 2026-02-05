#pragma once
#include "SrodCallback.h"
#include "SrodPipeVideoDefine.pb.h"
#include "SrodPlaybackDefine.pb.h"
#include "SrodMediaDefine.pb.h"
#include "./service/ConfigService.h"
#include "service/LocalUserService.h"
#include "service/LicenseService.h"
#include "service/DeviceService.h"
#include "service/TitleService.h"
#include "service/VideoOsdService.h"
#include "service/RecordService.h"
#include "service/DataService.h"
#include "media/MediaPlayer.h"
#include "media/RecordPlayer.h"
#include "service/SystemService.h"
#include "service/WincanVXService.h"

class PipeVideo
{
public:
    PipeVideo();
    ~PipeVideo();

    static PipeVideo* Instance();
    static PipeVideo* GetInstance();
    static void ClearPV();
    void ClosePV();
    bool LoadConfig(Srod::PipeVideo::PVConfig& config);
    bool SaveConfig(Srod::PipeVideo::PVConfig& config);

    bool SaveCalib(int index, Srod::Device::CalibratingParam &param);
    bool GetCalib(int index, void* p_pConfig, int p_length);

    void StartService(lpPipeVideoCallback pCallback, void* pUser);
    void StopService();

    int Login(string userName, string password);
    int Logout();
    int UserOperation(int opType, Srod::PipeVideo::User& inUser, Srod::PipeVideo::UserList& outObjs);
    bool GetCurrentUser(Srod::PipeVideo::User& user);

    int GenerateMachineCode(char* szMachineCode, int* length);
    int Register(char* szRegisterCode, void* licenseInfo, int* length);
    int OnLicenseCB(int type, int error, void* pInParam, int inLength);

    int TitleOperation(int opType, Srod::PipeVideo::Title& inObj, Srod::PipeVideo::TitleList& outObjs);
    int SetCurrentTitle(Srod::PipeVideo::Title& title);
    bool GetCurrentTitle(Srod::PipeVideo::Title& title);

    int VideoOsdOperation(int opType, Srod::PipeVideo::VideoOSD& inObj, Srod::PipeVideo::VideoOSDList& outObjs);

    int VideoRecordOperation(int opType, Srod::PipeVideo::VideoRecord& inObj, Srod::PipeVideo::VideoRecordList& outObjs);
    int ImageOperation(int opType, Srod::PipeVideo::Image& inObj, Srod::PipeVideo::ImageList& outObjs);
    int BugOperation(int opType, Srod::PipeVideo::Bug& inObj, Srod::PipeVideo::BugList& outObjs);

    int InitPlayback(unsigned long wndId, lpPipeVideoCallback lpCallback, void* pUser);
    void UninitPlayback();
    int StartPlayback(Srod::PipeVideo::VideoRecord record);
    int StopPlayback();
    int PlaybackSnapshot(const char* fileName, Srod::PipeVideo::Image& image);
    int PlaybackCtrl(Srod::Playback::PlaybackCtrlParam ctrl);

    int OpenDevice(int p_type);
    int CloseDevice();
    int OnDeviceCB(int type, int error, void* pInParam, int inLength);
    int SetDeviceCallback(int p_type, lpDeviceConnectCallback p_lpCallback, void* p_pUser);
    void GetDeviceAttribute(int p_type);
    int CableCarCtrl(Srod::Device::CableCarCtrlParam param);
    int CableCarAttribute(Srod::Device::CableCarAttributeParam& inParam, Srod::Device::CableCarAttribute& outAttribute);
    int CarCtrl(Srod::Device::CarCtrlParam param);
    int CarAttribute(Srod::Device::CarAttributeParam& inParam, Srod::Device::CarAttribute& outAttribute);
    int PtzCtrl(Srod::Device::PtzCtrlParam param);
    int PtzAttribute(Srod::Device::PtzAttributeParam& inParam, Srod::Device::PtzAttribute& outAttribute);
    int ChangeSerial(int p_type, const char* p_cablecar, int p_cablelen, const char* p_car, int p_carlen);

    int  JoystickInit(int p_type, lpJoystickCallback p_func, void* p_user, const char* p_serial, int p_baud);
    void JoystickUninit();
    int  JoystickStart();
    void JoystickStop();
    int SetSerialPort(int p_type, const char* p_serial, int p_baud);
    void JoystickStatus(void* p_pInParam, int p_inLength);
    void JoystickChannel(int p_channel);
    int GetJoystickChannel();

    int CameraCtrl(Srod::Media::CameraCtrlParam& param);
    int StartLivePlay(int* handle, unsigned long wndId, lpPipeVideoCallback lpCallback, void* pUser);
    int StopLivePlay(int handle);
    int StartRecord(int handle, Srod::PipeVideo::VideoRecord& record);
    int PauseRecord(int handle, bool pause);
    int StopRecord(int handle);
    int LiveSnapshot(int handle, Srod::PipeVideo::Image& image);

    int InitDataService(int p_type, const char* p_db);
    int InitTitleService(const char* p_titledb);
    void UninitDataService();
    int InsertBug(int p_type, const Srod::PipeVideo::Bug p_bug);
    int QueryBug(int p_type, const char* p_name, Srod::PipeVideo::Bug &p_bug);
    int UpdateBug(int p_type, const Srod::PipeVideo::Bug p_bug);
    int DeleteBug(int p_type, const char* p_name);
    int QueryAllBugs(int p_type, const char* p_name, Srod::PipeVideo::BugList &p_bugs);
    int InsertTask(const char* p_db, const Srod::PipeVideo::Title &p_title);
    //查询任务信息
    int QueryTask(Srod::PipeVideo::Title &p_title);
    //插入报告图片
    int InsertReport(const char* p_db, const char* imagepath);
    //删除所有报告图片
    int DeleteReport();
    //插入调查点
    int InsertSurPos(const char* p_db, double meter, double height, int time);
    //查找调查点
    int QueryAllSurPos(Srod::PipeVideo::SlopeList & slopelist);
    //修改Title
    int UpdateTitle(double pipeLength);
    //排序报告按meter
    int SortReport(int p_type, Srod::PipeVideo::BugList & p_bugs);
    void GetSystemPower(void* p_outParam, int* p_outLen);
    //usb摄像头控制
    int UsbCameraCtrl(int p_type, std::string cmd, int p_len);
    //添加总表
    int InsertMovie(const Srod::PipeVideo::Title &p_title);
    //
    int InsertBugOther(const Srod::PipeVideo::Bug p_bug);

    int QueryBugOther(const char* p_name, Srod::PipeVideo::Bug &p_bug);

    int UpdateBugOther(const Srod::PipeVideo::Bug p_bug);
    int QueryDbByJpg(const char* p_name, Srod::PipeVideo::Bug & p_bug);

    int DeleteBugOther(const char* p_name);

    int DeleteMovie(const char* p_name);




    int InitWincanVX(lpWincanVXCallback p_func, void* p_user, const char* p_serial, int p_baud);
    void UninitWincanVX();
    void SendWincanStatus(void* p_buf, int p_len);

private:
    void PrepareAnonymousUser();
    void PrepareDeviceInfo(Srod::Device::DeviceInfo& deviceInfo);
    int GenLicenseCustomDataFromDevice(Srod::License::LicenseCustomData& data);
    void GenMediaSourceFromConfig(Srod::Media::MediaSourceInfo& mediaSource);
    string GenRecordOrImageName(bool bRecord);
private:
    static PipeVideo*   m_instance;
    lpPipeVideoCallback m_pCallback;
    void*               m_pUser;
    ConfigService       m_configSrv;
    LocalUserService    m_userSrv;
    LicenseService      m_licenseSrv;
    DeviceService       m_deviceSrv;
    TitleService        m_titleSrv;
    VideoOsdService     m_osdSrv;
    RecordService       m_recordSrv;
    MediaPlayer         m_mediaPlayer;
    RecordPlayer*       m_recordPlayer;
    DataService*        m_dataService;
    SystemService       m_systemService;
    WincanVXService		  m_wincanObj;
};

