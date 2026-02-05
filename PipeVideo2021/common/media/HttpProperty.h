#ifndef _DIGITAL_PROPERTY_H_
#define _DIGITAL_PROPERTY_H_

#include "VideoProperty.h"
#include <QtNetwork\QNetworkAccessManager>
#include <QtNetwork\QNetworkReply>
#include <QtNetwork\QNetworkRequest>
#include <iostream>
#include <mutex>

using namespace std;
class HttpProperty : public QObject, public VideoProperty
{

    Q_OBJECT

public:
    HttpProperty();
    virtual ~HttpProperty();

    virtual bool InitSDK(long long p_wid);
    virtual bool GetVideoProperty(int& brightness, int& contrast, int& hue, int& saturation, int& sharpness);
    virtual bool SetVideoProperty(const int brightness, const int contrast, const int hue, const int saturation, const int sharpness);
    virtual bool StartVideoPreview();
    virtual void StopVideoPreview();
    //镜像  0:无 1:左右 2:上下 3:中心
    virtual bool SetVideoMirror(const int p_type);
    virtual void ClearAll();
private slots:
    //void readyRead();
    void readyRead();
    void on_finished(QNetworkReply* reply);
    //响应报错
    // void on_finished(QNetworkReply* reply);
    void slotError(QNetworkReply::NetworkError);
    void slotSslErrors(const QList<QSslError> &);


private:
    long m_Handle;
    long m_PlayHandle;
    long long m_WindowId;
    long long m_lDevHandle;
    long long m_lRealHandle;

    QUrl url;
    QNetworkAccessManager* m_Manager;
    QNetworkReply* m_Reply;
    QNetworkRequest* m_Request;
    std::mutex   m_Mutex;


};

#endif