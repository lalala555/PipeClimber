#ifndef PREVIEWTHREAD_H
#define PREVIEWTHREAD_H

#include <QObject>
#include <QWidget>
#include <QThread>
#include <QMutex>

typedef struct PropertyParam
{
    int brightness;
    int contrast;
    int hue;
    int saturation;
    int sharpness;
    void operator = (const PropertyParam & temp)
    {
        brightness = temp.brightness;
        contrast = temp.contrast;
        hue = temp.hue;
        saturation = temp.saturation;
        sharpness = temp.sharpness;
        return;
    }
}VideoProperty;

class PreviewThread : public QThread
{
    Q_OBJECT

public:
    PreviewThread();
    ~PreviewThread();
    void SetWid(int p_type, unsigned long p_wid);

    void SetUsb(long sdf);

public slots:
    //模拟版本开启流
    void SlotOpenSteam(long long PlayerID, long long MediaHandle, long long wid);
    void SlotInitHCNetSDK();
    void SlotUninitHCNetSDK();
    void SlotGetVideoProperty();
    void SlotSetVideoProperty(VideoProperty p_attr);
    void SlotStartVideoPreview();
    void SlotStopVideoPreview();
    void SlotSetVideoMirror(int p_attr);

    //usb摄像头开启预览，和主界面使用同一个句柄
    void SlotInitVideo(long long PlayerID,long long MediaHandle);
    //usb摄像头关闭预览
    void SlotCloseUsb(long long PlayerID);
    void HandleLiveError();
signals:
    void SigGetVideoProperty(VideoProperty p_attr);
    void  SigPreviewOk(bool status);

private:
    int m_DeviceType; //1 数字 2 模拟 3 USB相机
    unsigned long m_Wid;
    bool m_InitState;

    long long m_PlayerID = 0;
    long long m_MediaHandle = 0;
    QMutex mutex;
     long long m_sdf = 0;
     int ff = 0;
};

#endif // PREVIEWTHREAD_H
