//#include "TcRecordRetrievalImpl.h"
//#include "USRError.h"
//#include <string.h>
//#include "TcCmdTransmitProxy.h"
//#include "CommandConst.h"
//#include "TsUnsCommand.h"
//
//TcRecordRetrievalImpl::TcRecordRetrievalImpl(void)
//	:nRetrievalID(0)
//	,teRetrievalCtrlType(ENM_RETRIEVAL_NEXT_FRAME)
//	,dCtrlParam(1.0)
//	,bSkipSpace(false)
//	,nRecordBeginTime(0)
//{
// 	memset(&tsRetrievalInfo, 0, sizeof(TsRetrievalInfo));
//}
//
//TcRecordRetrievalImpl::~TcRecordRetrievalImpl(void)
//{
//}
//
//
//int TcRecordRetrievalImpl::StartStorageRetrieval(const TsRetrievalInfo& retrievalInfo, bool skipSpace, unsigned int& recordBeginTime)
//{
//	memcpy(&tsRetrievalInfo, &retrievalInfo, sizeof(TsRetrievalInfo));
//	bSkipSpace = skipSpace;
//	int nRet = TcMediaSdkImpl::Open();
//	recordBeginTime = nRecordBeginTime;
//	return nRet;
//}
//
//void TcRecordRetrievalImpl::StopStorageRetrieval()
//{
//	TcMediaSdkImpl::Close();
//}
//
//int TcRecordRetrievalImpl::RequestMedia(TcUnsSocket& tcSocket, unsigned short dataChannelID)
//{
//	TsStartRetrievalCmd reqCmd;
//	reqCmd.SetCmdParam(tsRetrievalInfo, dataChannelID, bSkipSpace);
//
//	TcCmdTransmitProxy cmdProxy;
//	cmdProxy.SetSocket(&tcSocket);
//	int nRet = cmdProxy.SendData((const char*)&reqCmd, sizeof(reqCmd), m_nTimeOut);
//	if ( USR_SUCCESS != nRet)
//		return nRet;
//
//	TsStartRetrievalResponseCmd respCmd;
//	nRet = cmdProxy.RecvCommand((char*)&respCmd, sizeof(respCmd), m_nTimeOut);
//	if ( USR_SUCCESS != nRet)
//		return nRet;
//
//	if (USR_SUCCESS != respCmd.nResultCode && USR_ERR_RECORD_AT_BLANK_SPACE != respCmd.nResultCode)
//		return respCmd.nResultCode;
//
//	nRecordBeginTime = respCmd.nRecordBeginTime;
//	nRetrievalID = respCmd.nRetrievalID;
//
//	teRetrievalCtrlType = ENM_RETRIEVAL_NEXT_FRAME;
//	dCtrlParam = 1.0;
//	
//	return respCmd.nResultCode;
//}
//
//int TcRecordRetrievalImpl::CloseMedia(TcUnsSocket& tcSocket)
//{
//	TsStopRetrievalCmd reqCmd;
//	reqCmd.SetCmdParam(nRetrievalID);
//
//	TcCmdTransmitProxy cmdProxy;
//	cmdProxy.SetSocket(&tcSocket);
//	int nRet = cmdProxy.SendData((const char*)&reqCmd, sizeof(reqCmd), m_nTimeOut);
//	if ( USR_SUCCESS != nRet)
//		return nRet;
//
//	TsSimpleResponseCmd respCmd;
//	nRet = cmdProxy.RecvCommand((char*)&respCmd, sizeof(respCmd), m_nTimeOut);
//	if ( USR_SUCCESS != nRet)
//		return nRet;
//
//	if (USR_SUCCESS != respCmd.nResultCode)
//		return respCmd.nResultCode;
//
//	return USR_SUCCESS;
//}
//
//int TcRecordRetrievalImpl::RetrievalCtrl(TeRetrievalCtrlType retrievalCtrlType, double ctrlParam)
//{
//	TsRetrievalCtrlCmd reqCmd;
//	reqCmd.SetCmdParam(nRetrievalID, retrievalCtrlType, ctrlParam);
//
//	TcCmdTransmitProxy cmdProxy;
//	cmdProxy.SetSocket(&m_MediaSocket);
//	int nRet = cmdProxy.SendData((const char*)&reqCmd, sizeof(reqCmd), m_nTimeOut);
//	if ( USR_SUCCESS != nRet)
//	{
//		return nRet;
//	}
//	teRetrievalCtrlType = retrievalCtrlType;
//	dCtrlParam = ctrlParam;
//
//// 	TsSimpleResponseCmd respCmd;
//// 	nRet = cmdProxy.RecvCommand((char*)&respCmd, sizeof(respCmd), nTimeOut);
//// 	if ( USR_SUCCESS != nRet)
//// 	{
//// 		return nRet;
//// 	}
//// 	if (USR_SUCCESS != respCmd.nResultCode)
//// 	{
//// 		return respCmd.nResultCode;
//// 	}
//
//	return USR_SUCCESS;
//}
