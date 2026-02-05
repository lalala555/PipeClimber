//#include "TcUpgradeSdk.h"
//#include "TcUpgradeSdkImpl.h"
//
//TcUpgradeSdk::TcUpgradeSdk()
//{
//	pUpgradeSdkImpl = new TcUpgradeSdkImpl();
//}
//
//TcUpgradeSdk::~TcUpgradeSdk(void)
//{
//}
//
//void TcUpgradeSdk::SetUnsAddr(const char* unsIP, const int unsPort)
//{
//	pUpgradeSdkImpl->SetUnsAddr(unsIP, unsPort);
//}
//void TcUpgradeSdk::SetUserInfo(const char* name, const char* pwd)
//{
//	pUpgradeSdkImpl->SetUserInfo(name, pwd);
//}
//void TcUpgradeSdk::SetTimeout(int p_nTimeout)
//{
//	pUpgradeSdkImpl->SetTimeout(p_nTimeout);
//}
//
//// void TcUpgradeSdk::SetUpdateStatusMsgListener(TcMessageListener* msgListener)
//// {
//// 	pUpgradeSdkImpl->SetUpdateStatusMsgListener(msgListener);
//// }
//
//int TcUpgradeSdk::StartUpdate(const char* upgradeFile, unsigned short dvsType, const char* robotID)
//{
//	return pUpgradeSdkImpl->StartUpdate(upgradeFile, dvsType, robotID);
//}
//
//int TcUpgradeSdk::StopUpdate()
//{
//	return pUpgradeSdkImpl->StopUpdate();
//}