#include "previewthread.h"
#include "SrodPipeVideoApi.h"
#include "SrodMediaApi.h"
#include "SrodPlayerApi.h"
#include "SrodIpcApi.h"
#include <QDebug>
#include "UsbCameraSdk.h"
#include "UsbCamera.h"


void CALLBACK LiveCallback(long long handle, int error, void* pUser)
{
    if(pUser != nullptr)
    {
        PreviewThread* obj = (PreviewThread*)pUser;
        obj->HandleLiveError();
    }
    return ;
}
PreviewThread::PreviewThread()
{
    m_InitState = false;

}

PreviewThread::~PreviewThread()
{
       SlotUninitHCNetSDK();
}

void PreviewThread::SetWid(int p_type, unsigned long p_wid)
{
    m_DeviceType = p_type;
    m_Wid = p_wid;

}

void PreviewThread::SetUsb(long sdf)
{
   // m_sdf = sdf;
}

void PreviewThread::SlotOpenSteam(long long PlayerID,long long MediaHandle,long long wid)
{
    int PlayerRet = SROD_Media_OpenStream(MediaHandle, PlayerID);
}

void PreviewThread::SlotInitHCNetSDK()
{
    if(!m_InitState)
        m_InitState = SROD_Media_InitVideoProperty(m_Wid);
}

void PreviewThread::SlotUninitHCNetSDK()
{
   SROD_Media_UninitVideoProperty();
}

void PreviewThread::SlotGetVideoProperty()
{
   // static int num = 0;
    VideoProperty temp;
    temp.brightness = 0;
    temp.contrast = 0;
    temp.hue = 0;
    temp.saturation = 0;
    temp.sharpness = 0;
    if(m_DeviceType == 3)
    {
        //if(m_sdf == 0)
        m_sdf = srod_get_sdk();
       // if(num == 0)
          srod_connection_open(m_sdf,"192.168.16.251",9999);
       // num++;
        UsbAttrType type;
        type = attr_getbrightness;
        temp.brightness = srod_usb_getnew(m_sdf,0,type);

        type = attr_getcontrast;
        temp.contrast = srod_usb_getnew(m_sdf,0,type);

        type = attr_gethue;
        temp.hue = srod_usb_getnew(m_sdf,0,type);

        type = attr_getsaturation;
        temp.saturation= srod_usb_getnew(m_sdf,0,type);

        type = attr_getsharpness;
        temp.sharpness = srod_usb_getnew(m_sdf,0,type);

        emit SigGetVideoProperty(temp);
    }
    else
    {
        if(!m_InitState)
        {
            emit SigGetVideoProperty(temp);
            return;
        }
        char buf[1024] = {0};
        int len = 1024;

        SROD_Media_GetVideoProperty(temp.brightness, temp.contrast, temp.hue, temp.saturation, temp.sharpness);
        emit SigGetVideoProperty(temp);
    }
}

void PreviewThread::SlotSetVideoProperty(VideoProperty p_attr)
{
    // mutex.lock();
     if(m_DeviceType == 3)
     {
        // long sdf = srod_init_sdk();
        // int ret = srod_connection_open(sdf,"192.168.16.251",9999);
         UsbCtrlType type;
         type = ctrl_setbrightness;
         srod_usb_ctrlnew(m_sdf,p_attr.brightness,type);


         type = ctrl_setcontrast;
         srod_usb_ctrlnew(m_sdf,p_attr.contrast,type);


         type = ctrl_sethue;
         srod_usb_ctrlnew(m_sdf,p_attr.hue,type);


         type = ctrl_setsaturation;
         srod_usb_ctrlnew(m_sdf,p_attr.saturation,type);


         type = ctrl_setsharpness;
         srod_usb_ctrlnew(m_sdf,p_attr.sharpness,type);

         // mutex.unlock();
     }
     else
     {
         if(!m_InitState)
         {
           //  mutex.unlock();
              return;
         }
         SROD_Media_SetVideoProperty(p_attr.brightness, p_attr.contrast, p_attr.hue, p_attr.saturation, p_attr.sharpness);
      //   mutex.unlock();
     }

}

void PreviewThread::SlotStartVideoPreview()
{
    if(!m_InitState)
        return;
    SROD_Media_StartVideoPreview();
}

void PreviewThread::SlotStopVideoPreview()
{
    if(!m_InitState)
        return;
    SROD_Media_StopVideoPreview();
}

void PreviewThread::SlotSetVideoMirror(int p_attr)
{
    if(!m_InitState)
        return;
    SROD_Media_SetVideoMirror(p_attr);
}

void PreviewThread::SlotInitVideo(long long PlayerID,long long MediaHandle)
{
    SROD_Media_SetGlobal(10, 5, 1, 5);
    //SROD_Player_SetStretch(m_PlayerID, 0);

  //  m_PlayerID = SROD_Player_Init(1, m_Wid);

    m_PlayerID = PlayerID;
    SROD_Player_SetCBPlayStatus(m_PlayerID, LiveCallback, this);
    m_MediaHandle = MediaHandle;
  //  m_MediaHandle = SROD_Media_init("192.168.16.251",0,0, 0);
    if(MediaHandle != 0)
    {
        int ret  = SROD_Media_OpenStream(MediaHandle, m_PlayerID);
        emit SigPreviewOk(true);
    }
}

void PreviewThread::SlotCloseUsb(long long PlayerID)
{
      srod_connection_close(m_sdf);
      SROD_Media_uninitone(m_MediaHandle);
      SROD_Player_Uninit(PlayerID);
}

void PreviewThread::HandleLiveError()
{
    emit SigPreviewOk( false);
   // m_MediaHandle = SROD_Media_init(m_IP.c_str(), m_User.c_str(), m_Pwd.c_str(), 0);
    if(m_MediaHandle != 0)
    {
         int ret   = SROD_Media_OpenStream(m_MediaHandle, m_PlayerID);
        emit SigPreviewOk(true);
    }
}
