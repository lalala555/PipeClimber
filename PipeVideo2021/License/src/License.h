#pragma once
#include "SrodLicenseDefine.pb.h"
#include "SrodCallback.h"
#include "MachineCode.h"
#include "RegisterCode.h"
#include "Timer.h"
#include <mutex>

class License
{
public:
    License();
    static License* Instance();
    int GenerateMachineCode(Srod::License::LicenseCustomData customData, char* szMachineCode, int* length);
    int GenerateRegisterCode(Srod::License::LicenseData licenseData, char* szMachineCode, char* szRegisterCode, int* length);
    int Start(Srod::License::LicenseCustomData customData, lpLicenseCallback lpCallback, void* pUser);
    int Stop();
    int Register(Srod::License::LicenseCustomData customData, char* szRegisterCode, void* licenseInfo, int* length);
    int ModifyCustomData(Srod::License::LicenseCustomData customData);
private:
    void FirstRun(Srod::License::LicenseCustomData& customData);
    string GetLicenseFile();
    void SaveToFile();
    void LoadFromFile();
    void GenTrialLicense(Srod::License::LicenseCustomData& customData);
    void OnTimerVerify();
private:
    static License* m_instance;
    MachineCode m_machineCode;
    RegisterCode m_registerCode;
    Srod::License::LicenseInfo m_LicenseInfo;
    Srod::License::LicenseCustomData m_customData;
    lpLicenseCallback m_pCallback;
    void* m_pUser;
    CTimer m_timerVerify;
    std::chrono::time_point<std::chrono::steady_clock> m_lastVerify;
    recursive_mutex m_mutex;
};

