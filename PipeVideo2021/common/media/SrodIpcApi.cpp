#include "SrodIpcApi.h"
#include "MediaFactory.h"
#include "IMediaPlayer.h"
#include "IMediaSource.h"
#include "VideoProperty.h"
#include "PropertyFactory.h"
#include "VideoProperty.h"


bool SROD_Media_InitVideoProperty(long long p_wid)
{
    VideoProperty* vObj = PropertyFactory::Instance()->CreateObj();
    if (vObj != nullptr)
        return vObj->InitSDK(p_wid);
    else
        return false;
}

void SROD_Media_UninitVideoProperty()
{
    if (PropertyFactory::GetObj() != nullptr)
        PropertyFactory::GetObj()->ClearAll();
    PropertyFactory::ClearInstance();
}

int SROD_Media_SetVideoProperty(const int brightness, const int contrast, const int hue, const int saturation, const int sharpness)
{
    if (PropertyFactory::GetObj() != nullptr)
        return PropertyFactory::GetObj()->SetVideoProperty(brightness, contrast, hue, saturation, sharpness);
    else
        return 0;
}

int SROD_Media_GetVideoProperty(int& brightness, int& contrast, int& hue, int& saturation, int& sharpness)
{
    if (PropertyFactory::GetObj() != nullptr)
        return PropertyFactory::GetObj()->GetVideoProperty(brightness, contrast, hue, saturation, sharpness);
    else
        return 0;
}

int SROD_Media_StartVideoPreview()
{
    if (PropertyFactory::GetObj() != nullptr)
        return PropertyFactory::GetObj()->StartVideoPreview();
    else
        return 0;
}

void SROD_Media_StopVideoPreview()
{
    if (PropertyFactory::GetObj() != nullptr)
        PropertyFactory::GetObj()->StopVideoPreview();
}

bool SROD_Media_SetVideoMirror(const int p_type)
{
	if (PropertyFactory::GetObj() != nullptr)
		return  PropertyFactory::GetObj()->SetVideoMirror(p_type);
	else
		return false;
}
