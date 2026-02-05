#ifndef _TC_CLIENT_SDK_IMPL_V2_H_
#define _TC_CLIENT_SDK_IMPL_V2_H_

#include "ProxyThread.h"
#include "ClientSdkSession.h"

class TcClientSdkImplV2 : public ClientSdkSession
{
public:
	TcClientSdkImplV2(void);
	virtual ~TcClientSdkImplV2(void);

	void SetConnectInterval(int interval);
	void SetCallbackConnectStatus(funcCallbackConnectStatus cbFunc, unsigned long dwUser);

	int Open();
	void Close();

private:
    static int SessionThread(ulong dwUser);
    int SessionThread();

	void HandleConnectStatus(int errCode);

private:
	TcClientSdkImplV2(const TcClientSdkImplV2& p_objTcClientSdkImplV2);
	TcClientSdkImplV2& operator=(const TcClientSdkImplV2& p_objTcClientSdkImplV2);

private:
    ProxyThread*        m_SessionThread;
	int					m_nConnectInterval;		//重连间隔
	unsigned int		m_nConnectTime;			//重连次数

	funcCallbackConnectStatus	m_funcCallbackConnectStatus;
	unsigned long				m_userHandleConnectStatus;
};

#endif //_TC_CLIENT_SDK_IMPL_V2_H_