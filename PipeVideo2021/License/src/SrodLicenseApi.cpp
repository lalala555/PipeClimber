#include "SrodLicenseApi.h"
#include "SrodError.pb.h"
#include "License.h"
#include "Json.h"
#include "PBSerializer.h"

SROD_C_API int SROD_License_Init()
{
    License::Instance();

    return Srod::Error::SROD_ERR_SUCCESS;
}

void SROD_License_UnInit()
{
    return;
}

int SROD_License_GenerateMachineCode(void* p_customData, int p_inLength, char* p_szMachineCode, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;

    Srod::License::LicenseCustomData customData;
    ret = PBSerializer<Srod::License::LicenseCustomData>::ParseFromArray(customData, p_customData, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    ret = License::Instance()->GenerateMachineCode(customData, p_szMachineCode, p_outLength);

    return ret;
}

int SROD_License_GenerateRegisterCode(void* p_licenseData, int p_inLength, char* p_szMachineCode, char* p_szRegisterCode, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;

    Srod::License::LicenseData licenseData;
    ret = PBSerializer<Srod::License::LicenseData>::ParseFromArray(licenseData, p_licenseData, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    ret = License::Instance()->GenerateRegisterCode(licenseData, p_szMachineCode, p_szRegisterCode, p_outLength);

    return ret;
}

int SROD_License_StartService(void* p_customData, int p_inLength, lpLicenseCallback p_lpCallback, void* p_pUser)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;

    Srod::License::LicenseCustomData customData;
    ret = PBSerializer<Srod::License::LicenseCustomData>::ParseFromArray(customData, p_customData, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    ret = License::Instance()->Start(customData, p_lpCallback, p_pUser);

    return ret;
}

int SROD_License_StopService()
{
    License::Instance()->Stop();
    return Srod::Error::SROD_ERR_SUCCESS;
}

int SROD_License_Register(void* p_customData, int p_inLength, char* p_szRegisterCode, void* p_licenseInfo, int* p_outLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;

    Srod::License::LicenseCustomData customData;
    ret = PBSerializer<Srod::License::LicenseCustomData>::ParseFromArray(customData, p_customData, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    ret = License::Instance()->Register(customData, p_szRegisterCode, p_licenseInfo, p_outLength);

    return ret;
}

int SROD_License_ModifyCustomData(void* p_customData, int p_inLength)
{
    int ret = Srod::Error::SROD_ERR_SUCCESS;

    Srod::License::LicenseCustomData customData;
    ret = PBSerializer<Srod::License::LicenseCustomData>::ParseFromArray(customData, p_customData, p_inLength);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return ret;
    License::Instance()->ModifyCustomData(customData);

    return ret;
}

int SROD_License_MachineCodeToJson(char* p_szMachineCode, char* p_szJson, int* p_outLength)
{
    if (p_szJson == nullptr || p_outLength == nullptr)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    Json json;
    bool ok = json.MachineCodeToJson(p_szMachineCode, p_szJson, p_outLength);

    return ok ? Srod::Error::SROD_ERR_SUCCESS : Srod::Error::SROD_ERR_FAILED;
}

int SROD_License_RegisterCodeToJson(char* p_szRegisterCode, char* p_szJson, int* p_outLength)
{
    if (p_szJson == nullptr || p_outLength == nullptr)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    Json json;
    bool ok = json.RegisterCodeToJson(p_szRegisterCode, p_szJson, p_outLength);

    return ok ? Srod::Error::SROD_ERR_SUCCESS : Srod::Error::SROD_ERR_FAILED;
}

