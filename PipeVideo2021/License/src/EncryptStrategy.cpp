#include "EncryptStrategy.h"
#include "AESEncryption.h"
#include "Base64Encoder.h"

#define BUF_SIZE 10240

const string SROD_LICENSE_KEY = "srod_license";

bool EncryptStrategy::Encrypt(void* in, int in_len, void* out, int* out_len)
{
    Base64Encoder base64;
    AESEncryption aes(SROD_LICENSE_KEY.c_str());

    int encryptedLength = 0;
    char* pEncryptedBuf = nullptr;
    pEncryptedBuf = (char*)aes.Encrypt(in, in_len, encryptedLength, false);
    string strEncoded = base64.Encode((const unsigned char*)pEncryptedBuf, encryptedLength);

    if (*out_len < ((int)strEncoded.length() + 1))
    {
        *out_len = 0;
        delete[]pEncryptedBuf;
        return false;
    }
    strcpy((char*)out, strEncoded.c_str());
    *out_len = strEncoded.length();

    delete[]pEncryptedBuf;

    return true;
}

bool EncryptStrategy::Decrypt(void* in, int in_len, void* out, int* out_len)
{

    char decodedBuf[BUF_SIZE] = { 0 };
    int decodedLength = BUF_SIZE;
    Base64Encoder base64;
    base64.Decode(string((char*)in), decodedBuf, &decodedLength);
    if (decodedLength == 0)
    {
        *out_len = 0;
        return false;
    }
    int decryptedLength = 0;
    AESEncryption aes(SROD_LICENSE_KEY.c_str());
    char* pDecryptedBuf = (char*)aes.Decrypt(decodedBuf, decodedLength, decryptedLength);
    memcpy(out, pDecryptedBuf, decryptedLength);
    *out_len = decryptedLength;

    delete[]pDecryptedBuf;

    return true;
}
