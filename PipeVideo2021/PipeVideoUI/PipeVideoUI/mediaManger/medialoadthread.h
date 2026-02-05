#ifndef MEDIALOADTHREAD_H
#define MEDIALOADTHREAD_H

#include <QObject>
#include <QFileInfoList>
#include <QFileInfo>
#include <QWidget>
#include <qmutex.h>
#include "mediaitem.h"


class MediaLoadThread : public QObject
{
    Q_OBJECT
public:
    MediaLoadThread(QWidget *p_parent = nullptr);
    void CloseTread();

public slots:
    void AddVideoItem(const QFileInfo &p_name, void* p_user);
    void AddVideoItemAgain(QPixmap *p_pix, const QFileInfo &p_name, void* p_user);
    void AddImageItem(const QFileInfo &p_name, void* p_user);

signals:
    void SigVideoItem(QPixmap* p_pix, quint64 p_dura);
    void SigAddVideoFinish(mediaItem* currentitem,QPixmap* p_pix,QFileInfo p_name);
    void SigAddImageFinish(mediaItem* currentitem,QFileInfo p_name,QPixmap map);


private:
    QWidget *m_parent;
    QMutex m_Mutex;
    bool m_Close;

};

#endif // MEDIALOADTHREAD_H
