#ifndef REPORTLOADTHREAD_H
#define REPORTLOADTHREAD_H

#include <QObject>
#include <QPixmap>
#include <QMutex>
#include "SrodPipeVideoApi.h"
#include "SrodPipeVideoDefine.pb.h"
#include "bugitem.h"

class ReportLoadThread : public QObject
{
    Q_OBJECT
public:
    explicit ReportLoadThread(QObject *parent = nullptr);
public slots:
    void startAdd(QString image,void* p_user);

    void startPainter(void * p_pp, void *p_user, int distance);

    void startInsertDb1(QString m_Dbpath, QList<QString> imagepath);
    void startCheck(QString m_Dbpath, Srod::PipeVideo::Bug &m_BugInfo);
    void startReport(QList<BugItem*> list,void * p_paint);
    void startCopy(QString m_Dbpath, QString m_NewDbPath);

signals:
    void AddFinished(QPixmap map,void* p_puser);
    void AddDbFinished();
    void SigUpdateBug();
    void SigTest();
private:
    QMutex m_mutex;
};

#endif // REPORTLOADTHREAD_H
