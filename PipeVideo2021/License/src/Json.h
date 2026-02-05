#pragma once
class Json
{
public:
	bool MachineCodeToJson(char* szMachineCode, char* szJson, int* outLength);
	bool RegisterCodeToJson(char* szRegisterMoce, char* szJson, int* outLength);
};

