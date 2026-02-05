#include "pch.h"
#include "MachineCode.h"
#include "Hardware.h"
#include "EncryptStrategy.h"

#define BUF_SIZE 10240
const string SROD_LICENSE_KEY = "srod_license";

string MachineCode::Generate(Srod::License::LicenseCustomData customData)
{
    string strCpu = Hardware::GetCpuId();
    m_code.set_cpu(strCpu);
    Srod::License::LicenseCustomData* pdata = m_code.mutable_custom_data();
    *pdata = customData;
    int size = m_code.ByteSizeLong();
    char buf[BUF_SIZE] = { 0 };
    m_code.SerializeToArray(buf, BUF_SIZE);

    int outLen = 0;

    char encryptedBuf[BUF_SIZE] = { 0 };
    int encryptedLength = BUF_SIZE;
    EncryptStrategy encryptStrategy;
    bool ok = encryptStrategy.Encrypt(buf, size, encryptedBuf, &encryptedLength);
    if (!ok)
        return "";

    string strMachineCode = (char*)encryptedBuf;
    return strMachineCode;
}

Srod::License::MachineCode* MachineCode::GetCode()
{
    return &m_code;
}

bool MachineCode::Verify(Srod::License::MachineCode& code)
{
    //校验算法：仅判断相同的key中的值是否相同，如果不相同，则校验失败.
    //不判断二者是否多一个key或少一个key.
    if (m_code.cpu() != code.cpu())
        return false;
    for (int i = 0; i < m_code.custom_data().datas().size(); i++)
    {
        for (int j = 0; j < code.custom_data().datas().size(); j++)
        {
            if (m_code.custom_data().datas()[i].key() == code.custom_data().datas()[j].key())
            {
                if (m_code.custom_data().datas()[i].value() != code.custom_data().datas()[j].value())
                    return false;
            }
        }
    }
    return true;
}

void MachineCode::Attach(Srod::License::MachineCode& code)
{
    m_code = code;
}