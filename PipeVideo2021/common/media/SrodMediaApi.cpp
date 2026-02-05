#include "SrodMediaApi.h"
#include "MediaFactory.h"
#include "IMediaPlayer.h"
#include "IMediaSource.h"
#include "VideoProperty.h"
#include "PropertyFactory.h"
#include "VideoProperty.h"

#define RTSP_SOURCE 1
#define HTTP_SOURCE 2
#define QCAP_SOURCE 3

int IMediaSource::m_sensitivitySec = 10;
int IMediaSource::m_timeoutSec = 5;
bool IMediaSource::m_autoReconnect = true;
int IMediaSource::m_intervalSec = 5;

bool SROD_Media_SetVideoMirrorSource(const int type, long long p_mediaHanle)
{
    IMediaSource* source = (IMediaSource*)p_mediaHanle;
    source->SetVideoMirrorSource(type);
    return true;
}

void SROD_Media_SetGlobal(int p_sensitivitySec, int p_timeoutSec, int p_autoReconnect, int p_intervalSec)
{
    IMediaSource::m_sensitivitySec = p_sensitivitySec;
    IMediaSource::m_timeoutSec = p_timeoutSec;
    IMediaSource::m_autoReconnect = p_autoReconnect;
    IMediaSource::m_intervalSec = p_intervalSec;
}

long long SROD_Media_init(int p_ptztype, const char* p_ip, const char* p_user, const char* p_pwd, int p_streamID)
{
    IMediaSource* source = nullptr;
    if (p_ptztype == RTSP_SOURCE)
        source = MediaFactory::createRtspSource();
    else if (p_ptztype == HTTP_SOURCE)
        source = MediaFactory::createHttpSource();
    else
        source = MediaFactory::createQcapSource();
    //IMediaSource* source = MediaFactory::createSource();
    if (source->init(p_ip, p_user, p_pwd, p_streamID) == 0)
        return (long long)source;
    source->uninit();
    delete source;
    return (long long)0;
}

void SROD_Media_uninit(long long p_mediaHanle)
{
    IMediaSource* source = (IMediaSource*)p_mediaHanle;
    if (source)
    {
        source->uninit();
        delete source;
        //source = nullptr;
    }
}

SROD_C_API void SROD_Media_uninitone(long long p_mediaHanle)
{
    IMediaSource* source = (IMediaSource*)p_mediaHanle;
    if (source)
        source->uninit();
}

int SROD_Media_OpenStream(long long p_mediaHanle, long long p_playHandle)
{
    IMediaSource* source = (IMediaSource*)p_mediaHanle;
    if (source)
        return source->openStream(IMediaPlayer::consumeFrameCallback, IMediaPlayer::NoVideoCallback, (IMediaPlayer*)p_playHandle);

}

int SROD_Media_CloseStream(long long p_mediaHanle, long long p_playHandle)
{
    IMediaSource* source = (IMediaSource*)p_mediaHanle;
    IMediaPlayer* player = (IMediaPlayer*)p_playHandle;
    if (source && player)
    {
        source->closeStream(player);
        player->close();
    }
    return 0;
}
