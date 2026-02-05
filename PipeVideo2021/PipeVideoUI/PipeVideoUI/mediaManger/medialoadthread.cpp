#include "medialoadthread.h"
#include "SrodPipeVideoApi.h"
#include "SrodPlayerApi.h"
#include <QtDebug>
#include <QListWidgetItem>

MediaLoadThread::MediaLoadThread(QWidget *p_parent)
{
    qRegisterMetaType<QFileInfoList>("QFileInfoList");
    m_parent = p_parent;
    m_Close = false;
}

void MediaLoadThread::CloseTread()
{
    m_Mutex.lock();
    m_Close = true;
    m_Mutex.unlock();
}

void MediaLoadThread::AddVideoItem(const QFileInfo &p_name, void* p_user)
{
    m_Mutex.lock();
    if(p_user == nullptr || m_Close)
    {
        m_Mutex.unlock();
        return;
    }
    long long dura = 0;
    int width = 1920;
    int height = 1080;
    //500W会需要
   // int ret1 = SROD_Player_GetSize(p_name.filePath().toStdString().c_str(),width,height);
    QImage image = QImage(width, height, QImage::Format_RGBA8888);
    int ret = SROD_Player_GetDuration(p_name.filePath().toStdString().c_str(), &dura, (uint8_t*)image.bits());
    if(dura < 0)
        dura = 0;
    QImage newimage =  image.scaled(96,54,Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QPixmap* p_pix = new QPixmap(QPixmap::fromImage(newimage));
//    QPixmap ppp = QPixmap::fromImage(image);
    mediaItem* obj = (mediaItem*) p_user;
   // obj->SetValue(p_pix, p_name.fileName(), p_name.metadataChangeTime(),
                  //QString("unknown"), p_name.fileName().split(".").at(0), p_name.size());
   emit SigVideoItem(p_pix, dura);
   emit SigAddVideoFinish(obj,p_pix,p_name);
    m_Mutex.unlock();
}

void MediaLoadThread::AddVideoItemAgain(QPixmap *p_pix, const QFileInfo &p_name, void *p_user)
{
    m_Mutex.lock();
    if(p_user == nullptr || m_Close)
    {
        m_Mutex.unlock();
        return;
    }
    mediaItem* obj = (mediaItem*) p_user;
 //  obj->SetValue(p_pix, p_name.fileName(), p_name.metadataChangeTime(),
               //   QString("unknown"), p_name.fileName().split(".").at(0), p_name.size());
   emit SigAddVideoFinish(obj,p_pix,p_name);
    m_Mutex.unlock();
}

void MediaLoadThread::AddImageItem(const QFileInfo &p_name, void* p_user)
{
    m_Mutex.lock();
    if(p_user == nullptr || m_Close)
    {
        m_Mutex.unlock();
        return;
    }
    mediaItem* obj = (mediaItem*) p_user;
   // obj->SetValue(QPixmap(p_name.filePath()), p_name.fileName(), p_name.metadataChangeTime(),
                  //  QString("unknown"), p_name.fileName().split(".").at(0), p_name.size());
    QPixmap image(p_name.filePath());
    QPixmap newimage =  image.scaled(96,54);
     emit SigAddImageFinish(obj,p_name,newimage);
    m_Mutex.unlock();
}


