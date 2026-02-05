#ifndef _MEDIA_FACTORY_H_
#define _MEDIA_FACTORY_H_

class IMediaPlayer;
class IMediaSource;
class MediaFactory
{
public:
    static IMediaPlayer* createPlayer();
    static IMediaSource* createSource();
    static IMediaSource* createHttpSource();
    static IMediaSource* createRtspSource();
    static IMediaSource* createQcapSource();
};
#endif //_MEDIA_FACTORY_H_