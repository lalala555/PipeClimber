#include "reportloadthread.h"
#include "bugitem.h"
#include <QThread>
#include <QDebug>
#include <QDateTime>
#include "paintreport.h"
#include "SrodPipeVideoApi.h"
#include <QFileInfo>


ReportLoadThread::ReportLoadThread(QObject *parent) : QObject(parent)
{
    qRegisterMetaType<Srod::PipeVideo::Bug>("Srod::PipeVideo::Bug");
}
void ReportLoadThread::startAdd(QString image, void *p_user)
{
    m_mutex.lock();
    // qDebug()<<QThread::currentThreadId();
    if(p_user == nullptr)
    {
        return;
    }
    BugItem* obj = (BugItem*) p_user;
    // obj->InitData();

    // obj->InitText(&obj->m_BugInfo);
    QPixmap map (obj->m_dirpath + "/" + obj->m_currentpath);
    QPixmap aa = map.scaled(480,270,Qt::KeepAspectRatio,Qt::SmoothTransformation);
    emit AddFinished(aa,p_user);
    m_mutex.unlock();
    // ui->label->setPixmap(map.scaled(480,270));
    // ui->label->setScaledContents(true);
    // obj->SetValue(QPixmap(p_name.filePath()), p_name.fileName(), p_name.metadataChangeTime(),
    // QString("unknown"), p_name.fileName().split(".").at(0), p_name.size());
    //  emit SigAddImageFinish(obj,p_name);
}

void ReportLoadThread::startPainter(void *p_pp, void *p_user,int distance)
{
    m_mutex.lock();
    if(p_user == nullptr||p_pp == nullptr )
    {
        m_mutex.unlock();
        return;
    }
    PaintReport * pReport = (PaintReport *)p_pp;
    BugItem* item = (BugItem*) p_user;
    pReport->DrawMainPicByOrder(item->m_distance,distance,item->m_dirpath + "/" +item->m_currentpath,item->m_remark,item->m_fullcode,item->m_descripe,item->m_position);
    m_mutex.unlock();
}

void ReportLoadThread::startInsertDb1(QString m_Dbpath, QList<QString> imagepath)
{
    if(SROD_PV_InitDataService(2, m_Dbpath.toStdString().c_str()) == 0)
    {
        int aa =  SROD_PV_DeleteReport();
        for(QString path : imagepath)
        {
            //在db里面insert画好的报告
            QByteArray array1 = m_Dbpath.toLocal8Bit();
            QString pp =  QString::fromUtf8(path.toLocal8Bit());
            QByteArray array2 = pp.toLocal8Bit();

            int ret = SROD_PV_InsertReport(m_Dbpath.toStdString().c_str(), path.toStdString().c_str());
        }
        SROD_PV_UninitDataService();
    }
    emit AddDbFinished();
}

void ReportLoadThread::startCheck(QString m_Dbpath,Srod::PipeVideo::Bug &m_BugInfo)
{
    //原有
    QFileInfo DBfile(m_Dbpath);
    if(!DBfile.isFile())
        return ;
    int  dbType = 2;
    if(SROD_PV_InitDataService(dbType, m_Dbpath.toStdString().c_str()) == 0)
    {
        char buf[1024] = {0};
        char inBuf[1024] = {0};
        int len = 1024;
        int nRet;
        int tempLen = m_BugInfo.ByteSizeLong();
        m_BugInfo.SerializeToArray(inBuf, len);
        if(SROD_PV_QueryBug(dbType, m_BugInfo.image_id().c_str(), buf, &len) == 0)
            nRet = SROD_PV_UpdateBug(dbType, inBuf, tempLen);
        SROD_PV_UninitDataService();
    }
}

void ReportLoadThread::startReport(QList<BugItem *> list, void *p_paint)
{
    PaintReport * pReport = (PaintReport *)p_paint;
    if(pReport == nullptr || list.size() <= 0)
        return;
    int  i = 0;
    int t = 0;

    for(BugItem* item :list)
    {
        t++;
        item->GetReportData();
        int distance = 0 + i;

        pReport->DrawMainPicByOrder(item->m_distance,distance,item->m_dirpath + "/" +item->m_currentpath,item->m_remark,item->m_fullcode,item->m_descripe,item->m_position);

//        if(t%6 == 0 && t != 0)
//        {
//            int uu = t/6;
//            i = 1300*uu;
//        }
//        else
            i+= 288;
    }

    emit SigTest();
}

void ReportLoadThread::startCopy(QString m_Dbpath,QString m_NewDbPath)
{
    QFile file(m_NewDbPath);
    if(file.exists())
    {
        file.open(QIODevice::ReadWrite);
        // QFile::setPermissions(m_NewDbPath,QFileDevice::ReadOwner |QFileDevice::WriteOwner|QFileDevice::ExeOwner);
        QFile::remove(m_NewDbPath);
        file.remove();
    }
    // 根据选中的参数进行绘图
    //  先删除原来的报告

    //复制文件
    QFile::copy(m_Dbpath, m_NewDbPath);
    file.close();
}


