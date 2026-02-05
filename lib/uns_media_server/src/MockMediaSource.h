#ifndef _MOCK_MEDIA_SOURCE_H_
#define _MOCK_MEDIA_SOURCE_H_

#include "IMediaSource.h"
#include "UsrDomain.h"
#include "TcUnsSocket.h"
#include <stdio.h>

/************************************************************************
Uns数据源
************************************************************************/
class MockMediaSource : public IMediaSource
{
public:
    MockMediaSource(void);
    virtual ~MockMediaSource(void);

    void SetIPCameraInfo(const TsIPCameraInfo& ipcameraInfo);

private:
    virtual int ConnectIPC();
    virtual int DisconnectIPC();

    virtual int ReadMediaData();

private:
    void InitFrameHead();
    int Read(bool useEpoll, int timeout);

private:

    TsIPCameraInfo			m_ipcameraInfo;

    FILE*					m_pf;
    unsigned int			m_nFileLen;

    unsigned char*			m_pszFileBuff;
    unsigned int			m_nFileBuffSiz;
    unsigned int			m_nDataLen;
    unsigned int			m_nPos;
    uint					m_nIFrameInterval;
    uint					m_nFrameInterval;
    INT64					m_nLastIFrameTimestamp;

    TsMediaFrame			m_MediaFrame;		//视频帧
    bool					m_bParseSps;
};
typedef MockMediaSource* PMockMediaSource;

#endif // _MOCK_MEDIA_SOURCE_H_

