#pragma once
class EncryptStrategy
{
public:
	bool Encrypt(void* in, int in_len, void* out, int* out_len);
	bool Decrypt(void* in, int in_len, void* out, int* out_len);
};

