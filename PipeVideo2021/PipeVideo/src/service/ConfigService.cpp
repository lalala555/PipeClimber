#include "ConfigService.h"
#include "JsonFile.h"
#include <direct.h>
#include "windows.h"
#include "PBSerializer.h"

using namespace std;

ConfigService::ConfigService()
{
    m_strFile = "PVConfig.json";
    m_strCalibrationFile = "CarAngle.json";
    m_Calibration = new Srod::Device::AllCalibrationParam;
    m_bLoaded = false;
}

bool ConfigService::LoadConfig(Srod::PipeVideo::PVConfig& config)
{
    if (m_bLoaded)
    {
        config = m_config;
        return true;
    }
    m_bLoaded = JsonFile::Read(m_strFile, &m_config);
    if (!m_bLoaded)
    {
        FillDefaultValue();
        SaveConfig(m_config);
        m_bLoaded = true;
    }

    bool angleLoaded = JsonFile::Read(m_strCalibrationFile, m_Calibration);
    if (!angleLoaded)
    {
        FillDefaultValueCalib();
        SaveCalib();
    }

    config = m_config;
    return m_bLoaded;
}

bool ConfigService::SaveConfig(Srod::PipeVideo::PVConfig& config)
{
    m_config = config;
    bool ok = JsonFile::Write(m_strFile, &m_config);
    return ok;
}

bool ConfigService::SaveCalib()
{
    bool ok = JsonFile::Write(m_strCalibrationFile, m_Calibration);
    return ok;
}

bool ConfigService::UpdateCalib(int index, Srod::Device::CalibratingParam &param)
{
    auto oneCalib = m_Calibration->mutable_params();
    (*oneCalib)[index] = param;
    bool ok = JsonFile::Write(m_strCalibrationFile, m_Calibration);
    return ok;
}

bool ConfigService::GetCalib(int index, void* p_pConfig, int p_length)
{
    bool angleLoaded = JsonFile::Read(m_strCalibrationFile, m_Calibration);
    if (!angleLoaded)
        return angleLoaded;
    auto oneCalib = m_Calibration->mutable_params();
    Srod::Device::CalibratingParam param;
    param = (*oneCalib)[index];

    char strcfg[64] = { 0 };
    int len = p_length;
    PBSerializer<Srod::Device::CalibratingParam>::SerializeToArray(param, strcfg, &len);
    memcpy(p_pConfig, strcfg, 64);
    return true;
}

void ConfigService::FillDefaultValue()
{
    char path[1024] = { 0 };
    int len = 1024;
    _getcwd(path, len);
    std::string strPath = path;
    strPath += "\\media";
    _mkdir(strPath.c_str());
    std::string uft8 = String2UTF8(strPath);

    m_config.set_device_type("Digital");
    m_config.set_device_model("SD150");
    m_config.set_cable_car_ip("192.168.16.252");
    m_config.set_cable_car_port(8080);
    m_config.set_car_ip("192.168.16.253");
    m_config.set_car_port(8081);
    m_config.set_ptz_ip("192.168.16.253");
    m_config.set_ptz_port(8080);
    m_config.set_front_camera_ip("192.168.16.251");
    m_config.set_front_camera_port(34567);
    m_config.set_front_camera_username("admin");
    m_config.set_front_camera_password("admin123");
    m_config.set_back_camera_ip("192.168.16.250");
    m_config.set_back_camera_port(34567);
    m_config.set_back_camera_username("admin");
    m_config.set_back_camera_password("admin123");
    m_config.set_cable_car_com("COM6");
    m_config.set_cable_car_baudrate(115200);
    m_config.set_car_com("COM5");
    m_config.set_car_baudrate(9600);
    m_config.set_joystick_com("COM8");
    m_config.set_joystick_baudrate(9600);
    m_config.set_data_dir(uft8);
    m_config.set_language("zh_CN");
    m_config.set_meter_unit("meter");
    m_config.set_speed_unit("second");
    m_config.set_wheel_diameter(230);
    m_config.set_inspect_standard("STANDARD CODE");
    m_config.set_video_format("MP4");
    m_config.set_current_title_id("");
    m_config.set_cloud_server("");
    m_config.set_syn_with_cloud(false);
    m_config.set_cloud_sync_interval(300);
    m_config.set_remember_password(true);
    m_config.set_record_title(true);
    m_config.set_theme(Srod::PipeVideo::THEME_LIGHT);
    m_config.set_image_format("jpg");
    m_config.set_name_rule(0x01);
    m_config.set_joystick_type(3);
    m_config.set_wincan_port("COM7");
    m_config.set_wincan_baudrate(9600);
    m_config.set_osd_index(0);
    m_config.set_code("");
    m_config.set_end_time("");
    m_config.set_system_time("");
    m_config.set_ptz_type("SD1090F");
    m_config.set_joyhandle("rbComboBox=辅光+&rtComboBox=辅光-&lbComboBox=主光+/后光+&ltComboBox=主光-/后光-&leftStickComboBox=机头操控&rightStickComboBox=小车操控&leftStickCenterComboBox=自动/手动 聚焦&rightStickCenterComboBox=联动/分离&guideUpComboBox=变焦-大&guideLeftComboBox=聚焦-近&guideDownComboBox=变焦-小&guideRightComboBox=聚焦-远&backComboBox=复位回中&startComboBox=前/后视 切换&yComboBox=小车平台-升&xComboBox=收线&aComboBox=小车平台-降&bComboBox=放线&vidLineEdit=413C&pidLineEdit=2113");
}

void ConfigService::FillDefaultValueCalib()
{
    //Srod::Device::AllCalibrationParam* Calibration = new Srod::Device::AllCalibrationParam;
    auto oneCalib = m_Calibration->mutable_params();
    Srod::Device::CalibratingParam param;
    param.set_measure_low(0);
    param.set_measure_high(0);
    param.set_calibrating_low(0);
    param.set_calibrating_high(0);
    param.set_alarm_low(0);
    param.set_alarm_high(0);
    param.set_limit_low(0);
    param.set_limit_high(0);
    for (int i = 1; i < 8; i++)
        (*oneCalib)[i] = param;
}

std::string ConfigService::String2UTF8(const std::string & str)
{
    int nwLen = ::MultiByteToWideChar(CP_ACP, 0, str.c_str(), -1, NULL, 0);

    wchar_t* pwBuf = new wchar_t[nwLen + 1];
    ZeroMemory(pwBuf, nwLen * 2 + 2);

    ::MultiByteToWideChar(CP_ACP, 0, str.c_str(), str.length(), pwBuf, nwLen);

    int nLen = ::WideCharToMultiByte(CP_UTF8, 0, pwBuf, -1, NULL, NULL, NULL, NULL);

    char* pBuf = new char[nLen + 1];
    ZeroMemory(pBuf, nLen + 1);

    ::WideCharToMultiByte(CP_UTF8, 0, pwBuf, nwLen, pBuf, nLen, NULL, NULL);

    std::string retStr(pBuf);

    delete[]pwBuf;
    delete[]pBuf;

    pwBuf = NULL;
    pBuf = NULL;

    return retStr;
}