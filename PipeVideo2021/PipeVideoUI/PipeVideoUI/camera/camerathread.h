#ifndef CAMERATHREAD_H
#define CAMERATHREAD_H

#include <QObject>
#include "SrodPipeVideoDefine.pb.h"
#include "setting/settingdialog.h"
#include <QTimer>


#define FRONT_CAMERA  1
#define REAR_CAMERA  2

#define RTSP_SOURCE 1
#define HTTP_SOURCE 2
#define QCAP_SOURCE 3


class CameraThread : public QObject
{
    Q_OBJECT
public:
    CameraThread(int p_CameraType, long long p_Wid, std::string p_ip, std::string p_user,
                 std::string p_pwd, SettingDialog* p_obj);
    ~CameraThread();

    void RecordStatus(int p_status, int p_error, long long p_time);
    uint GetCurrentRecordTime();
    void UninitLiveVideo();
    void HandleLiveError();
    void SetDeviceType(QString p_device);
    void ClearHeight();
    void  PauseRear(bool check);


signals:
    void SigRecordStatus(int p_status, int p_error);
    void SigSnapshotStatus(int p_ret);
    void SigVideoOpenOK(int p_type, bool p_state);
    void SigToPlayer(long long id);

public slots:
    void SlotInitVideo();
    void SlotRun();
    void SlotUninitVideoF();
    void SlotUninitVideoR();
    void SlotStopVideo();
    void SlotSnapshot(QString p_file,  bool p_need);
    void SlotStartRecord(const QString p_language, const QString p_file, int width, int height);
    void SlotPauseRecord(int p_state);
    void SlotStopRecord(const QString p_language, const double length);
    void SlotUpdateOSD();
    void SlotPlayTimeout();
    void SlotDistanceData(QString p_meter, QString p_speed, QString p_meterUnit, QString p_speedUnit);
    void SlotZoomData(QString p_zoom);
    void SlotSlopeData(QString p_slope);
    void SlotUpdateOsd();
    void SlotPoduData(double meter,int ang);

    void SlotPauseRear(bool check);

private:
    void SetOSD();
    void AddOsdNewLine(Srod::PipeVideo::VideoOSD* m_OSD);

private:
    int m_CameraType;
    int m_HardwareEable;
    long long m_Wid;
    long long m_PlayerID = 0;
    long long m_MediaHandle = 0;
    std::string m_IP;
    std::string m_User;
    std::string m_Pwd;
    SettingDialog *m_SettingObj;
    Srod::PipeVideo::VideoOSD m_OSD;
    int m_RecordStatus;
    uint m_CurrentReocrdTime;
    QTimer* m_PlayTimeout;
    int m_PlayerRet;
    QTimer* m_UpdateOsdTimer;
    QString m_CurrDistance;
    QString m_CurrSpeed;
    QString m_CurrZoom;
    QString m_CurrSlope;
    QString m_DeviceType;
    double m_meter; //上一次的记米
    int  m_angle; //上一次的倾角
    double m_CurrentHeight;
    QString m_Dbpath;
    QMutex mutex;
    QString m_Language;
    int m_ptztype;
public:
    QString m_RecordTime;
    QString m_Titlepath;
};

#endif // CAMERATHREAD_H
