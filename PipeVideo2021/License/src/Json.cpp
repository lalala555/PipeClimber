#include "pch.h"
#include "Json.h"
#include "SrodLicenseDefine.pb.h"
//#include "pbjson.hpp"
#include "UsrPbJson.h"
#include "EncryptStrategy.h"
#include <fstream>

using namespace std;

#define BUF_SIZE 10240
const string SROD_LICENSE_KEY = "srod_license";

bool Json::MachineCodeToJson(char* szMachineCode, char* szJson, int* outLength)
{
    *outLength = 0;

    char decryptedBuf[BUF_SIZE] = { 0 };
    int decryptedLength = BUF_SIZE;
    EncryptStrategy encryptStrategy;
    bool ok = encryptStrategy.Decrypt(szMachineCode, strlen(szMachineCode), decryptedBuf, &decryptedLength);
    if (!ok)
        return false;

    Srod::License::MachineCode machineCode;
    ok = machineCode.ParseFromArray(decryptedBuf, decryptedLength);
    if (!ok)
        return false;

    string strJson;
    //pbjson::pb2json(&machineCode, strJson);
    usr::pbToJson(machineCode, strJson);
    strcpy(szJson, strJson.c_str());
    *outLength = strJson.length();

    return true;
}

bool Json::RegisterCodeToJson(char* szRegisterMoce, char* szJson, int* outLength)
{
    *outLength = 0;

    char decryptedBuf[BUF_SIZE] = { 0 };
    int decryptedLength = BUF_SIZE;
    EncryptStrategy encryptStrategy;
    bool ok = encryptStrategy.Decrypt(szRegisterMoce, strlen(szRegisterMoce), decryptedBuf, &decryptedLength);
    if (!ok)
        return false;

    Srod::License::RegisterCode registerCode;
    ok = registerCode.ParseFromArray(decryptedBuf, decryptedLength);
    if (!ok)
        return false;

    string strJson;
    //pbjson::pb2json(&registerCode, strJson);
    usr::pbToJson(registerCode, strJson);
    strcpy(szJson, strJson.c_str());
    *outLength = strJson.length();

    return true;
}
