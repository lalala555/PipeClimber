#include "License.h"
#include "OSHelper.h"
#include "SrodCallBackType.pb.h"
#include "EncryptStrategy.h"
#include "SrodError.pb.h"

#define TIMER_VERIFY_INTERVAL 60000
#define BUF_SIZE 10240

License* License::m_instance = nullptr;

License::License()
{
    m_pCallback = nullptr;
    m_pUser = nullptr;
}

License* License::Instance()
{
    if (m_instance == nullptr)
        m_instance = new License();
    return m_instance;
}

int License::GenerateMachineCode(Srod::License::LicenseCustomData customData, char* szMachineCode, int* length)
{
    if (szMachineCode == nullptr || length == nullptr)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    int ret = Srod::Error::SROD_ERR_SUCCESS;
    string strMachineCode;
    strMachineCode = m_machineCode.Generate(customData);
    if (*length >= ((int)strMachineCode.length() + 1))
        strcpy_s(szMachineCode, *length, strMachineCode.c_str());
    else
        ret = Srod::Error::SROD_ERR_NOT_ENOUGH_BUF;
    *length = strMachineCode.length();
    if (*length == 0)
        ret = Srod::Error::SROD_ERR_FAILED;
    return ret;
}

int License::GenerateRegisterCode(Srod::License::LicenseData licenseData, char* szMachineCode, char* szRegisterCode, int* length)
{
    if (szRegisterCode == nullptr || length == nullptr)
        return Srod::Error::SROD_ERR_INVALID_PARAM;

    int ret = Srod::Error::SROD_ERR_SUCCESS;
    string strRegisterCode;
    strRegisterCode = m_registerCode.Generate(licenseData, szMachineCode);
    if (*length >= ((int)strRegisterCode.length() + 1))
        strcpy_s(szRegisterCode, *length, strRegisterCode.c_str());
    else
        ret = Srod::Error::SROD_ERR_NOT_ENOUGH_BUF;
    *length = strRegisterCode.length();
    if (*length == 0)
        ret = Srod::Error::SROD_ERR_FAILED;
    return ret;
}

int License::Start(Srod::License::LicenseCustomData customData, lpLicenseCallback lpCallback, void* pUser)
{
    FirstRun(customData);
    LoadFromFile();
    m_registerCode.Attach(*m_LicenseInfo.mutable_register_code());

    //处理程序未运行期间的时间差
    long long nowTs = std::chrono::time_point_cast<std::chrono::milliseconds>(std::chrono::system_clock::now()).time_since_epoch().count();
    long long diff = abs(nowTs - (long long)m_LicenseInfo.updated_ts());
    m_LicenseInfo.set_updated_ts(nowTs);
    int licensedDays = m_registerCode.GetCode()->license_data().licensed_days();
    int expireInMinutes = max((int)(m_LicenseInfo.expire() - diff / 1000 / 60), 0);
    if (licensedDays != -1)
        m_LicenseInfo.set_expire(expireInMinutes);
    SaveToFile();

    m_pCallback = lpCallback;
    m_pUser = pUser;

    m_lastVerify = std::chrono::steady_clock::now();
    m_timerVerify.Start(TIMER_VERIFY_INTERVAL, bind(&License::OnTimerVerify, this));

    return Srod::Error::SROD_ERR_SUCCESS;
}

int License::Stop()
{
    m_timerVerify.Stop();

    return Srod::Error::SROD_ERR_SUCCESS;
}

int License::Register(Srod::License::LicenseCustomData customData, char* szRegisterCode, void* licenseInfo, int* length)
{
    unique_lock<std::recursive_mutex> lock(m_mutex);

    bool ok = m_registerCode.Register(customData, szRegisterCode);
    if (ok)
    {
        long long now = std::chrono::time_point_cast<std::chrono::milliseconds>(std::chrono::system_clock::now()).time_since_epoch().count();
        Srod::License::RegisterCode* pRegCode = m_LicenseInfo.mutable_register_code();

        int licensedDays = m_registerCode.GetCode()->license_data().licensed_days();
        m_LicenseInfo.set_encrypted_register_code(szRegisterCode);
        m_LicenseInfo.set_expire(licensedDays == -1 ? -1 : licensedDays * 24 * 60);
        m_LicenseInfo.set_updated_ts(now);
        m_LicenseInfo.set_license_status(Srod::License::LICENSE_STATUS::LICENSE_ST_REGISTERED);
        *pRegCode = *m_registerCode.GetCode();

        int size = m_LicenseInfo.ByteSizeLong();
        if (length != nullptr && licenseInfo != nullptr)
        {
            if (*length >= size)
                m_LicenseInfo.SerializeToArray(licenseInfo, *length);
            *length = size;
        }

        SaveToFile();
    }
    return ok ? Srod::Error::SROD_ERR_SUCCESS : Srod::Error::SROD_ERR_FAILED;
}

int License::ModifyCustomData(Srod::License::LicenseCustomData customData)
{
    unique_lock<std::recursive_mutex> lock(m_mutex);

    m_customData = customData;

    return 0;
}
void License::FirstRun(Srod::License::LicenseCustomData& customData)
{
    string file = GetLicenseFile();
    if (OSHelper::IsFileExists(file))
        return;

    GenTrialLicense(customData);

    SaveToFile();
}

string License::GetLicenseFile()
{
    string file;
    string dir = "C:\\ProgramData\\srod\\";
    bool ok = OSHelper::CreateDir(dir);
    file = dir + "pvl.dll";
    return file;
}

void License::SaveToFile()
{
    char* pBuf = new char[BUF_SIZE];
    memset(pBuf, 0, BUF_SIZE);
    char* pEncryptedBuf = new char[BUF_SIZE];
    memset(pEncryptedBuf, 0, BUF_SIZE);
    int encryptedLength = BUF_SIZE;

    int size = m_LicenseInfo.ByteSizeLong();
    m_LicenseInfo.SerializeToArray(pBuf, BUF_SIZE);

    EncryptStrategy encryptStrategy;
    bool ok = encryptStrategy.Encrypt(pBuf, size, pEncryptedBuf, &encryptedLength);
    if (!ok)
    {
        delete[]pBuf;
        delete[]pEncryptedBuf;
        return;
    }

    string file = GetLicenseFile();
    FILE* pFile = fopen(file.c_str(), "w");
    if (pFile == nullptr)
    {
        delete[]pBuf;
        delete[]pEncryptedBuf;
        return;
    }
    fwrite(pEncryptedBuf, 1, encryptedLength, pFile);
    fclose(pFile);
}

void License::LoadFromFile()
{
    char* pBuf = new char[BUF_SIZE];
    memset(pBuf, 0, BUF_SIZE);
    char* pDecryptedBuf = new char[BUF_SIZE];
    memset(pDecryptedBuf, 0, BUF_SIZE);
    int decryptedLength = BUF_SIZE;

    string file = GetLicenseFile();
    FILE* pFile = fopen(file.c_str(), "r");
    if (pFile == nullptr)
    {
        delete[]pBuf;
        delete[]pDecryptedBuf;
        return;
    }
    int size = fread(pBuf, 1, BUF_SIZE, pFile);
    fclose(pFile);

    EncryptStrategy encryptStrategy;
    bool ok = encryptStrategy.Decrypt(pBuf, size, pDecryptedBuf, &decryptedLength);
    if (!ok)
    {
        delete[]pBuf;
        delete[]pDecryptedBuf;
        return;
    }

    m_LicenseInfo.ParseFromArray(pDecryptedBuf, decryptedLength);
}

void License::GenTrialLicense(Srod::License::LicenseCustomData& customData)
{
    string strMachineCode = m_machineCode.Generate(customData);
    Srod::License::LicenseData data;
    data.set_licensed_days(-1);

    long long now = std::chrono::time_point_cast<std::chrono::milliseconds>(std::chrono::system_clock::now()).time_since_epoch().count();
    Srod::License::RegisterCode* pRegCode = m_LicenseInfo.mutable_register_code();

    string strRegisterCode = m_registerCode.Generate(data, (char*)strMachineCode.c_str());
    //不用set_encrypted_register_code，在注册时设置，用于区分是否经过了注册。
    //m_LicenseInfo.set_encrypted_register_code(strRegisterCode);
    m_LicenseInfo.set_expire(-1);
    m_LicenseInfo.set_updated_ts(now);
    m_LicenseInfo.set_license_status(Srod::License::LICENSE_STATUS::LICENSE_ST_UNREGISTERED);
    *pRegCode = *m_registerCode.GetCode();
}

#define COUNT 3

void License::OnTimerVerify()
{
    unique_lock<std::recursive_mutex> lock(m_mutex);

    long long nowTs = std::chrono::time_point_cast<std::chrono::milliseconds>(std::chrono::system_clock::now()).time_since_epoch().count();
    long long diff = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - m_lastVerify).count();
    m_lastVerify = std::chrono::steady_clock::now();

    //先校验自定义数据，校验失败时只有在已经注册的情况下才改变状态，如果当前状态是未注册或已超时，则不改变当前状态
    bool bVerify = m_registerCode.Verify(m_customData);
    if (!bVerify)
    {
        if (m_LicenseInfo.license_status() == Srod::License::LICENSE_STATUS::LICENSE_ST_REGISTERED)
            m_LicenseInfo.set_license_status(Srod::License::LICENSE_STATUS::LICENSE_ST_INVALID);
    }
    else
    {
        //存在注册码字符串，表示非Trail，而是经过了注册的。
        if (!m_LicenseInfo.encrypted_register_code().empty())
            m_LicenseInfo.set_license_status(Srod::License::LICENSE_STATUS::LICENSE_ST_REGISTERED);
    }

    //再对比授权有效期，超过有效期则改变为超时状态，超时状态只有通过使用新的授权有效期重新注册成功才能变为已注册状态。
    int licensedDays = m_registerCode.GetCode()->license_data().licensed_days();
    int expireInMinutes = max((int)(m_LicenseInfo.expire() - diff / 1000 / 60), 0);
    if (licensedDays != -1)
    {
        m_LicenseInfo.set_expire(expireInMinutes);
        if (expireInMinutes == 0)
            m_LicenseInfo.set_license_status(Srod::License::LICENSE_STATUS::LICENSE_ST_EXPIRED);
    }

    m_LicenseInfo.set_updated_ts(nowTs);

    SaveToFile();

    char buf[BUF_SIZE] = { 0 };
    int size = m_LicenseInfo.ByteSizeLong();
    m_LicenseInfo.SerializeToArray(buf, BUF_SIZE);
    m_pCallback(m_pUser, Srod::CallBackType::SROD_CB_TYPE::CB_LICENSE_INFO, 0, buf, size, nullptr, nullptr);
}