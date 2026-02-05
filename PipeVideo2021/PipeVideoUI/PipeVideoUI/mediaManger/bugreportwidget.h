#ifndef BUGREPORTWIDGET_H
#define BUGREPORTWIDGET_H

#include <QDialog>
#include "SrodPlaybackDefine.pb.h"
#include "SrodPipeVideoDefine.pb.h"
#include <QMap>
#include "bugitem.h"
#include "paintreport.h"
#include "setting/settingdialog.h"
#include "reportloadthread.h"
#include <QThread>

namespace Ui {
class BugReportWidget;
}

class BugReportWidget : public QDialog
{
    Q_OBJECT

public:
    explicit BugReportWidget(QString &Dbpath,QPixmap * pix,QWidget *parent = nullptr);
    ~BugReportWidget();
private:
    int ReadBug(QStringList &imagepathList, Srod::PipeVideo::BugList temp);
    void InitUI();
    void GetCheckedItem(QList<BugItem *> BugItemList);
    void GetCheckedItemNew();
    void ReportPaint(PaintReport * report);
    //去除冒号
    QString GetValues(QString text);
    void showTitle();
private slots:
    void on_CloseBtn_clicked();
    void on_SaveBtn_clicked();
    void on_CancelBtn_clicked();
    //全选复选框
    void on_AllCheck_stateChanged(int arg1);
    //修改bug
    void SlotSetBug(Srod::PipeVideo::Bug &m_BugInfo);
    //改变复选框
    void SlotSetCheck(bool state);
public slots:
    void Finished();
    void Test();
    void SlotSetImg(QPixmap map,void* p_puser);

signals:
    void SigAllCheckChanged(bool arg);
    void SigUpdateBug();
    void SigStartThread(QString  imageList,void* p_user);
    void SigReport(void*p_pp,void * p_user,int distance);
    void SigInsertDb(QString p_db, QList<QString> imagepath);
    void SigCheck(QString p_db,Srod::PipeVideo::Bug &m_BugInfo);
    void SigStartReport(QList<BugItem*> list,void * p_paint);
    void SigCopy(QString m_Dbpath,QString currentpath);
private:
    Ui::BugReportWidget *ui;
    QString m_Dbpath;
    QStringList m_ImagepathList;
    Srod::PipeVideo::Bug m_BugInfo;
    Srod::PipeVideo::Title m_TaskInfo;
    QMap<QString,Srod::PipeVideo::Bug> m_DefectInfo;
    QList<BugItem*> m_BugItemList;
    QString m_NewDbPath;
    double m_PipeLength;  //管道长度
    QString m_unit;
     QTimer * timer;
     ReportLoadThread *m_ThreadObj;
     QThread *m_Thread;
     QStringList halfList;
     QString dirpath;
};

#endif // BUGREPORTWIDGET_H
