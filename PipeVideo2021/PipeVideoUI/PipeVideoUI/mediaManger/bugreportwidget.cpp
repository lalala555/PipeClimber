#include "bugreportwidget.h"
#include "ui_bugreportwidget.h"
#include "bugitem.h"
#include "SrodPipeVideoApi.h"
#include "SrodPipeVideoDefine.pb.h"
#include "PBSerializer.h"
#include <QFileInfo>
#include <QDir>
#include "paintreport.h"
#include "include/lrreportengine.h"
#include "QtSql/QSqlDatabase"
#include "warningdialog.h"
#include "common.h"
#include "waitdialog.h"
#include <QDateTime>
#include <QDebug>
#include "warningdialog.h"


BugReportWidget::BugReportWidget(QString &Dbpath, QPixmap *pix, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::BugReportWidget)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground, true);
    LoadStyleSheet(this, ":/uistyle/media/bugreport.qss");
    qRegisterMetaType<Srod::PipeVideo::Bug>("Srod::PipeVideo::Bug");
    qRegisterMetaType<QList<BugItem*>>("QList<BugItem*>");
    Srod::PipeVideo::PVConfig m_SystemCfg;
    char strCfg[2048] = { 0 };
    int len = 2048;
    //加载系统配置
    SROD_PV_LoadConfig(strCfg, &len);
    PBSerializer<Srod::PipeVideo::PVConfig>::ParseFromArray(m_SystemCfg, strCfg, len);

    m_unit = QString::fromStdString(m_SystemCfg.meter_unit());
    m_Dbpath = Dbpath;
    //m_ImagepathList = imagepathList;
    m_ImagepathList.clear();
    QPixmap pix1 = pix->scaled(1920,1080,Qt::KeepAspectRatio, Qt::SmoothTransformation);
    //设置视频的第一帧
    if(pix != nullptr)
    {
        ui->ImageLab->setPixmap(pix1);
        ui->ImageLab->setScaledContents(true);
    }
    //排序数据库里面的记米
    if (SROD_PV_InitDataService(2, m_Dbpath.toStdString().c_str()) != 0)
        return;
    char buf[204800] = {0};
    int len1 = 204800;
    Srod::PipeVideo::BugList temp;

    if (SROD_PV_SortBug(2, buf, &len1) != 0)
        return;

    if (PBSerializer<Srod::PipeVideo::BugList>::ParseFromArray(temp, buf, len1) != 0)
        return;

    //拼接图片路径
    QFileInfo info(m_Dbpath);
    dirpath = info.dir().path();
    m_PipeLength = 0;
    //读取数据库
    ReadBug(m_ImagepathList,temp);
    m_ThreadObj = new ReportLoadThread();
    m_Thread = new QThread(this);
    m_ThreadObj->moveToThread(m_Thread);
    connect(this,&BugReportWidget::SigStartThread,m_ThreadObj,&ReportLoadThread::startAdd);
    connect(m_ThreadObj,&ReportLoadThread::AddFinished,this,&BugReportWidget::SlotSetImg);
    m_Thread->start();
    int i = 0;
    int half = m_ImagepathList.size() / 2;
    if(m_ImagepathList.size() %2 != 0)
        half+=1;
    int startIndex = m_ImagepathList.size() - half; // 后半部分的起始索引

    // 取出后半部分
    halfList = m_ImagepathList.mid(startIndex);
    // 计算要保留的元素数量
    int toKeep = m_ImagepathList.size() / 2;

    // 丢弃从toKeep到列表末尾的所有元素
    m_ImagepathList.erase(m_ImagepathList.begin() + toKeep, m_ImagepathList.end());
    for(QString imagepath:m_ImagepathList)
    {
        BugItem *delegate = new BugItem(imagepath,dirpath, m_DefectInfo,this);
        QListWidgetItem *item = new QListWidgetItem();
       // connect(m_ThreadObj,&ReportLoadThread::AddFinished,delegate,&BugItem::SlotSetImg);
        emit SigStartThread(imagepath,(void*)delegate);
        item->setSizeHint(QSize(1141, 800));

        ui->listWidget->addItem(item);
        ui->listWidget->setItemWidget(item, delegate);
        connect(this,&BugReportWidget::SigAllCheckChanged,delegate,&BugItem::SlotCheckChanged);
        connect(this,&BugReportWidget::SigUpdateBug,delegate,&BugItem::SlotGetText);
        connect(m_ThreadObj,&ReportLoadThread::SigUpdateBug,delegate,&BugItem::SlotGetText);
        connect(delegate,&BugItem::SigSetBug,this,&BugReportWidget::SlotSetBug);
        connect(delegate,&BugItem::SigSetCheck,this,&BugReportWidget::SlotSetCheck);

        //  m_ImagepathList.removeOne(imagepath);
        m_BugItemList.append(delegate);
    }
    //默认全选
    //   ui->AllCheck->setCheckState(Qt::CheckState::Checked);
    timer = new QTimer(this);
    QTimer *ptimer = new QTimer(this);
    ptimer->setSingleShot(true);
    ptimer->start(100);
    connect(ptimer,&QTimer::timeout,[&](){
        for(QString imagepath:halfList)
        {
            BugItem *delegate = new BugItem(imagepath,dirpath, m_DefectInfo,this);
            QListWidgetItem *item = new QListWidgetItem();
            emit SigStartThread(imagepath,(void*)delegate);
            item->setSizeHint(QSize(1141, 800));

            ui->listWidget->addItem(item);
            ui->listWidget->setItemWidget(item, delegate);
            connect(this,&BugReportWidget::SigAllCheckChanged,delegate,&BugItem::SlotCheckChanged);
            connect(this,&BugReportWidget::SigUpdateBug,delegate,&BugItem::SlotGetText);
            connect(m_ThreadObj,&ReportLoadThread::SigUpdateBug,delegate,&BugItem::SlotGetText);
            connect(delegate,&BugItem::SigSetBug,this,&BugReportWidget::SlotSetBug);
            connect(delegate,&BugItem::SigSetCheck,this,&BugReportWidget::SlotSetCheck);
            // connect(m_ThreadObj,&ReportLoadThread::AddFinished,delegate,&BugItem::SlotSetImg);
            m_BugItemList.append(delegate);
        }
        ui->AllCheck->setCheckState(Qt::CheckState::Checked);
    });
}

BugReportWidget::~BugReportWidget()
{
    if (m_Thread != nullptr)
    {
        m_Thread->quit();
        m_Thread->wait();
        m_Thread = nullptr;
    }
    m_ThreadObj = nullptr;
    delete ui;
}

int BugReportWidget::ReadBug(QStringList &imagepathList, Srod::PipeVideo::BugList temp)
{
    int  dbType = 2;
    if(SROD_PV_InitDataService(dbType, m_Dbpath.toStdString().c_str()) == 0)
    {
        char buf[1024] = {0};
        int len = 1024;
        //读取task信息
        int ret = SROD_PV_QueryTitle( buf, &len);
        PBSerializer<Srod::PipeVideo::Title>::ParseFromArray(m_TaskInfo, buf, len);
        if(ret != 0)
            return ret;
        InitUI();
        //        for(QString imagepath:imagepathList)
        //        {
        //            char buf[1024] = {0};
        //            int len = 1024;
        //            m_BugInfo.Clear();
        //            int ret = SROD_PV_QueryBug(dbType, imagepath.toStdString().c_str(), buf, &len);
        //            if(ret != 0)
        //                return ret;
        //            PBSerializer<Srod::PipeVideo::Bug>::ParseFromArray(m_BugInfo, buf, len);
        //            m_DefectInfo.insert(imagepath,m_BugInfo);
        //        }
        int BugCnt = temp.bugs_size();
        //    SROD_PV_DeleteBug(3,"tt");
        //        char buf1[1024] = {0};
        //        char inBuf[1024] = {0};
        //        int len1 = 1024;
        //        int nRet;
        for(int i = 0; i < BugCnt;i++)
        {
            Srod::PipeVideo::Bug BugInfo = temp.bugs(i);
            m_BugInfo = BugInfo;
            // QString path =QString::fromStdString(BugInfo.image_path())+ "\\" + QString::fromStdString(BugInfo.image_id());
            QString path =  QString::fromStdString(BugInfo.image_id());
            m_DefectInfo.insert(path,m_BugInfo);
            imagepathList.append(path);


            //            int tempLen = BugInfo.ByteSizeLong();
            //            BugInfo.SerializeToArray(inBuf, len1);
            //            if(SROD_PV_QueryBug(dbType, BugInfo.image_id().c_str(), buf1, &len1) == 0)
            //                nRet = SROD_PV_UpdateBug(dbType, inBuf, tempLen);
            //            else
            //                nRet = SROD_PV_InsertBug(dbType, inBuf, tempLen);
        }

        SROD_PV_UninitDataService();
    }
    return 0;
}

void BugReportWidget::InitUI()
{
    QString mp4file = m_Dbpath;//.replace(".db",".mp4");
    mp4file.replace(".db",".mp4");
    ui->NameLab->setText(GetValues(m_TaskInfo.videoname().c_str()));
    ui->PathLab->setText(mp4file);
    ui->LengthLab->setText(GetValues(QString::number(m_TaskInfo.pipe_length(), 'f', 2)));
    ui->RadiusLab->setText(GetValues(QString::number(m_TaskInfo.pipe_diameter(),'f',2)));
    ui->MaterialLab->setText(GetValues(m_TaskInfo.pipe_matrial().c_str()));
    ui->PipeSlicerLab->setText(GetValues(m_TaskInfo.pipe_type().c_str()));
    ui->PosLab->setText(GetValues(m_TaskInfo.inspect_location().c_str()));
    ui->TopNumLab->setText(GetValues(m_TaskInfo.start_manhole_code().c_str()));
    ui->BomNumLab->setText(GetValues(m_TaskInfo.end_manhole_code() .c_str()));
    ui->DirectionLab->setText(GetValues(m_TaskInfo.inspect_direction().c_str()));
    ui->PathLab->setToolTip(ui->PathLab->text());
    m_PipeLength = GetValues(QString::number(m_TaskInfo.pipe_length(), 'f', 2)).toDouble();
    int number = m_PipeLength/5;
    m_PipeLength = (number+1)*5;
}

void BugReportWidget::GetCheckedItem(QList<BugItem*> BugItemList)
{
    for(BugItem *item :BugItemList)
    {
        bool ischeck =  item->GetCheckState();
        if(!ischeck)
        {
            //  m_BugItemList.removeOne(item);
            QString name = item->GetBugName();
            //删除未选中的bug
            QFileInfo dbInfo(m_NewDbPath);
            if(!dbInfo.isFile())
                return ;
            int dbType = 2;

            if(SROD_PV_InitDataService(dbType, m_NewDbPath.toStdString().c_str()) == 0)
            {
                SROD_PV_DeleteBug(dbType, name.toStdString().c_str());
                SROD_PV_UninitDataService();
            }
        }
        //获得选择bug的距离，图片路径，备注
    }
}

void BugReportWidget::GetCheckedItemNew()
{
    for(BugItem *item :m_BugItemList)
    {
        bool ischeck =  item->GetCheckState();
        if(!ischeck)
        {
            m_BugItemList.removeOne(item);
        }
        //获得选择bug的距离，图片路径，备注
    }
}

void BugReportWidget::ReportPaint(PaintReport *report)
{
    for(BugItem* item :m_BugItemList)
    {
        report->DrawMainPic(item->m_distance,item->m_dirpath + "/" +item->m_currentpath,item->m_remark);
    }
    report->CopyPic();
}

QString BugReportWidget::GetValues(QString text)
{
    int index =  text.indexOf(":");
    QString right = text.right(text.size() - index - 1);
    return right;
}

void BugReportWidget::showTitle()
{
    WarningDialog *pDlg = new WarningDialog(this);
    pDlg->setWindowFlags(pDlg->windowFlags() | Qt::WindowStaysOnTopHint);
    pDlg->SetBody("Report Being Generated...");
    pDlg->SetTitle("Prompt");
    pDlg->show();
}

void BugReportWidget::on_CloseBtn_clicked()
{ 
    this->close();
}

void BugReportWidget::on_SaveBtn_clicked()
{
    if(m_BugItemList.size() == 0)
    {
        WarningDialog pDlg;
        pDlg.setWindowFlags(pDlg.windowFlags() | Qt::WindowStaysOnTopHint);
        pDlg.SetBody("No Defect!");
        pDlg.SetTitle("Tip");
        pDlg.exec();
        return;
    }
    QEventLoop eventLoop;

    timer->setSingleShot(true);
    timer->start(100);
    WaitDialog*m_WaitDialog = new WaitDialog(this);
    m_WaitDialog->set_text("Report Being Generated...");
    m_WaitDialog->set_btn_cancel(false);
    m_WaitDialog->show();
    connect(timer, SIGNAL(timeout()), &eventLoop, SLOT(quit()));
    eventLoop.exec();

    connect(this,&BugReportWidget::SigReport,m_ThreadObj,&ReportLoadThread::startPainter);
    connect(this,&BugReportWidget::SigInsertDb,m_ThreadObj,&ReportLoadThread::startInsertDb1,Qt::BlockingQueuedConnection);
    connect(this,&BugReportWidget::SigCheck,m_ThreadObj,&ReportLoadThread::startCheck);
    connect(this,&BugReportWidget::SigStartReport,m_ThreadObj,&ReportLoadThread::startReport);
    connect(this,&BugReportWidget::SigCopy,m_ThreadObj,&ReportLoadThread::startCopy);
    connect(m_Thread,&QThread::finished,m_ThreadObj,&ReportLoadThread::deleteLater);    // 退出后释放TestObject对象资源
    connect(m_Thread,&QThread::finished,m_Thread,&QThread::deleteLater);    // 退出后释放QThread对象资源

    //  m_Thread->start();
    //如果有修改
    emit SigUpdateBug();
    //在这里生成报告
    PaintReport *pReport ;
    QList<BugItem*> BugItemList  = m_BugItemList;
    if(ui->AllCheck->checkState() != Qt::CheckState::Checked)
        GetCheckedItemNew();

    pReport = new PaintReport(m_PipeLength,m_BugItemList.size(),m_unit,45,this);
    int  i = 0;
    int t = 0;

    QEventLoop loop;
    emit  SigStartReport(m_BugItemList,(void*) pReport);
    connect(m_ThreadObj, &ReportLoadThread::SigTest, &loop, &QEventLoop::quit);


    loop.exec(); // 阻塞等待子线程发出finished信号
    //    for(BugItem* item :m_BugItemList)
    //    {
    //         t++;
    //        item->GetReportData();
    //        int distance = 0 + i;
    //     //   if(t%7 == 0 && t != 0)
    //           // distance += 8;
    //    //    if(t == 175)
    //          //  int df = 0;
    //         qint64 time2 = QDateTime::currentDateTime().toMSecsSinceEpoch();
    //      //   if(t%2 != 0)
    //             emit  SigReport((void *)pReport,(void*)item,distance);
    //      //   else
    //            //  pReport->DrawMainPicByOrder(item->m_distance,distance,item->m_dirpath + "/" +item->m_currentpath,item->m_remark,item->m_fullcode,item->m_descripe,item->m_position);

    //      //  pReport->DrawMainPicByOrder(item->m_distance,distance,item->m_dirpath + "/" +item->m_currentpath,item->m_remark,item->m_fullcode,item->m_descripe,item->m_position);
    //         qint64 time3 = QDateTime::currentDateTime().toMSecsSinceEpoch();
    //         //  qDebug() <<" **** DrawMainPicByOrder cost " << time3 - time2;
    //        if(t%9 == 0 && t != 0)
    //        {
    //         //  i += 144-7;
    //        int uu = t/9;
    //        i = 1300*uu;
    //        }
    //        else
    //      //  if(t==6)
    //          // i += 186+ 8;
    //     //  else
    //            i+= 144;

    //    }
    //    qint64 time11 = QDateTime::currentDateTime().toMSecsSinceEpoch();
    //      qDebug() <<" **** DrawMainPicByOrder cost " << time11 - time12;
    pReport->CopyPic();
    // QEventLoop eventLoop1;
    //   connect(m_ThreadObj, SIGNAL(AddDbFinished()), this, SLOT(quit()));

    //  eventLoop1.exec();
    QList<QString> imagepath = pReport->GetImagePath();
    emit SigInsertDb(m_Dbpath,imagepath);
    //    if(SROD_PV_InitDataService(2, m_Dbpath.toStdString().c_str()) == 0)
    //    {
    //        int aa =  SROD_PV_DeleteReport();
    //        QList<QString> imagepath = pReport->GetImagePath();
    //        for(QString path : imagepath)
    //        {
    //            //在db里面insert画好的报告
    //            QByteArray array1 = m_Dbpath.toLocal8Bit();
    //            QString pp =  QString::fromUtf8(path.toLocal8Bit());
    //            QByteArray array2 = pp.toLocal8Bit();

    //            int ret = SROD_PV_InsertReport(m_Dbpath.toStdString().c_str(), path.toStdString().c_str());
    //        }
    //        SROD_PV_UninitDataService();
    //    }
    //    qint64 time13 = QDateTime::currentDateTime().toMSecsSinceEpoch();
    //      qDebug() <<" **** SROD_PV_InitDataService cost " << time13 - time14;

    // 当前路径
    QString currentpath = QCoreApplication::applicationDirPath();
    m_NewDbPath = currentpath  + "/123.db";
    emit SigCopy(m_Dbpath,m_NewDbPath);
    //然后复制db到exe所在目录，首先判断123.db是否存在，存在先删除
    //        QFile file(m_NewDbPath);
    //        if(file.exists())
    //        {
    //            file.open(QIODevice::ReadWrite);
    //            // QFile::setPermissions(m_NewDbPath,QFileDevice::ReadOwner |QFileDevice::WriteOwner|QFileDevice::ExeOwner);
    //            QFile::remove(m_NewDbPath);
    //            file.remove();
    //        }
    //        // 根据选中的参数进行绘图
    //        //  先删除原来的报告

    //        //复制文件
    //        QFile::copy(m_Dbpath, m_NewDbPath);
    //        file.close();
    if(ui->AllCheck->checkState() != Qt::CheckState::Checked)
        GetCheckedItem(BugItemList);
    LimeReport::ReportEngine *report;

    report= new LimeReport::ReportEngine(this);
    //  report->setPrintVisible(false);
    //  report->setShowProgressDialog(true);
    //读取报告模板
    QString xmlpath = "";
    if(m_unit.contains("m"))
        xmlpath = currentpath + "/dialogDemo.lrxml";
    else
        xmlpath = currentpath + "/dialogDemo1.lrxml";

    report->loadFromFile(xmlpath);
    //预览
    m_WaitDialog->close();
    delete m_WaitDialog;
    m_WaitDialog = nullptr;
//        ss->close();
//        delete ss;
//        ss = nullptr;
    report->previewReport();


    this->close();
}

void BugReportWidget::on_CancelBtn_clicked()
{
    close();
}

void BugReportWidget::on_AllCheck_stateChanged(int arg1)
{
    if(arg1 == 0)
    {
        emit SigAllCheckChanged(false);
    }
    if(arg1== 2)
    {
        emit SigAllCheckChanged(true);
    }
}

void BugReportWidget::SlotSetBug(Srod::PipeVideo::Bug &m_BugInfo)
{
    //原有
    //    QFileInfo DBfile(m_Dbpath);
    //    if(!DBfile.isFile())
    //        return ;
    //      int  dbType = 2;
    //    if(SROD_PV_InitDataService(dbType, m_Dbpath.toStdString().c_str()) == 0)
    //    {
    //        char buf[1024] = {0};
    //        char inBuf[1024] = {0};
    //        int len = 1024;
    //        int nRet;
    //        int tempLen = m_BugInfo.ByteSizeLong();
    //        m_BugInfo.SerializeToArray(inBuf, len);
    //        if(SROD_PV_QueryBug(dbType, m_BugInfo.image_id().c_str(), buf, &len) == 0)
    //            nRet = SROD_PV_UpdateBug(dbType, inBuf, tempLen);
    //        SROD_PV_UninitDataService();
    //    }
    emit SigCheck(m_Dbpath,m_BugInfo);
}

void BugReportWidget::SlotSetCheck(bool state)
{
    int i = 0;
    for(BugItem* item :m_BugItemList)
    {
        if(item->checkstate)
            i +=1;
    }
    if(m_BugItemList.size() == i)
    {
        ui->AllCheck->setCheckState(Qt::CheckState::Checked);
    }
    else if(i == 0)
    {
        ui->AllCheck->setCheckState(Qt::CheckState::Unchecked);
    }
    else
    {
        ui->AllCheck->setCheckState(Qt::CheckState::PartiallyChecked);
    }
}

void BugReportWidget::Finished()
{

}

void BugReportWidget::Test()
{
    //当前路径
    // qint64 time9 = QDateTime::currentDateTime().toMSecsSinceEpoch();
    //    QString currentpath = QCoreApplication::applicationDirPath();
    //    m_NewDbPath = currentpath  + "/123.db";
    //    //  m_NewDbPath ="./123.db";
    //    //然后复制db到exe所在目录，首先判断123.db是否存在，存在先删除
    //    QFile file(m_NewDbPath);
    //    if(file.exists())
    //    {
    //        file.open(QIODevice::ReadWrite);
    //        // QFile::setPermissions(m_NewDbPath,QFileDevice::ReadOwner |QFileDevice::WriteOwner|QFileDevice::ExeOwner);
    //        QFile::remove(m_NewDbPath);
    //        file.remove();
    //    }
    //    // 根据选中的参数进行绘图
    //    //  先删除原来的报告

    //    //复制文件
    //    QFile::copy(m_Dbpath, m_NewDbPath);
    //    file.close();
    //    if(ui->AllCheck->checkState() != Qt::CheckState::Checked)
    //      //  GetCheckedItem(BugItemList);
    //    LimeReport::ReportEngine *report = new LimeReport::ReportEngine(this);
    //   //  report->setShowProgressDialog(true);
    //    //读取报告模板
    //    QString xmlpath = "";
    //    if(m_unit.contains("m"))
    //        xmlpath = currentpath + "/dialogDemo.lrxml";
    //    else
    //        xmlpath = currentpath + "/dialogDemo1.lrxml";

    //    report->loadFromFile(xmlpath);
    //    qint64 time10 = QDateTime::currentDateTime().toMSecsSinceEpoch();
    //     qDebug() <<" **** previewReport cost " << time10 - time9;
    //    report->previewReport();

}

void BugReportWidget::SlotSetImg(QPixmap map, void *p_puser)
{
    if(p_puser == nullptr)
    {
        return;
    }
    BugItem* obj = (BugItem*) p_puser;
    obj->SlotSetImg(map);
}
