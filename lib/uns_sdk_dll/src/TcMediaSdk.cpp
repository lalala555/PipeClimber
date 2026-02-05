#include "TcMediaSdk.h"
#include "TcLivePreviewImpl.h"
#include "TcRecordRetrievalImpl.h"
#include <stdio.h>

TcMediaSdk::TcMediaSdk(const TeMediaSdkType sdkType)
	:pMediaSdkImpl(NULL)
{
	if (SDK_LIVE_PREVIEW == sdkType)
	{
		pMediaSdkImpl = new TcLivePreviewImpl();
	}
	else
	{
		//pMediaSdkImpl = new TcRecordRetrievalImpl();
	}
}

TcMediaSdk::~TcMediaSdk(void)
{
	if (NULL != pMediaSdkImpl)
	{
		delete pMediaSdkImpl;
		pMediaSdkImpl = NULL;
	}
}

void TcMediaSdk::SetUnsAddr(const char* unsIP, const int unsPort)
{
	pMediaSdkImpl->SetUnsAddr(unsIP, unsPort);
}
void TcMediaSdk::SetLoginUser(const char* name, const char* pwd)
{
	pMediaSdkImpl->SetLoginUser(name, pwd);
}
void TcMediaSdk::SetTimeout(int p_nTimeout)
{
	pMediaSdkImpl->SetTimeout(p_nTimeout);
}

void TcMediaSdk::SetCacheBufferSize(unsigned int buffSize)
{
	pMediaSdkImpl->SetCacheBufferSize(buffSize);
}

int TcMediaSdk::StartLivePreview(const char* robotID, unsigned short channelID, unsigned short streamID)
{
	return pMediaSdkImpl->StartLivePreview(robotID, channelID, streamID);
}
void TcMediaSdk::StopLivePreview()
{
	return pMediaSdkImpl->StopLivePreview();
}

int TcMediaSdk::StartStorageRetrieval(const TsRetrievalInfo& retrievalInfo, bool skipSpace, unsigned int& recordBeginTime)
{
	return pMediaSdkImpl->StartStorageRetrieval(retrievalInfo, skipSpace, recordBeginTime);
}
void TcMediaSdk::StopStorageRetrieval()
{
	return pMediaSdkImpl->StopStorageRetrieval();
}

int TcMediaSdk::StartAudio()
{
	return pMediaSdkImpl->StartAudio();
}
int TcMediaSdk::StopAudio()
{
	return pMediaSdkImpl->StopAudio();
}

int TcMediaSdk::RetrievalCtrl(TeRetrievalCtrlType retrievalCtrlType, double ctrlParam)
{
	return pMediaSdkImpl->RetrievalCtrl(retrievalCtrlType, ctrlParam);
}

int TcMediaSdk::Read(TsMediaFrame& mediaFrame, bool useEpoll, bool isFirst, int timeout)
{
	return pMediaSdkImpl->Read(mediaFrame, useEpoll, isFirst, timeout);
}

SOCKETHANDLE TcMediaSdk::GetSocketHandle()
{
	return pMediaSdkImpl->GetSocketHandle();
}
int TcMediaSdk::SetSocketBufferSize(int buffSize)
{
	return pMediaSdkImpl->SetSocketBufferSize(buffSize);
}