#ifndef _TC_LIVE_PREVIEW_IMPL_H_
#define _TC_LIVE_PREVIEW_IMPL_H_

#include "TcMediaSdkImpl.h"
#include "TcUnsSocket.h"
#include "UsrDomain.h"

class TcLivePreviewImpl : public TcMediaSdkImpl
{
public:
	TcLivePreviewImpl(void);
	virtual ~TcLivePreviewImpl(void);

	void SetMediaSourceID(const char* robotID, unsigned short channelID, unsigned short streamID);

	virtual int StartLivePreview(const char* robotID, unsigned short channelID, unsigned short streamID);
	virtual void StopLivePreview();

	int StartAudio();
	int StopAudio();

private:
	virtual int RequestMedia(TcUnsSocket& tcSocket, unsigned short dataChannelID);
	virtual int CloseMedia(TcUnsSocket& tcSocket);

private:
	TcLivePreviewImpl(const TcLivePreviewImpl& p_objTcLivePreviewImpl);
	TcLivePreviewImpl& operator=(const TcLivePreviewImpl& p_objTcLivePreviewImpl);

private:
	unsigned short		nConsumerID;
    uint                m_nSeq;
};

#endif //_TC_LIVE_PREVIEW_IMPL_H_