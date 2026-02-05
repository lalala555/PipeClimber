#include "pch.h"
#include "RegisterCode.h"
#include "EncryptStrategy.h"
#include <chrono>

using namespace std;

#define BUF_SIZE 10240
const string SROD_LICENSE_KEY = "srod_license";

string RegisterCode::Generate(Srod::License::LicenseData licenseData, char* szMachineCode)
{
    long long now = std::chrono::time_point_cast<std::chrono::milliseconds>(std::chrono::system_clock::now()).time_since_epoch().count();

    char* pBuf = new char[BUF_SIZE];
    memset(pBuf, 0, BUF_SIZE);
    char* pDecryptedBuf = new char[BUF_SIZE];
    memset(pDecryptedBuf, 0, BUF_SIZE);
    char* pEncryptedBuf = new char[BUF_SIZE];
    memset(pEncryptedBuf, 0, BUF_SIZE);
    int decryptedLength = BUF_SIZE;
    int encryptedLength = BUF_SIZE;

    EncryptStrategy encryptStrategy;
    bool ok = encryptStrategy.Decrypt(szMachineCode, strlen(szMachineCode), pDecryptedBuf, &decryptedLength);
    if (!ok)
    {
        delete[]pBuf;
        delete[]pDecryptedBuf;
        return "";
    }

    Srod::License::MachineCode machineCode;
    ok = machineCode.ParseFromArray(pDecryptedBuf, decryptedLength);
    if (!ok)
    {
        delete[]pBuf;
        delete[]pDecryptedBuf;
        return "";
    }
    m_code.set_created_ts(now);
    m_code.set_encrypted_machine_code(szMachineCode);
    Srod::License::LicenseData* pLicenseData = m_code.mutable_license_data();
    *pLicenseData = licenseData;
    Srod::License::MachineCode* pMachineCode = m_code.mutable_machine_code();
    *pMachineCode = machineCode;

    int size = m_code.ByteSizeLong();
    m_code.SerializeToArray(pBuf, BUF_SIZE);

    ok = encryptStrategy.Encrypt(pBuf, size, pEncryptedBuf, &encryptedLength);
    if (!ok)
    {
        delete[]pBuf;
        delete[]pDecryptedBuf;
        return "";
    }

    string strRegisterCode = pEncryptedBuf;
    return strRegisterCode;
}

Srod::License::RegisterCode* RegisterCode::GetCode()
{
    return &m_code;
}

void RegisterCode::Attach(Srod::License::RegisterCode& code)
{
    m_code = code;
    m_machineCode.Attach(*m_code.mutable_machine_code());
}

bool RegisterCode::Verify(Srod::License::LicenseCustomData& customData)
{
    MachineCode newMachineCode;
    string strmachineCode = newMachineCode.Generate(customData);
    bool ok = m_machineCode.Verify(*newMachineCode.GetCode());
    return ok;
}

bool RegisterCode::Register(Srod::License::LicenseCustomData customData, char* szRegisterCode)
{
    long long now = std::chrono::time_point_cast<std::chrono::milliseconds>(std::chrono::system_clock::now()).time_since_epoch().count();

    //解码、解密、如果失败，则注册失败
    char* pBuf = new char[BUF_SIZE];
    memset(pBuf, 0, BUF_SIZE);
    char* pDecryptedBuf = new char[BUF_SIZE];
    memset(pDecryptedBuf, 0, BUF_SIZE);
    int decryptedLength = BUF_SIZE;

    EncryptStrategy encryptStrategy;
    bool ok = encryptStrategy.Decrypt(szRegisterCode, strlen(szRegisterCode), pDecryptedBuf, &decryptedLength);
    if (!ok)
    {
        delete[]pBuf;
        delete[]pDecryptedBuf;
        return false;
    }

    Srod::License::RegisterCode registerCode;
    ok = registerCode.ParseFromArray(pDecryptedBuf, decryptedLength);
    if (!ok)
    {
        delete[]pBuf;
        delete[]pDecryptedBuf;
        return false;
    }

    //如果当前日期>=(注册码生成日期+授权天数)，则注册失败
    int licensedDays = registerCode.license_data().licensed_days();
    long long expireTs = registerCode.created_ts() + (long long)licensedDays * 24 * 60 * 60 * 1000;
    if (licensedDays != -1)
    {
        if (now >= expireTs)
            return false;
    }

    //如果现在实际的机器码与注册码中的机器码校验失败，则注册失败
    MachineCode realMachineCode;
    string strmachineCode = realMachineCode.Generate(customData);
    ok = realMachineCode.Verify((Srod::License::MachineCode&)registerCode.machine_code());
    if (!ok)
        return false;

    //注册成功后使用传进来的注册码覆盖已有的注册码
    Attach(registerCode);

    return true;
}