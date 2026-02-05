#ifndef _DIGITAL_PROPERTY_H_
#define _DIGITAL_PROPERTY_H_

#include "VideoProperty.h"

class MegaProperty : public VideoProperty
{
public:
    MegaProperty();
    virtual ~MegaProperty();

    virtual bool InitSDK(long long p_wid);
    virtual bool GetVideoProperty(int& brightness, int& contrast, int& hue, int& saturation, int& sharpness);
    virtual bool SetVideoProperty(const int brightness, const int contrast, const int hue, const int saturation, const int sharpness);
    virtual bool StartVideoPreview();
    virtual void StopVideoPreview();
    //镜像  0:无 1:左右 2:上下 3:中心
    virtual bool SetVideoMirror(const int p_type);
    virtual void ClearAll();

private:
    long m_Handle;
    long m_PlayHandle;
    long long m_WindowId;
    long long m_lDevHandle;
    long long m_lRealHandle;


};

#endif