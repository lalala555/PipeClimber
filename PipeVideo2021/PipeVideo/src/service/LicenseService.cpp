#include "LicenseService.h"
#include "../../../include/SrodLicenseApi.h"

int CALLBACK InternalLicenseCallback(
    void* pUser,
    int type,
    int error,
    void* pInParam,
    int inLength,
    void* pOutParam,
    int* outLength
)
{
    LicenseService* pSrv = (LicenseService*)pUser;
    pSrv->OnCB((Srod::CallBackType::SROD_CB_TYPE)type, (Srod::Error::SROD_ERROR)error, pInParam, inLength);
    return 0;
}

LicenseService::LicenseService()
{
    m_pCallback = nullptr;
    m_pUser = nullptr;
    SROD_License_Init();
}

bool LicenseService::StartService(Srod::License::LicenseCustomData& customData, lpLicenseCallback pCallback, void* pUser)
{
    m_pCallback = pCallback;
    m_pUser = pUser;

    int size = customData.ByteSizeLong();
    char* pCustom = new char[size];
    customData.SerializeToArray(pCustom, size);

    SROD_License_StartService(pCustom, size, InternalLicenseCallback, this);

    delete[] pCustom;
    return true;
}

bool LicenseService::StopService()
{
    SROD_License_StopService();
    m_pCallback = nullptr;
    m_pUser = nullptr;

    return true;
}

bool LicenseService::IsValid()
{
    unique_lock<std::recursive_mutex> lock(m_mutex);
    bool ok = (m_licenseInfo.license_status() != Srod::License::LICENSE_STATUS::LICENSE_ST_INVALID)
              && (m_licenseInfo.license_status() != Srod::License::LICENSE_STATUS::LICENSE_ST_EXPIRED);
    return ok;
}

int LicenseService::GenerateMachineCode(Srod::License::LicenseCustomData& customData, char* szMachineCode, int* length)
{
    int size = customData.ByteSizeLong();
    char* pCustom = new char[size];
    customData.SerializeToArray(pCustom, size);

    int ret = SROD_License_GenerateMachineCode(pCustom, size, szMachineCode, length);
    delete[] pCustom;
    return ret;
}

int LicenseService::Register(Srod::License::LicenseCustomData& customData, char* szRegisterCode, void* licenseInfo, int* length)
{
    int size = customData.ByteSizeLong();
    char* pCustom = new char[size];
    customData.SerializeToArray(pCustom, size);

    int ret = SROD_License_Register(pCustom, size, szRegisterCode, licenseInfo, length);
    delete[] pCustom;
    return ret;
}

int LicenseService::ModifyCustomData(Srod::License::LicenseCustomData& customData)
{
    int size = customData.ByteSizeLong();
    char* pCustom = new char[size];
    customData.SerializeToArray(pCustom, size);

    int ret = SROD_License_ModifyCustomData(pCustom, size);
    delete[] pCustom;
    return ret;
}

int LicenseService::OnCB(int type, int error, void* pInParam, int inLength)
{
    switch (type)
    {
    case Srod::CallBackType::CB_LICENSE_INFO:
        {
            unique_lock<std::recursive_mutex> lock(m_mutex);
            m_licenseInfo.ParseFromArray(pInParam, inLength);
        }
        break;
    default:
        break;
    }

    if (m_pCallback)
        m_pCallback(m_pUser, type, error, pInParam, inLength, nullptr, nullptr);

    return 0;
}
