//#include "TcUpgradeSdkImpl.h"
//#include "USRError.h"
//#include "TsUnsCommand.h"
//#include "TcCmdTransmitProxy.h"
//#include "TcUnsTime.h"
//#include <memory.h>
//#include "CommandConst.h"
//
//#if (defined(WIN32) || defined(_WIN32_WCE))
////#include <io.h>
////#include <stdio.h>
//#else
//#include <sys/uio.h>
//#endif
//
//TcUpgradeSdkImpl::TcUpgradeSdkImpl()
// 	:TcUnsThread("DvsUpgradeThread")
//	,nTimeOut(5000)
//	//,pMsgListener(NULL)
//	,pf(NULL)
//	,nFileSize(0)
//	,nUploadLen(0)
//{
// 	memset(&tsLoginInfo, 0, sizeof(TsLoginInfo));
// 	memset(&tsPacketHead, 0, sizeof(TsPacketHead));
//}
//
//TcUpgradeSdkImpl::~TcUpgradeSdkImpl(void)
//{
//}
//
//void TcUpgradeSdkImpl::SetUnsAddr(const char* unsIP, const int unsPort)
//{
//	tcAccessAddr.SetIP(unsIP);
//	tcAccessAddr.SetPORT(unsPort);
//}
//void TcUpgradeSdkImpl::SetUserInfo(const char* name, const char* pwd)
//{
//	if (NULL == name || NULL == pwd)
//		return ;
//
//	if (strlen(name) >= MAX_USER_ID_LEN || strlen(pwd) >= MAX_PWD_LEN)
//		return ;
//
//	strcpy(tsLoginInfo.sUser, name);
//	strcpy(tsLoginInfo.sPwd, pwd);
//	tsLoginInfo.nDvsType = ENM_MEDIA_CONSUMER;
//}
//
//void TcUpgradeSdkImpl::SetTimeout(int timeout)
//{
//	nTimeOut = timeout;
//}
//
//// void TcUpgradeSdkImpl::SetUpdateStatusMsgListener(TcMessageListener* msgListener)
//// {
//// 	pMsgListener = msgListener;
//// }
//
//int TcUpgradeSdkImpl::LoadUpgradeFile(const char* upgradeFile)
//{
//	const char* pFileName = strrchr(upgradeFile, SPLIT_CHAR);
//	if (NULL == pFileName)
//	{
//		pFileName = upgradeFile;
//	}
//	else
//		pFileName += 1;
//
//	int nNameLen = strlen(pFileName);
//	if (nNameLen >= MAX_FILE_NAME_LEN)
//		return USR_ERR_SYS_BAD_LENGTH;
//
//	strncpy(sFileName, pFileName, MAX_FILE_NAME_LEN);
//
//	pf = fopen(upgradeFile, "rb");
//	if (NULL == pf)
//	{
//		return USR_ERR_DATABASE_OPEN_FAILED;
//	}
//
//// 	fseek(pf, 0, SEEK_END);
//// 	nFileSize = ftell(pf);
//// 	fseek(pf, 0, SEEK_SET);
//// 
//// 	tsFileSlipHead.nSize = nFileSize;
//// 	tsFileSlipHead.nPos = 0;
//
//	return USR_SUCCESS;
//}
//
//void TcUpgradeSdkImpl::UnloadUpgradeFile()
//{
//	if (NULL != pf)
//	{
//		fclose(pf);
//		pf = NULL;
//	}
//	nFileSize = 0;
//}
//
//int TcUpgradeSdkImpl::StartUpdate(const char* upgradeFile, unsigned short dvsType, const char* robotID)
//{
//	if (TcUnsThread::IsRunning())
//		return USR_ERR_SYS_SERVER_BUSY;
//
//// 	if (NULL == pMsgListener)
//// 		return USR_ERR_SYS_NOT_READY;
//
//	if (ENM_DVS_ROBOT == dvsType && NULL == robotID)
//		return USR_ERR_SYS_BAD_PARAM;
//
//	int nRet = LoadUpgradeFile(upgradeFile);
//	if ( USR_SUCCESS != nRet)
//		return nRet;
//
//	TcUnsSocket tcSocket;
//	nRet = Login(tcSocket);
//	if (USR_SUCCESS != nRet)
//	{
//		UnloadUpgradeFile();
//		return nRet;
//	}
//
//	//getmediaport
//	TcInetAddr tcMediaServerAddr;
//
//	//createDataChannel
//	tcMediaServerAddr.SetIP(tcAccessAddr.GetIP());
//	tcMediaServerAddr.SetPORT(nMediaPort);
//
//	unsigned short nDataChannelID = 0;
//	nRet = CreateDataChannel(tcMediaSocket, tcMediaServerAddr, nDataChannelID);
//	if ( USR_SUCCESS != nRet )
//	{
//		Logout(tcSocket);
//		UnloadUpgradeFile();
//		return nRet;
//	}
//
//	//requestMedia
//	nRet = RequestUpgrade(tcSocket, nDataChannelID, dvsType, robotID);
//	if ( USR_SUCCESS != nRet )
//	{
//		tcMediaSocket.Close();
//		Logout(tcSocket);
//		UnloadUpgradeFile();
//		return nRet;
//	}
//
//	cmdProxy.SetSocket(&tcMediaSocket);
//	TcUnsThread::Start();
//
//	//loginout
//	Logout(tcSocket);
//	return USR_SUCCESS;
//}
//
//int TcUpgradeSdkImpl::StopUpdate()
//{
//	TcUnsThread::Stop();
//
//	TsSimpleRequestCmd reqCmd;
//	reqCmd.SetCmdParam(CST_CMD_STOP_UPGRADE);
//
//	int nRet = SendCmd((char*)&reqCmd, sizeof(TsSimpleRequestCmd));
//
//	TcUnsTime::Wait(1000);//等待1秒后退出
//
//	tcMediaSocket.Close();
//	UnloadUpgradeFile();
//
//	tsUpgradeStatusCmd.tsStatus.nStatus = USR_ERR_SYS_TERMINATION;
//
//	return USR_SUCCESS;
//}
//
//int TcUpgradeSdkImpl::Login(TcUnsSocket& tcSocket)
//{
//	int nRet = tcSocket.Open();
//	if ( USR_SUCCESS != nRet)
//		return nRet;
//
//	nRet = tcSocket.Connect(tcAccessAddr.GetIP(), tcAccessAddr.GetPORT(), nTimeOut);
//	if ( USR_SUCCESS != nRet)
//	{
//		tcSocket.Close();
//		return nRet;
//	}
//
//	TsLoginRequestCmd reqCmd;
//	reqCmd.SetCmdParam(tsLoginInfo);
//
//	TcCmdTransmitProxy cmdProxy;
//	cmdProxy.SetSocket(&tcSocket);
//	nRet = cmdProxy.SendData((const char*)&reqCmd, sizeof(reqCmd), nTimeOut);
//	if ( USR_SUCCESS != nRet)
//	{
//		tcSocket.Close();
//		return nRet;
//	}
//
//	TsLoginResponseCmd respCmd;
//	nRet = cmdProxy.RecvCommand((char*)&respCmd, sizeof(respCmd), nTimeOut);
//	if ( USR_SUCCESS != nRet)
//	{
//		tcSocket.Close();
//		return nRet;
//	}
//	if (USR_SUCCESS != respCmd.nResultCode)
//	{
//		tcSocket.Close();
//		return respCmd.nResultCode;
//	}
//
//	nMediaPort = respCmd.nMediaPort;
//
//	return USR_SUCCESS;
//}
//
//int TcUpgradeSdkImpl::Logout(TcUnsSocket& tcSocket)
//{
//	TsSimpleRequestCmd reqCmd;
//	reqCmd.SetCmdParam(CST_CMD_LOGOUT);
//
//	TcCmdTransmitProxy cmdProxy;
//	cmdProxy.SetSocket(&tcSocket);
//	int nRet = cmdProxy.SendData((const char*)&reqCmd, sizeof(reqCmd), nTimeOut);
//	if ( USR_SUCCESS != nRet)
//	{
//		tcSocket.Close();
//		return nRet;
//	}
//
//	TsSimpleResponseCmd respCmd;
//	nRet = cmdProxy.RecvCommand((char*)&respCmd, sizeof(respCmd), nTimeOut);
//	if ( USR_SUCCESS != nRet)
//	{
//		tcSocket.Close();
//		return nRet;
//	}
//	tcSocket.Close();
//	if (USR_SUCCESS != respCmd.nResultCode)
//	{
//		return respCmd.nResultCode;
//	}
//	return USR_SUCCESS;
//}
//
//int TcUpgradeSdkImpl::CreateDataChannel(TcUnsSocket& mediaSocket, const TcInetAddr& mediaServerAddr, unsigned short& dataChannelID)
//{
//	int nRet = mediaSocket.Open();
//	if ( USR_SUCCESS != nRet)
//		return nRet;
//
//	nRet = mediaSocket.Connect(mediaServerAddr.GetIP(), mediaServerAddr.GetPORT(), nTimeOut);
//	if ( USR_SUCCESS != nRet)
//	{
//		mediaSocket.Close();
//		return nRet;
//	}
//
//	TsSimpleRequestCmd reqCmd;
//	reqCmd.SetCmdParam(CST_CMD_CREATE_DATA_CHANNEL);
//
//	TcCmdTransmitProxy cmdProxy;
//	cmdProxy.SetSocket(&mediaSocket);
//	nRet = cmdProxy.SendData((const char*)&reqCmd, sizeof(reqCmd), nTimeOut);
//	if ( USR_SUCCESS != nRet)
//	{
//		mediaSocket.Close();
//		return nRet;
//	}
//
//	TsCreateDataChannelResponseCmd respCmd;
//	nRet = cmdProxy.RecvCommand((char*)&respCmd, sizeof(respCmd), nTimeOut);
//	if ( USR_SUCCESS != nRet)
//	{
//		mediaSocket.Close();
//		return nRet;
//	}
//	if (USR_SUCCESS != respCmd.nResultCode)
//	{
//		mediaSocket.Close();
//		return respCmd.nResultCode;
//	}
//	dataChannelID = respCmd.nDataChannelID;
//	mediaSocket.SetRecvBuffSize(CACHE_1M);
//
//	return USR_SUCCESS;
//}
//
//int TcUpgradeSdkImpl::RequestUpgrade(TcUnsSocket& tcSocket, unsigned short dataChannelID, unsigned short dvsType, const char* robotID)
//{
//	TsDvsUpgradeCmd reqCmd;
//	reqCmd.SetCmdParam(dvsType, robotID, sFileName, nFileSize, dataChannelID);
//
//	TcCmdTransmitProxy cmdProxy;
//	cmdProxy.SetSocket(&tcSocket);
//	int nRet = cmdProxy.SendData((const char*)&reqCmd, sizeof(reqCmd), nTimeOut);
//	if ( USR_SUCCESS != nRet)
//		return nRet;
//
//	TsDvsUpgradeResponseCmd respCmd;
//	nRet = cmdProxy.RecvCommand((char*)&respCmd, sizeof(respCmd), nTimeOut);
//	if ( USR_SUCCESS != nRet)
//		return nRet;
//
//	if (USR_SUCCESS != respCmd.nResultCode)
//		return respCmd.nResultCode;
//
//	return USR_SUCCESS;
//}
//
//bool TcUpgradeSdkImpl::AfterThreadStop()
//{
//	tcMediaSocket.Close();
//	UnloadUpgradeFile();
//	nUploadLen = 0;
//	return true;
//}
//
//int TcUpgradeSdkImpl::Thread()
//{
//	int nRet = RecvUpgradeStatus();
//	if ( USR_SUCCESS != nRet)
//	{
//		return nRet;
//	}
//
//
//	nRet = UploadFile();
//	if ( USR_SUCCESS != nRet)
//	{
//		tsUpgradeStatusCmd.tsStatus.nStatus = nRet;
//		HandleUpgradeStatus();
//		return nRet;
//	}
//
//	return USR_SUCCESS;
//}
//
//int TcUpgradeSdkImpl::RecvUpgradeStatus()
//{
//	int nRet = cmdProxy.RecvCommand((char*)&tsUpgradeStatusCmd, sizeof(TsDvsUpgradeStatusCmd), 5);
//	if ( USR_SUCCESS != nRet)
//	{
//		if (USR_ERR_NETWORKIO_RECV_TIMEOUT == nRet)
//			return USR_SUCCESS;
//
//
//		tsUpgradeStatusCmd.tsStatus.nStatus = nRet;
//	}
//
//	HandleUpgradeStatus();
//
//	return tsUpgradeStatusCmd.tsStatus.nStatus;
//}
//
//void TcUpgradeSdkImpl::HandleUpgradeStatus()
//{
//// 	if (NULL == pMsgListener)
//// 		return ;
//
//	//pMsgListener->HandleMessage(CST_CMD_UPGRADE_STATUS, &tsUpgradeStatusCmd.tsStatus, sizeof(TsDvsUpgradeStatus), NULL, 0);
//}
//
//int TcUpgradeSdkImpl::UploadFile()
//{
//	if (nUploadLen >= nFileSize)
//		return USR_SUCCESS;//文件已上传完毕
//
//	unsigned int nReadLen = 0;
//// 	unsigned int nReadLen = fread(sDataBuff, 1, CACHE_BUFF_SIZE_1M, pf);
//// 	if (0 == nReadLen)
//// 		return USR_SUCCESS;
//
//	tsFileSlipHead.nPos = nUploadLen;
//	tsFileSlipHead.nLen = nReadLen;
//	int nRet = SendFileData(tsFileSlipHead, sDataBuff);
//	//printf("%s line %d, %p resdLen=%u, sendLen=%u, totalLen=%u, nRet=%d\n", __FUNCTION__, __LINE__, this, nReadLen, nUploadLen + nReadLen, nFileSize, nRet);
//	if ( USR_SUCCESS != nRet)
//		return nRet;
//
//	nUploadLen += nReadLen;
//
//	return USR_SUCCESS;
//}
//
//int TcUpgradeSdkImpl::SendFileData(const TsFileSlipHead& fileHead, const char* fileData)
//{
//	tsPacketHead.SetPacketParam(ENM_PACKET_PAYLOAD_FILE, CST_FILE_SLIP_HEAD_LEN + fileHead.nLen);
//
//	struct iovec iov[3];
//
//	iov[0].iov_base = &tsPacketHead;
//	iov[0].iov_len = sizeof(tsPacketHead);
//
//	iov[1].iov_base = (void*)&fileHead;
//	iov[1].iov_len = CST_FILE_SLIP_HEAD_LEN;
//
//	iov[2].iov_base = (void*)fileData;
//	iov[2].iov_len = fileHead.nLen;
//
//	return Sendv(iov, 3);
//}
//
//int TcUpgradeSdkImpl::SendCmd(const char* cmd, unsigned int cmdLine)
//{
//	tsPacketHead.SetPacketParam(ENM_PACKET_PAYLOAD_CMD, cmdLine);
//
//	struct iovec iov[2];
//
//	iov[0].iov_base = &tsPacketHead;
//	iov[0].iov_len = sizeof(tsPacketHead);
//
//	iov[1].iov_base = (void*)cmd;
//	iov[1].iov_len = cmdLine;
//
//	return Sendv(iov, 2);
//}
//
//int TcUpgradeSdkImpl::Sendv(iovec* dataList, int listCnt)
//{
//	//SOCKETHANDLE nSocket = tcMediaSocket.GetSocket();
//
//	void* pszData = NULL;
//	int nDataLen = 0;
//	int nTotalSendLen = 0;
//	int nSendLen = 0;
//	for (int i = 0; i < listCnt; ++i)
//	{
//		pszData = dataList[i].iov_base;
//		nDataLen = dataList[i].iov_len;
//		nTotalSendLen = 0;
//// 
//// 		do
//// 		{
//			//当发送队列满时，每次写入数据偏少，这里可能耗时较长
//			int nRet = cmdProxy.SendData((char*)pszData + nTotalSendLen, nDataLen - nTotalSendLen, nTimeOut);
//			if ( USR_SUCCESS != nRet)
//				return nRet;
//
//			//nSendLen = write(nSocket, (char*)pszData + nTotalSendLen, nDataLen - nTotalSendLen);
//// 			if(nSendLen < 0)
//// 			{
//// 				int nErrorNo = getLastError();
//// 				if(nErrorNo == 11)//资源临时不可用，等待
//// 				{
//// 					continue;
//// 				}
//// 				else
//// 				{
//// 					return USR_ERR_NETWORKIO_SEND_FAILED;
//// 				}
//// 			}
//
//// 			nTotalSendLen += nSendLen;
//// 		}
//// 		while(nTotalSendLen < nDataLen);
//	}
//	
//	return USR_SUCCESS;
//}
//
