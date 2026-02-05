#pragma once
#include "SrodLicenseDefine.pb.h"
#include <string>

using namespace std;

class MachineCode
{
public:
    string Generate(Srod::License::LicenseCustomData customData);
    Srod::License::MachineCode* GetCode();
    void Attach(Srod::License::MachineCode& code);
    bool Verify(Srod::License::MachineCode& code);
private:
    Srod::License::MachineCode m_code;
};

