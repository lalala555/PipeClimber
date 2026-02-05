#pragma once
#include "SrodPipeVideoDefine.pb.h"
#include "SrodDeviceDefine.pb.h"
#include <string>

using namespace std;

class ConfigService
{
public:
    ConfigService();
    bool LoadConfig(Srod::PipeVideo::PVConfig& config);
    bool SaveConfig(Srod::PipeVideo::PVConfig& config);
    bool SaveCalib();
    bool UpdateCalib(int index, Srod::Device::CalibratingParam &param);
    bool GetCalib(int index, void* p_pConfig, int p_length);

private:
    void FillDefaultValue();
    void FillDefaultValueCalib();
    std::string String2UTF8(const std::string & str);

private:
    string                    m_strFile;
    Srod::PipeVideo::PVConfig m_config;

    string                    m_strCalibrationFile;
    Srod::Device::AllCalibrationParam* m_Calibration;
    bool                      m_bLoaded;
};

