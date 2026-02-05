#ifndef _VIDEO_PROPERTY_H_
#define _VIDEO_PROPERTY_H_

class VideoProperty
{

public:
    VideoProperty() {};
    virtual ~VideoProperty() {};

    virtual bool InitSDK(long long p_wid) = 0;
    virtual bool GetVideoProperty(int& brightness, int& contrast, int& hue, int& saturation, int& sharpness) = 0;
    virtual bool SetVideoProperty(const int brightness, const int contrast, const int hue, const int saturation, const int sharpness) = 0;
    virtual bool StartVideoPreview() = 0;
    virtual void StopVideoPreview() = 0;
    //镜像  0:无 1:左右 2:上下 3:中心
    virtual bool SetVideoMirror(const int p_type) = 0;
    virtual void ClearAll() = 0;

};

#endif