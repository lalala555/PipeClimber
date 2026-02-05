#ifndef _HYDFSDK_H_
#define _HYDFSDK_H_

#include "UsrCommonConst.h"

class HydfSdkImpl;

class HydfSdk
{
public:
	HydfSdk(void);
	virtual ~HydfSdk(void);

	void SetAddr(const char* p_pszIP, const int p_nPort);
	void SetUserInfo(const char* p_pszName, const char* p_pszPwd);
	void SetTimeout(int p_nTimeout);

	int Open();
	void Close();

	int GetAreaTemperature(const unsigned int p_nAreaID, float& p_nTemperature);

private:
	HydfSdkImpl*		m_pHydfSdkImpl;
};

#endif //_HYDFSDK_H_


