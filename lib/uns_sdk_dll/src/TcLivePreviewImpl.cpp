#include "TcLivePreviewImpl.h"
#include "USRError.h"
#include <string.h>
#include "TcCmdTransmitProxy.h"
#include "TsUnsCommand.h"

TcLivePreviewImpl::TcLivePreviewImpl(void)
	:nConsumerID(0)
    ,m_nSeq(0)
{
	memset(&tsMediaSourceID, 0, sizeof(TsMediaSourceID));
}

TcLivePreviewImpl::~TcLivePreviewImpl(void)
{
}

int TcLivePreviewImpl::StartLivePreview(const char* robotID, unsigned short channelID, unsigned short streamID)
{
	if (NULL == robotID)
		return USR_ERR_SYS_NULL_POINTER;
	if (strlen(robotID) >= ROBOT_ID_LEN)
		return USR_ERR_SYS_BAD_PARAM;

	strcpy(tsMediaSourceID.sRobotID, robotID);
	tsMediaSourceID.nChannelID = channelID;
	tsMediaSourceID.nStreamID = streamID;

	return TcMediaSdkImpl::Open();
}
void TcLivePreviewImpl::StopLivePreview()
{
	return TcMediaSdkImpl::Close();
}

int TcLivePreviewImpl::RequestMedia(TcUnsSocket& tcSocket, unsigned short dataChannelID)
{
	TsStartLivePreviewCmd reqCmd(m_nSeq++);
	reqCmd.SetCmdParam(tsMediaSourceID, dataChannelID);

	TcCmdTransmitProxy cmdProxy;
    cmdProxy.SetSocket(&tcSocket);

    TsStartLivePreviewResponseCmd respCmd(0);
	int nRet = cmdProxy.SendAndRecvSimple((const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd), m_nTimeOut);
	if ( USR_SUCCESS != nRet)
		return nRet;

	nConsumerID = respCmd.nConsumerID;
	return USR_SUCCESS;
}

int TcLivePreviewImpl::CloseMedia(TcUnsSocket& tcSocket)
{
	TsStopLivePreviewCmd reqCmd(m_nSeq++);
	reqCmd.nConsumerID = nConsumerID;

	TcCmdTransmitProxy cmdProxy;
    cmdProxy.SetSocket(&tcSocket);

    TsSimpleResponseCmd respCmd;
	int nRet = cmdProxy.SendAndRecvSimple((const char*)&reqCmd, sizeof(reqCmd), (char*)&respCmd, sizeof(respCmd), m_nTimeOut);
	if ( USR_SUCCESS != nRet)
		return nRet;

	return USR_SUCCESS;
}

int TcLivePreviewImpl::StartAudio()
{
	return USR_SUCCESS;
}
int TcLivePreviewImpl::StopAudio()
{
	return USR_SUCCESS;
}

