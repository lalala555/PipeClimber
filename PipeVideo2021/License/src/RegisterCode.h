#pragma once
#include "SrodLicenseDefine.pb.h"
#include "MachineCode.h"

using namespace std;

class RegisterCode
{
public:
    string Generate(Srod::License::LicenseData licenseData, char* szMachineCode);
    Srod::License::RegisterCode* GetCode();
    void Attach(Srod::License::RegisterCode& code);
    bool Verify(Srod::License::LicenseCustomData& customData);
    bool Register(Srod::License::LicenseCustomData customData, char* szRegisterCode);
private:
    Srod::License::RegisterCode m_code;
    MachineCode m_machineCode;
};

