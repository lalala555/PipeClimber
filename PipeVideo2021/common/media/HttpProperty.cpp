#include "HttpProperty.h"
#include <iostream>
#include "MediaFactory.h"
#include "PropertyFactory.h"
#include <qjsonarray.h>
#include <QJsonParseError>
#include <QJsonObject>
#include <QByteArray>
#include <QEventLoop>
#include <QHttpMultiPart>
#include <QThread>
#include <QtNetwork/QNetworkConfiguration>
#include <QtNetwork/QNetworkConfigurationManager>
#include <QtNetwork/QHostAddress>
#include <QtNetwork/QNetworkConfigurationManager>
#include <QNetworkInterface>
#include <QNetworkRequest>
#include <QNetworkReply>


VideoProperty* PropertyFactory::CreateObj()
{
    if (m_Obj == nullptr)
        m_Obj = new HttpProperty();
    return m_Obj;
}

void PropertyFactory::ClearInstance()
{
    if (m_Obj != nullptr)
    {
        delete m_Obj;
        m_Obj = nullptr;
    }
    if (m_Instance != nullptr)
    {
        delete m_Instance;
        m_Instance = nullptr;
    }
}
HttpProperty::HttpProperty()
{
    m_Handle = -1;
    m_PlayHandle = -1;
}

HttpProperty::~HttpProperty()
{
}

bool HttpProperty::InitSDK(long long p_wid)
{
    m_Request = new QNetworkRequest;
    m_Manager = new QNetworkAccessManager;
    m_Reply = nullptr;
    connect(m_Manager, SIGNAL(finished(QNetworkReply * reply)), this, SLOT(on_finished(QNetworkReply * reply)));
    return 1;
}

bool HttpProperty::GetVideoProperty(int& brightness, int& contrast, int& hue, int& saturation, int& sharpness)
{
    QNetworkConfigurationManager configManager;
    QList<QNetworkConfiguration> configList = configManager.allConfigurations();

    for (const QNetworkConfiguration &config : configList)
    {
        if (config.type() == QNetworkConfiguration::InternetAccessPoint)
        {
            QString name = config.name();
            QHostAddress address = QHostAddress(config.bearerTypeName());
            qDebug() << "Network configuration" << name << "has IP address" << address.toString();
        }
    }

    QString url = "http://192.168.16.251/cmdparse";
    m_Request->setUrl(url);
    //m_Request->setRawHeader("Content-Type", "application/form-data");

    QHttpMultiPart* multiPart = new QHttpMultiPart(QHttpMultiPart::FormDataType);
    QHttpPart textPart;
    //format
    textPart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"ReqUserName\""));
    QString user = "YWRtaW4=";
    textPart.setBody(user.toLatin1());
    QHttpPart textPart1;
    textPart1.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"ReqUserPwd\""));
    QString pwd = "YWRtaW4xMjM=";
    textPart1.setBody(pwd.toLatin1());
    QHttpPart textPart2;
    textPart2.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"CmdData\""));
    QString data3 = "{\"Cmd\":\"ReqGetVideoParam\", \"wCmdId\": 40001089, \"Content\": {\"ChanNum\": 0}}";
    textPart2.setBody(data3.toLatin1());
    multiPart->append(textPart);
    multiPart->append(textPart1);
    multiPart->append(textPart2);
    //jsonData.insert("ReqUserName", "YWRtaW4=");     // 设置用户名密码
    //jsonData.insert("ReqUserPwd", "YWRtaW4xMjM=");
    //QString cmdData = "{\"Cmd\":\"ReqGetVideoParam\", \"wCmdId\": 40001089, \"Content\": {\"ChanNum\": 0}}";
    //QJsonObject jsonData2;
    //jsonData2.insert("ChanNum", 0);

    //QJsonObject jsonData1;
    //jsonData1.insert("Cmd", "ReqGetVideoParam");
    //jsonData1.insert("wCmdId", 40001089);
    //jsonData1.insert("Content", QJsonValue(jsonData2));

    //jsonData.insert("CmdData", QJsonValue(jsonData1));
    //// jsonData.insert("CmdData", NULL);

    ////  jsonData.insert("CmdData", cmdData); // 设置内容字段
    //doc.setObject(jsonData);
    //if (m_Reply != Q_NULLPTR)
    //{
    //    //更改m_Reply指向位置前一定要保证之前的定义了自动delete
    //    m_Reply->deleteLater();
    //}

    m_Reply = m_Manager->post(*m_Request, multiPart);
    // connect(m_Reply, SIGNAL(readyRead()), this, SLOT(readyRead()));
    QEventLoop eventLoop;
    QObject::connect(m_Reply, SIGNAL(finished()), &eventLoop, SLOT(quit()));
    /*  QObject::connect(m_Reply, &QNetworkReply::finished, [ = ]()
      {
          QByteArray replyData = m_Reply->readAll();
          QJsonParseError json_error;
          QJsonDocument jsonDoc(QJsonDocument::fromJson(replyData, &json_error));
          if (json_error.error != QJsonParseError::NoError)
              return 0;
      });*/

    eventLoop.exec(QEventLoop::ExcludeUserInputEvents);
    int status_code = m_Reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    QByteArray replyData = m_Reply->readAll();
    QJsonParseError json_error;
    QJsonDocument jsonDoc(QJsonDocument::fromJson(replyData, &json_error));
    if (json_error.error != QJsonParseError::NoError)
        return 0;
    QJsonObject rootObj = jsonDoc.object();
    QJsonObject  codeStr = rootObj.value("Content").toObject();
    QJsonObject VideoParam = codeStr.value("VideoParam").toObject();
    int Luminance = VideoParam.value("Luminance").toInt();
    int Contrast = VideoParam.value("Contrast").toInt();
    int Saturation = VideoParam.value("Saturation").toInt();
    int Hue = VideoParam.value("Hue").toInt();
    int ucHue = VideoParam.value("ucHue").toInt();
    brightness = Luminance;
    contrast = Contrast;
    hue = Hue;
    saturation = Saturation;
    sharpness = ucHue;

    //connect(m_Reply, SIGNAL(readyRead()), this, SLOT(readyRead()));
    connect(m_Reply, SIGNAL(error(QNetworkReply::NetworkError)),
            this, SLOT(slotError(QNetworkReply::NetworkError)));
    connect(m_Reply, SIGNAL(sslErrors(QList<QSslError>)),
            this, SLOT(slotSslErrors(QList<QSslError>)));


    return 0;
}

bool HttpProperty::SetVideoProperty(const int brightness, const int contrast, const int hue, const int saturation, const int sharpness)
{
    QString url = "http://192.168.16.251/cmdparse";
    m_Request->setUrl(url);
    //m_Request->setRawHeader("Content-Type", "application/form-data");

    QHttpMultiPart* multiPart = new QHttpMultiPart(QHttpMultiPart::FormDataType);
    QHttpPart textPart;
    //format
    textPart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"ReqUserName\""));
    QString user = "YWRtaW4=";
    textPart.setBody(user.toLatin1());
    QHttpPart textPart1;
    textPart1.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"ReqUserPwd\""));
    QString pwd = "YWRtaW4xMjM=";
    textPart1.setBody(pwd.toLatin1());
    QHttpPart textPart2;
    textPart2.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"CmdData\""));
    // QString data3 = "{\"Cmd\":\"ReqGetVideoParam\", \"wCmdId\": 40001090, \"Content\": {\"ChanNum\": 0,\"VideoParam\":{\"Luminance\":30,\"Contrast\":30,\"Hue\":30,\"Saturation\":30,\"ucHue\":30}}}";
    QString data3 = QString(" {\"Cmd\":\"ReqGetVideoParam\", \"wCmdId\": 40001090, \"Content\": {\"ChanNum\": 0,\"VideoParam\":{\"Luminance\":%1,\"Contrast\":%2,\"Hue\":%3,\"Saturation\":%4,\"ucHue\":%5}}} ").arg(brightness).arg(contrast).arg(hue).arg(saturation).arg(sharpness);
    textPart2.setBody(data3.toLatin1());
    multiPart->append(textPart);
    multiPart->append(textPart1);
    multiPart->append(textPart2);
    m_Reply = m_Manager->post(*m_Request, multiPart);
    // connect(m_Reply, SIGNAL(readyRead()), this, SLOT(readyRead()));
    QEventLoop eventLoop;
    QObject::connect(m_Reply, SIGNAL(finished()), &eventLoop, SLOT(quit()));
    eventLoop.exec(QEventLoop::ExcludeUserInputEvents);
    int status_code = m_Reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    /* if (status_code != 200)
     {
         m_Reply = m_Manager->post(*m_Request, multiPart);
         QEventLoop eventLoop;
         QObject::connect(m_Reply, SIGNAL(finished()), &eventLoop, SLOT(quit()));
         eventLoop.exec(QEventLoop::ExcludeUserInputEvents);
         int status_code = m_Reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
     }*/
    QByteArray replyData = m_Reply->readAll();
    QJsonParseError json_error;
    QJsonDocument jsonDoc(QJsonDocument::fromJson(replyData, &json_error));
    if (json_error.error != QJsonParseError::NoError)
        return 0;
    return 1;
}

bool HttpProperty::StartVideoPreview()
{

    return true;
}

void HttpProperty::StopVideoPreview()
{

}

bool HttpProperty::SetVideoMirror(const int p_type)
{
    QString data = "";
    switch (p_type)
    {
    case 0:
        data = "{\"Cmd\":\"ReqGetVideoParam\", \"wCmdId\": 40001090, \"Content\": {\"ChanNum\": 0,\"VideoParam\":{\"bVertInvert\":1,\"bHorzInvert\":0}}}";
        break;
    case 1:
        data = "{\"Cmd\":\"ReqGetVideoParam\", \"wCmdId\": 40001090, \"Content\": {\"ChanNum\": 0,\"VideoParam\":{\"bVertInvert\":1,\"bHorzInvert\":1}}}";
        break;
    case 2:
        data = "{\"Cmd\":\"ReqGetVideoParam\", \"wCmdId\": 40001090, \"Content\": {\"ChanNum\": 0,\"VideoParam\":{\"bVertInvert\":0,\"bHorzInvert\":1}}}";
        break;
    case 3:
        data = "{\"Cmd\":\"ReqGetVideoParam\", \"wCmdId\": 40001090, \"Content\": {\"ChanNum\": 0,\"VideoParam\":{\"bVertInvert\":0,\"bHorzInvert\":0}}}";
        break;
    default:
        break;
    }
    QString url = "http://192.168.16.251/cmdparse";
    m_Request->setUrl(url);
    //m_Request->setRawHeader("Content-Type", "application/form-data");

    QHttpMultiPart* multiPart = new QHttpMultiPart(QHttpMultiPart::FormDataType);
    QHttpPart textPart;
    //format
    textPart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"ReqUserName\""));
    QString user = "YWRtaW4=";
    textPart.setBody(user.toLatin1());
    QHttpPart textPart1;
    textPart1.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"ReqUserPwd\""));
    QString pwd = "YWRtaW4xMjM=";
    textPart1.setBody(pwd.toLatin1());
    QHttpPart textPart2;
    textPart2.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"CmdData\""));
    //QString data3 = "{\"Cmd\":\"ReqGetVideoParam\", \"wCmdId\": 40001090, \"Content\": {\"ChanNum\": 0,\"VideoParam\":{\"Luminance\":30,\"Contrast\":30,\"Hue\":30,\"Saturation\":30,\"ucHue\":30}}}";
    textPart2.setBody(data.toLatin1());
    multiPart->append(textPart);
    multiPart->append(textPart1);
    multiPart->append(textPart2);
    m_Reply = m_Manager->post(*m_Request, multiPart);
    QEventLoop eventLoop;
    QObject::connect(m_Reply, SIGNAL(finished()), &eventLoop, SLOT(quit()));
    eventLoop.exec(QEventLoop::ExcludeUserInputEvents);
    int status_code = m_Reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    QByteArray replyData = m_Reply->readAll();
    QJsonParseError json_error;
    QJsonDocument jsonDoc(QJsonDocument::fromJson(replyData, &json_error));
    if (json_error.error != QJsonParseError::NoError)
        return 0;
    return 1;
}

void HttpProperty::ClearAll()
{
    if (m_Request != NULL)
    {
        delete m_Request;
        m_Request = nullptr;
    }
    /*if (m_Reply != NULL)
    {
        delete m_Reply;
        m_Reply = nullptr;
    }*/
    /*  if (m_Manager != NULL)
      {
          delete m_Manager;
          m_Manager = nullptr;
      }*/
}

void HttpProperty::readyRead()
{
    QByteArray replyData = m_Reply->readAll();
    //解析json
    QJsonParseError json_error;
    QJsonDocument jsonDoc(QJsonDocument::fromJson(replyData, &json_error));
    if (json_error.error != QJsonParseError::NoError)
        return;
    QJsonObject rootObj = jsonDoc.object();
    QJsonObject  codeStr = rootObj.value("Content").toObject();
    QJsonObject VideoParam = codeStr.value("VideoParam").toObject();
    int Lumiance = VideoParam.value("Luminance").toInt();
    int Contrast = VideoParam.value("Contrast").toInt();
    int Saturation = VideoParam.value("Saturation").toInt();
    int Hue = VideoParam.value("Hue").toInt();
    int ucHue = VideoParam.value("ucHue").toInt();
}

void HttpProperty::on_finished(QNetworkReply* reply)
{
    int bb = 0;
}

void HttpProperty::slotError(QNetworkReply::NetworkError)
{
    int cc = 0;
}

void HttpProperty::slotSslErrors(const QList<QSslError>&)
{
    int dd = 0;
}
