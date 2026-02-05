#pragma once
#include "SrodCallback.h"
#include "SrodLicenseDefine.pb.h"
#include "SrodCallBackType.pb.h"
#include "SrodError.pb.h"
#include <mutex>

using namespace std;

class LicenseService
{
public:
    LicenseService();
    bool StartService(Srod::License::LicenseCustomData& customData, lpLicenseCallback pCallback, void* pUser);
    bool StopService();
    int OnCB(int type, int error, void* pInParam, int inLength);
    bool IsValid();
    int GenerateMachineCode(Srod::License::LicenseCustomData& customData, char* szMachineCode, int* length);
    int Register(Srod::License::LicenseCustomData& customData, char* szRegisterCode, void* licenseInfo, int* length);
    int ModifyCustomData(Srod::License::LicenseCustomData& customData);
private:
    lpLicenseCallback          m_pCallback;
    void*                      m_pUser;
    Srod::License::LicenseInfo m_licenseInfo;
    recursive_mutex            m_mutex;
};

