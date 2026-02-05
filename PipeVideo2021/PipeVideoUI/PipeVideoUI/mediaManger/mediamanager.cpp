#include "mediamanager.h"
#include "ui_mediamanager.h"
#include <QCheckBox>
#include <QLabel>
#include <QDir>
#include <QPixmap>
#include <QDebug>
#include "playerdialog.h"
#include "photoeditor.h"
#include "SrodPipeVideoApi.h"
#include "SrodPlayerApi.h"
#include "warningdialog.h"
#include <QDateTime>
#include <list>
#include "common.h"
#include <QStandardItemModel>
#include "PBSerializer.h"
//#include "QtConcurrent/QtConcurrentRun"




/*无论是使用单线程还是多线程添加媒体信息, 退出销毁资源时都会有概率出现QT断言
ASSERT failure in : "QObject with accessible interface deleted, where interface not in cache!",
 file accessible\qaccessiblecache.cpp, line 137 问题*/

MediaManager::MediaManager(QString p_path, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MediaManager),
    m_pResetTimer(nullptr),
    m_phoneEditor(nullptr),
    m_player(nullptr)

    //m_ImageFinishCnt(0),
    //m_VideoFinishCnt(0),
    //m_QuitTimer(nullptr)
{
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground, true);
    ui->setupUi(this);
    LoadStyleSheet(this, ":/uistyle/media/mediamanger.qss");
    m_PixList.clear();
    m_VideoDuraList.clear();
    ui->SortWayComboBox->setCurrentIndex(0);
    ui->VideoSortWayCBox->setCurrentIndex(0);
    ui->VideoSortWayCBox->setToolTip(ui->VideoSortWayCBox->currentText());
    ui->SortWayComboBox->setToolTip(ui->SortWayComboBox->currentText());

    m_MediaLoadObj = nullptr;
    m_LoadThread = nullptr;
    m_MediaLoadObj = new MediaLoadThread();
    m_LoadThread = new QThread(this);

    connect(m_LoadThread, &QThread::finished, m_MediaLoadObj, &QObject::deleteLater);
    connect(this, &MediaManager::SigAddVideoItem, m_MediaLoadObj, &MediaLoadThread::AddVideoItem);
    connect(m_MediaLoadObj, &MediaLoadThread::SigVideoItem, this, &MediaManager::SlotSetVideoItem);
    connect(this, &MediaManager::SigAddImageItem, m_MediaLoadObj, &MediaLoadThread::AddImageItem);
    connect(this, &MediaManager::SigAddVideoItemAgain, m_MediaLoadObj, &MediaLoadThread::AddVideoItemAgain);
    m_MediaLoadObj->moveToThread(m_LoadThread);
    m_LoadThread->start();

    m_ImageSortWay = 0;
    m_VideoSortWay = 0;
    m_ImageSearch = "";
    m_VideoSearch = "";
    m_ImageCalendar = "";
    m_VideoCalendar = "";
    qint64 time = QDateTime::currentDateTime().toMSecsSinceEpoch();
    on_SwitchVideoDataBtn_clicked(true);
    connect(m_MediaLoadObj, &MediaLoadThread::SigAddVideoFinish, this, &MediaManager::SlotAddVideoFinish);
    connect(m_MediaLoadObj, &MediaLoadThread::SigAddImageFinish, this, &MediaManager::SlotAddImageFinish);
    // connect(this, &MediaManager::SigAddVideoFinish, this, &MediaManager::SlotAddVideoFinish);
     //connect(this, &MediaManager::SigAddImageFinish, this, &MediaManager::SlotAddImageFinish);
    m_RootPath = p_path;
    LoadPath(p_path);
    qint64 time1 = QDateTime::currentDateTime().toMSecsSinceEpoch();
     qDebug() <<" **** load " << time1 - time;
    SortFileList(0);
    qint64 time2 = QDateTime::currentDateTime().toMSecsSinceEpoch();
    qDebug() <<" **** sort " << time2 - time;
    InitUi();
   qint64 time3 = QDateTime::currentDateTime().toMSecsSinceEpoch();
   qDebug() <<" **** add " << time3 - time;

//    LoadStyleSheet(this, ":/uistyle/media/mediamanger.qss");
//       m_PixList.clear();
//       m_VideoDuraList.clear();
//       m_MediaLoadObj = new MediaLoadThread(this);
//       m_LoadThread = new QThread();
//       connect(m_LoadThread, &QThread::finished, m_MediaLoadObj, &QObject::deleteLater);
//       connect(this, &MediaManager::SigAddVideoItem, m_MediaLoadObj, &MediaLoadThread::AddVideoItem);
//       connect(m_MediaLoadObj, &MediaLoadThread::SigVideoItem, this, &MediaManager::SlotSetVideoItem);
//       connect(this, &MediaManager::SigAddImageItem, m_MediaLoadObj, &MediaLoadThread::AddImageItem);
//       connect(this, &MediaManager::SigAddVideoItemAgain, m_MediaLoadObj, &MediaLoadThread::AddVideoItemAgain);

//       m_MediaLoadObj->moveToThread(m_LoadThread);
//       m_LoadThread->start();

//       LoadPath(p_path);
//       InitUi();
//       on_SwitchVideoDataBtn_clicked(true);
}

MediaManager::~MediaManager()
{
    m_MediaLoadObj->CloseTread();
    if (m_LoadThread != nullptr)
    {
        m_LoadThread->quit();
        m_LoadThread->wait();
        m_LoadThread = nullptr;
    }
    m_MediaLoadObj = nullptr;
    delete ui;
}

void MediaManager::SetDefectInfo(QString p_language, QString p_standard)
{
    m_Language = p_language;
    m_Standard = p_standard;
    if(m_Language == "en")
    {
        ui->calendarWidget->setLocale(QLocale::English);
    }
}

void MediaManager::keyPressEvent(QKeyEvent *p_event)
{
    switch(p_event->key())
    {
    case Qt::Key_Escape:
    case Qt::Key_Enter:
        break;
    default:
        QDialog::keyPressEvent(p_event);
    }
}

void MediaManager::SlotSetVideoItem(QPixmap* p_pix, quint64 p_dura)
{
    m_PixList.append(p_pix);
    m_VideoDuraList.append(p_dura);
    //需要在线程处理完之后加载qss
  //  LoadStyleSheet(this, ":/uistyle/media/mediamanager.qss");
}
void MediaManager::SlotVideoButtonOn(int p_Row, int p_Btn, QString p_name)
{
    ui->VideoDataList->setCurrentRow(p_Row);
    QFileInfo currInfo(m_VideoList.at(p_Row));
    if(p_Btn == CHECKBTN)
    {
        if(m_VideoDuraList.at(p_Row) == 0 && p_name.contains(".mp4"))
        {
            WarningDialog warn(this);
            warn.SetTitle(tr("提示"));
            warn.SetBody(tr("视频文件已损坏，请更换资源播放"));
            int rec = warn.exec();
            if(rec == QDialog::Accepted || rec == QDialog::Rejected)
                return;
        }
        PlayerDialog playerDlg(m_VideoList, p_name, &m_PixList, &m_VideoDuraList,p_Row);
        connect(&playerDlg,&PlayerDialog::SigRecordCrop,this,&MediaManager::SlotAddImage);
        playerDlg.SetDefectInfo(m_Language, m_Standard);
        if(playerDlg.exec() == QDialog::Rejected)
        {
            return;
        }

//        m_player = new PlayerDialog(m_VideoList, p_name, &m_PixList, &m_VideoDuraList);
//        connect(m_player,&PlayerDialog::SigRecordCrop,this,&MediaManager::SlotAddImage);
//        m_player->SetDefectInfo(m_Language, m_Standard);
//       if(m_player->exec() == QDialog::Rejected)
//       {
//           return;
//       }
//        QFileInfoList* pList = new QFileInfoList();
//        if(FileCount(2, m_RootPath, pList) != m_ImageList.count())
//        {
//            m_ImageCalendar = "";
//            m_ImageSearch = "";
//            m_ImageSortWay = 0;
//            ui->SortWayComboBox->setCurrentIndex(0);
//            ClearAllItems(2);
//            m_ImageList.clear();
//            m_ImageList = *pList;
//            SortFileList(PAGE_IMAGE);
//            AddImageData(m_ImageList);
//        }
//        delete pList;
    }
    else if(p_Btn == DELETEBTN)
    {
        WarningDialog warn(this);
        warn.SetTitle(tr("删除视频"));
        warn.SetBody(tr("确认删除此视频吗?"));
        if(!warn.exec())
            return;

       QString dbPath = currInfo.absolutePath() + "/" +"Crawler_title.db";
       if(SROD_PV_InitTitleService(dbPath.toStdString().c_str()) == 0)
       {
           SROD_PV_DeleteMovie(p_name.toStdString().c_str());
           SROD_PV_UninitDataService();
       }
        QListWidgetItem* item = ui->VideoDataList->item(p_Row);
        ui->VideoDataList->removeItemWidget(item);
        delete item;
        for(int i = 0; i < m_VideoList.count(); i++)
        {
            if(m_VideoList.at(i).fileName() == p_name)
            {
                currInfo = m_VideoList.at(i);
                m_VideoList.removeAt(i);
                break;
            }
        }
        for(int j = 0; j < m_VideoItmeList.count(); j++)
        {
            if(m_VideoItmeList.at(j)->GetFilename() == p_name)
            {
                m_VideoItmeList.removeAt(j);
                break;
            }
        }
        QString path = currInfo.filePath();
        QString pp = path.replace("mp4","db");
        QFile::remove(currInfo.filePath());
        QFileInfo dbInfo(pp);
        if(dbInfo.isFile())
           QFile::remove(pp);
        m_VideoCount[0] = p_Row;
        emit SigVideoRowUpdate(m_VideoCount, 1);
        delete m_PixList.at(p_Row);
        m_PixList.removeAt(p_Row);
        m_VideoDuraList.removeAt(p_Row);
    }
}

void MediaManager::SlotImageButtonOn(int p_Row, int p_Btn, QString p_name)
{
    ui->ImageDataList->setCurrentRow(p_Row);
    QFileInfo currInfo;
    int i = 0;
    for(; i < m_ImageList.count(); i++)
    {
        if(m_ImageList.at(i).fileName() == p_name)
        {
            currInfo = m_ImageList.at(i);
            break;
        }
    }
    if(p_Btn == CHECKBTN)
    {
//        m_phoneEditor = new PhotoEditor(currInfo, m_Language, m_Standard);
//        m_phoneEditor->LoadConfig();
//        m_phoneEditor->LoadTimerStart();
//        m_phoneEditor->exec();
        PhotoEditor photoDlg(currInfo, m_Language, m_Standard);
        photoDlg.LoadConfig();
        photoDlg.LoadTimerStart();
        photoDlg.exec();
    }
    else if(p_Btn == DELETEBTN)
    {
        WarningDialog warn(this);
        warn.SetTitle(tr("删除图片"));
        warn.SetBody(tr("确认删除此图片吗?"));
        if(!warn.exec())
            return;
        m_ImageList.removeAt(i);


        QString path = currInfo.absolutePath();
        path += "\\Crawler_title.db";
        QString path1 = currInfo.filePath();
        QStringList list = path1.split("/");
        QString jpgName = list.at(list.size() - 1);
        Srod::PipeVideo::Bug  bug;
        if(SROD_PV_InitTitleService(path.toStdString().c_str()) == 0)
        {
            char buf[1024] = {0};
            int len = 1024;
            int ret = SROD_PV_QueryDbByJpg(jpgName.toStdString().c_str(), buf, &len);      
             PBSerializer<Srod::PipeVideo::Bug>::ParseFromArray(bug, buf, len);
            ret =  SROD_PV_DeleteBugOther(p_name.toStdString().c_str());
            SROD_PV_UninitDataService();
        }

         QString Dbpath =  currInfo.absolutePath() + "\\" + QString::fromStdString(bug.video_id());
         QString m_DBpath = Dbpath.replace("mp4","db");
          DeleteBugDB(m_DBpath, currInfo.fileName());

        QListWidgetItem* item = ui->ImageDataList->item(p_Row);
        ui->ImageDataList->removeItemWidget(item);
        delete item;
        for(int j = 0; j < m_ImageItmeList.count(); j++)
        {
            if(m_ImageItmeList.at(j)->GetFilename() == p_name)
                m_ImageItmeList.removeAt(j);
        }
        QFile::remove(currInfo.filePath());
        m_ImageCount[0] = p_Row;
        emit SigImageRowUpdate(m_ImageCount, 1);
    }
}

void MediaManager::SlotAddVideoFinish(mediaItem *currentitem, QPixmap *p_pix, QFileInfo p_name)
{
   currentitem->SetValue(p_pix, p_name.fileName(), p_name.metadataChangeTime(),
                         QString("unknown"), p_name.fileName().split(".").at(0), p_name.size());
    m_VideoPix.insert(p_name.fileName(),p_pix);
}

void MediaManager::SlotAddImageFinish(mediaItem *p_obj, QFileInfo p_name,QPixmap map)
{
   // QPixmap image(p_name.filePath());
    //QPixmap newimage =  image.scaled(96,54);
    p_obj->SetValue(map, p_name.fileName(), p_name.metadataChangeTime(),
                          QString("unknown"), p_name.fileName().split(".").at(0), p_name.size());
}

//void MediaManager::SlotAddVideoFinish(QPixmap* p_pix, quint64 p_dura)
//{
//    m_VideoLock.lock();
//    if(p_pix != nullptr)
//    {
//        m_PixList.append(p_pix);
//        m_VideoDuraList.append(p_dura);
//    }
//    if(++m_VideoFinishCnt >= m_CurrentVideoCnt)
//    {
//        if(m_CurrentPage == PAGE_VIDEO)
//        {
//            ui->SearchBtn->setEnabled(true);
//            ui->ResetBtn->setEnabled(true);
//        }
//        ui->VideoSortWayCBox->setEnabled(true);
//        ui->SwitchPhotoDataBtn->setEnabled(true);
//        m_VideoAddOver = true;
//        m_VideoFinishCnt = 0;
//    }
//    m_VideoLock.unlock();
//}

//void MediaManager::SlotAddImageFinish()
//{
//    m_ImageLock.lock();
//    if(++m_ImageFinishCnt >= m_CurrentImageCnt)
//    {
//        if(m_CurrentPage == PAGE_IMAGE)
//        {
//            ui->SearchBtn->setEnabled(true);
//            ui->ResetBtn->setEnabled(true);
//        }
//        ui->SortWayComboBox->setEditable(true);
//        ui->SwitchVideoDataBtn->setEnabled(true);
//        m_ImageAddOver = true;
//        m_ImageFinishCnt = 0;
//    }
//    m_ImageLock.unlock();
//}

void MediaManager::SlotQuit()
{
//    if(m_ImageAddOver && m_VideoAddOver)
//    {
//        m_QuitTimer->stop();
//        delete m_QuitTimer;
//        m_QuitTimer = nullptr;
    if(m_phoneEditor != nullptr)
    {
        m_phoneEditor->close();
        delete m_phoneEditor;
        m_phoneEditor = nullptr;
    }
    if(m_player != nullptr)
    {
        m_player->close();
        delete m_player;
        m_player = nullptr;
    }
    m_VideoList.clear();
    m_ImageList.clear();
    ClearAllItems();
    ui->ImageDataList->clear();
    m_ImageItmeList.clear();
    int i = 0;
    while(i < m_PixList.count())
    {
        if(m_PixList.at(i) != nullptr)
            delete m_PixList.at(i);
        i++;
    }
    m_PixList.clear();
    m_VideoDuraList.clear();
    done(QDialog::Rejected);
    close();
}

void MediaManager::SlotQuit1()
{
    if(m_phoneEditor != nullptr)
    {
        m_phoneEditor->close();
        delete m_phoneEditor;
        m_phoneEditor = nullptr;
        done(QDialog::Rejected);
    }
    if(m_player != nullptr)
    {
        m_player->close();
        delete m_player;
        m_player = nullptr;
        done(QDialog::Rejected);
    }
}

void MediaManager::SlotAddImage(QString Imagepath)
{
    QListWidgetItem *item = new QListWidgetItem(ui->ImageDataList);
    item->setSizeHint(QSize(1590, 60));
    mediaItem *delegate = new mediaItem(0, false, this);
    connect(this, &MediaManager::SigImageRowChanged, delegate, &mediaItem::SlotRowChanged);
    connect(this, &MediaManager::SigImageAllChanged, delegate, &mediaItem::SlotChecked);
    connect(this, &MediaManager::SigImageRowUpdate, delegate, &mediaItem::SlotRowUpdate);
    connect(delegate, &mediaItem::SigButtonOn, this, &MediaManager::SlotImageButtonOn);
    emit SigAddImageItem(Imagepath, (void*) delegate);
    ui->ImageDataList->addItem(item);
    ui->ImageDataList->setItemWidget(item, delegate);
    m_ImageItmeList.append(delegate);
    QFileInfo info(Imagepath);
    m_ImageList.append(info);
}

void MediaManager::InitUi()
{
    ui->calendarWidget->setVisible(false);
    ui->SwitchVideoDataBtn->setChecked(true);
    ui->DataStackedWidget->setCurrentIndex(0);
    //Combox的item设置tooltip
    QStandardItemModel *model = new QStandardItemModel(this);
  //  QStandardItem *item = new QStandardItem;//设置下拉框选择提示

    for(int i = 0;i<ui->VideoSortWayCBox->count();i++)//RegionVo.list插入下拉框的数据
    {
        QStandardItem *item = new QStandardItem(ui->VideoSortWayCBox->itemText(i));//下拉框显示文本
        item->setToolTip(ui->VideoSortWayCBox->itemText(i));//设置提示类容
        model->appendRow(item);//将item添加到model中
    }
    ui->VideoSortWayCBox->setModel(model);//下拉框设置model
    //Combox的item设置tooltip
    QStandardItemModel *model1 = new QStandardItemModel(this);
    //QStandardItem *item1 = new QStandardItem;//设置下拉框选择提示
    for(int j = 0;j<ui->SortWayComboBox->count();j++)//RegionVo.list插入下拉框的数据
    {
        QString value = ui->SortWayComboBox->itemText(j);
        QStandardItem *item1 = new QStandardItem(value);//下拉框显示文本
        item1->setToolTip(value);//设置提示类容
        model1->appendRow(item1);//将item添加到model中
    }
    ui->SortWayComboBox->setModel(model1);//下拉框设置model

    addListData();
}

void MediaManager::LoadPath(QString p_rootPath)
{
    QDir dir(p_rootPath);
    dir.setFilter(QDir::Files | QDir::NoSymLinks | QDir::NoDotAndDotDot | QDir::AllDirs);
    //dir.setSorting(QDir::Time | QDir::Reversed);
    //dir.setSorting(QDir::Time);
    QFileInfoList list = dir.entryInfoList();
    foreach(QFileInfo fileInfo, list)
    {
        if(fileInfo.isDir())
        {
            LoadPath(fileInfo.filePath());
        }
        QString FileFormat = fileInfo.suffix();
        if(FileFormat.contains("mp4", Qt::CaseInsensitive) == true ||
                FileFormat.contains("avi", Qt::CaseInsensitive) == true)
        {
            m_VideoList.append(fileInfo);
        }
        else if(FileFormat.contains("jpg", Qt::CaseInsensitive) == true ||
                FileFormat.contains("png", Qt::CaseInsensitive) == true)
        {
            m_ImageList.append(fileInfo);
        }
    }
}

void MediaManager::addListData()
{
    qint64 time = QDateTime::currentDateTime().toMSecsSinceEpoch();
    AddVideoData(m_VideoList);
    qint64 time1 = QDateTime::currentDateTime().toMSecsSinceEpoch();
    qDebug() <<" **** AddVideoData cost " << time1 - time;
    AddImageData(m_ImageList);
    qint64 time2 = QDateTime::currentDateTime().toMSecsSinceEpoch();
    qDebug() <<" **** AddImageData cost " << time2 - time1;
}

void MediaManager::on_SwitchVideoDataBtn_clicked(bool checked)
{
    if(checked)
    {
        ui->SwitchPhotoDataBtn->setChecked(false);
        ui->DataStackedWidget->setCurrentIndex(0);
        ui->SwitchVideoDataBtn->setEnabled(false);
        ui->SwitchPhotoDataBtn->setEnabled(true);
        m_CurrentPage = PAGE_VIDEO;
        ui->VideoSortWayCBox->setVisible(true);
        ui->SortWayComboBox->setVisible(false);
        ui->SearchLEdit->setText(m_VideoSearch);
        ui->DateLEdit->setText(m_VideoCalendar);
        if(ui->calendarWidget->isVisible())
            ui->calendarWidget->setVisible(false);
    }
}

void MediaManager::on_SwitchPhotoDataBtn_clicked(bool checked)
{
    if(checked)
    {
        ui->SwitchVideoDataBtn->setChecked(false);
        ui->DataStackedWidget->setCurrentIndex(1);
        ui->SwitchVideoDataBtn->setEnabled(true);
        ui->SwitchPhotoDataBtn->setEnabled(false);
        m_CurrentPage = PAGE_IMAGE;
        ui->VideoSortWayCBox->setVisible(false);
        ui->SortWayComboBox->setVisible(true);
        ui->SearchLEdit->setText(m_ImageSearch);
        ui->DateLEdit->setText(m_ImageCalendar);
        if(ui->calendarWidget->isVisible())
            ui->calendarWidget->setVisible(false);
    }
}

void MediaManager::on_CloseBtn_clicked()
{
    foreach(mediaItem* temp, m_VideoItmeList)
    {
        disconnect(this, &MediaManager::SigVideoRowChanged, temp, &mediaItem::SlotRowChanged);
        disconnect(this, &MediaManager::SigVideoAllChanged, temp, &mediaItem::SlotChecked);
        disconnect(this, &MediaManager::SigVideoRowUpdate, temp, &mediaItem::SlotRowUpdate);
        disconnect(temp, &mediaItem::SigButtonOn, this, &MediaManager::SlotVideoButtonOn);
    }
    foreach(mediaItem* temp, m_ImageItmeList)
    {
        disconnect(this, &MediaManager::SigImageRowChanged, temp, &mediaItem::SlotRowChanged);
        disconnect(this, &MediaManager::SigImageAllChanged, temp, &mediaItem::SlotChecked);
        disconnect(this, &MediaManager::SigImageRowUpdate, temp, &mediaItem::SlotRowUpdate);
        disconnect(temp, &mediaItem::SigButtonOn, this, &MediaManager::SlotImageButtonOn);
    }

//    m_QuitTimer = new QTimer(this);
//    m_QuitTimer->setInterval(200);
//    connect(m_QuitTimer, &QTimer::timeout, this, &MediaManager::SlotQuit);
//    m_QuitTimer->start();
    SlotQuit();
}

void MediaManager::on_AllCheck_stateChanged(int arg1)
{
    if(ui->SwitchVideoDataBtn->isChecked())
        emit SigVideoAllChanged((bool)arg1);
    else
        emit SigImageAllChanged((bool)arg1);
}

void MediaManager::on_ResetBtn_clicked()
{
    ui->ResetBtn->setEnabled(false);
    ui->DateLEdit->clear();
    ui->SearchLEdit->clear();
    ClearAllItems(m_CurrentPage);
    if(m_CurrentPage == PAGE_VIDEO)
    {
        AddVideoData(m_VideoList);
        ui->VideoSortWayCBox->setCurrentIndex(0);
        m_VideoSortWay = 0;
        m_VideoSearch = "";
        m_VideoCalendar = "";
    }
    else if(m_CurrentPage == PAGE_IMAGE)
    {
        AddImageData(m_ImageList);
        ui->SortWayComboBox->setCurrentIndex(0);
        m_ImageSortWay = 0;
        m_ImageSearch = "";
        m_ImageCalendar = "";
    }
    if(m_pResetTimer == nullptr)
    {
        m_pResetTimer = new QTimer(this);
        connect(m_pResetTimer, &QTimer::timeout,[=](){
             ui->ResetBtn->setEnabled(true);
        });
        m_pResetTimer->setSingleShot(true);
    }
    m_pResetTimer->start(1000);
}

void MediaManager::on_VideoDataList_currentRowChanged(int currentRow)
{
    emit SigVideoRowChanged(currentRow);
}

void MediaManager::on_ImageDataList_currentRowChanged(int currentRow)
{
    emit SigImageRowChanged(currentRow);
}

int MediaManager::DeleteBugDB(QString p_db, QString p_name)
{
    QFileInfo dbInfo(p_db);
    if(!dbInfo.isFile())
        return -1;
    int dbType = 1;
    if(m_Language == "en")
        dbType = 2;
    if(SROD_PV_InitDataService(dbType, p_db.toStdString().c_str()) == 0)
    {
        int nRet = SROD_PV_DeleteBug(dbType, p_name.toStdString().c_str());
        SROD_PV_UninitDataService();
        return nRet;
    }
    return -1;
}

void MediaManager::ClearAllItems(int p_type)
{
    if(p_type == PAGE_UNKNOW || p_type == PAGE_VIDEO)
    {
        for(int i = ui->VideoDataList->count(); i > 0; i--)
        {
            QListWidgetItem* item = ui->VideoDataList->item(i - 1);
            ui->VideoDataList->removeItemWidget(item);
            delete item;
            delete m_VideoItmeList.at(i - 1);
        }
        ui->VideoDataList->clear();
        m_VideoItmeList.clear();
    }
    if(p_type == PAGE_UNKNOW || p_type == PAGE_IMAGE)
    {
        for(int i = ui->ImageDataList->count(); i > 0; i--)
        {
            QListWidgetItem* item = ui->ImageDataList->item(i - 1);
            ui->ImageDataList->removeItemWidget(item);
            delete item;
            delete m_ImageItmeList.at(i - 1);
        }
        ui->ImageDataList->clear();
        m_ImageItmeList.clear();
    }
}

void MediaManager::AddVideoData(const QFileInfoList &p_info)
{
    int i = 0;
    bool first = true;
    if(m_PixList.count() == p_info.count())
        first = false;
    foreach(QFileInfo fileInfo, p_info)
    {
        mediaItem *delegate = new mediaItem(i, true, this);
        QListWidgetItem *item = new QListWidgetItem(ui->VideoDataList);
        connect(this, &MediaManager::SigVideoRowChanged, delegate, &mediaItem::SlotRowChanged);
        connect(this, &MediaManager::SigVideoAllChanged, delegate, &mediaItem::SlotChecked);
        connect(this, &MediaManager::SigVideoRowUpdate, delegate, &mediaItem::SlotRowUpdate);
        connect(delegate, &mediaItem::SigButtonOn, this, &MediaManager::SlotVideoButtonOn);
        item->setSizeHint(QSize(1590, 60));
        if(m_AgainPix.size() == 0)
            emit SigAddVideoItem(p_info.at(i), (void*)delegate);
        else
        {
            if(first)
            {
               emit SigAddVideoItem(p_info.at(i), (void*)delegate);
    //            long long dura = 0;
    //            QImage image = QImage(1920, 1080, QImage::Format_RGBA8888);
    //            int ret = SROD_Player_GetDuration(p_info.at(i).filePath().toStdString().c_str(), &dura, (uint8_t*)image.bits());
    //            QPixmap* p_pix = new QPixmap(QPixmap::fromImage(image));
    //            delegate->SetValue(p_pix, p_info.at(i).fileName(), p_info.at(i).metadataChangeTime(),
    //                               QString("unknown"), p_info.at(i).fileName().split(".").at(0), p_info.at(i).size());
    //            m_PixList.append(p_pix);
    //            m_VideoDuraList.append(dura);
            }
            else
            {
               // emit SigAddVideoItemAgain(m_PixList.at(i), p_info.at(i), this);
                delegate->SetValue(m_AgainPix.at(i), p_info.at(i).fileName(), p_info.at(i).metadataChangeTime(),
                                      QString("unknown"), p_info.at(i).fileName().split(".").at(0), p_info.at(i).size());
            }

        }

        ui->VideoDataList->addItem(item);
        ui->VideoDataList->setItemWidget(item, delegate);
        m_VideoItmeList.append(delegate);
        i++;
    }

//    if(p_info.count() == 0)
//    {
//        //m_VideoAddOver = true;
//        return;
//    }

////    m_VideoAddOver = false;
////    if(m_CurrentPage == PAGE_VIDEO)
////        SyncButton(false);
////    m_CurrentVideoCnt = p_info.count();
//    int i = 0;
//    bool first = true;
//    if(m_PixList.count() == p_info.count())
//        first = false;
//    foreach(QFileInfo fileInfo, p_info)
//    {
//        QListWidgetItem *item = new QListWidgetItem();
//        mediaItem *delegate = new mediaItem(i, true);
//        connect(this, &MediaManager::SigVideoRowChanged, delegate, &mediaItem::SlotRowChanged);
//        connect(this, &MediaManager::SigVideoAllChanged, delegate, &mediaItem::SlotChecked);
//        connect(this, &MediaManager::SigVideoRowUpdate, delegate, &mediaItem::SlotRowUpdate);
//        connect(delegate, &mediaItem::SigButtonOn, this, &MediaManager::SlotVideoButtonOn);
//        item->setSizeHint(QSize(1590, 60));
//        if(first)
//        {
//            //emit SigAddVideoItem(p_info.at(i), (void*)delegate);
//            //QtConcurrent::run(this, &MediaManager::AddVideoItem, delegate, p_info.at(i));
//            long long dura = 0;
//            QImage image = QImage(1920, 1080, QImage::Format_RGBA8888);
//            SROD_Player_GetDuration(p_info.at(i).filePath().toStdString().c_str(), &dura, (uint8_t*)image.bits());
//            QPixmap* p_pix = new QPixmap(QPixmap::fromImage(image));
//            delegate->SetValue(p_pix, p_info.at(i).fileName(), p_info.at(i).metadataChangeTime(),
//                            QString("unknown"), p_info.at(i).fileName().split(".").at(0), p_info.at(i).size());
//            m_PixList.append(p_pix);
//            m_VideoDuraList.append(dura);
//        }
//        else
//        {
//            //emit SigAddVideoItemAgain(m_PixList.at(i), p_info.at(i), (void*)delegate);
//            //QtConcurrent::run(this, &MediaManager::AddVideoItemAgain, m_PixList.at(i), p_info.at(i), delegate);
//            delegate->SetValue(m_PixList.at(i), p_info.at(i).fileName(), p_info.at(i).metadataChangeTime(),
//                                QString("unknown"), p_info.at(i).fileName().split(".").at(0), p_info.at(i).size());
//        }

//        ui->VideoDataList->addItem(item);
//        ui->VideoDataList->setItemWidget(item, delegate);
//        m_VideoItmeList.append(delegate);
//        i++;
//    }
}

void MediaManager::AddImageData(const QFileInfoList &p_info)
{
    int i = 0;
    foreach(QFileInfo fileInfo, p_info)
    {
        QListWidgetItem *item = new QListWidgetItem(ui->ImageDataList);
        item->setSizeHint(QSize(1590, 60));
        mediaItem *delegate = new mediaItem(i, false, this);
        connect(this, &MediaManager::SigImageRowChanged, delegate, &mediaItem::SlotRowChanged);
        connect(this, &MediaManager::SigImageAllChanged, delegate, &mediaItem::SlotChecked);
        connect(this, &MediaManager::SigImageRowUpdate, delegate, &mediaItem::SlotRowUpdate);
        connect(delegate, &mediaItem::SigButtonOn, this, &MediaManager::SlotImageButtonOn);
        emit SigAddImageItem(p_info.at(i), (void*) delegate);
      // delegate->SetValue(QPixmap(p_info.at(i).filePath()), p_info.at(i).fileName(), p_info.at(i).metadataChangeTime(),
                        // QString("unknown"), p_info.at(i).fileName().split(".").at(0), p_info.at(i).size());
        ui->ImageDataList->addItem(item);
        ui->ImageDataList->setItemWidget(item, delegate);
        m_ImageItmeList.append(delegate);
        i++;
    }
//    if(p_info.count() == 0)
//    {
//        //m_ImageAddOver = true;
//        return;
//    }
//    int i = 0;
////    m_ImageAddOver = false;
////    if(m_CurrentPage == PAGE_IMAGE)
////        SyncButton(false);
////    m_CurrentImageCnt = p_info.count();
//    foreach(QFileInfo fileInfo, p_info)
//    {
//        QListWidgetItem *item = new QListWidgetItem;
//        item->setSizeHint(QSize(1590, 60));
//        mediaItem *delegate = new mediaItem(i, false);
//        connect(this, &MediaManager::SigImageRowChanged, delegate, &mediaItem::SlotRowChanged);
//        connect(this, &MediaManager::SigImageAllChanged, delegate, &mediaItem::SlotChecked);
//        connect(this, &MediaManager::SigImageRowUpdate, delegate, &mediaItem::SlotRowUpdate);
//        connect(delegate, &mediaItem::SigButtonOn, this, &MediaManager::SlotImageButtonOn);
//        //emit SigAddImageItem(p_info.at(i), (void*) delegate);
//        //QtConcurrent::run(this, &MediaManager::AddImageItem, delegate, p_info.at(i));
//        delegate->SetValue(QPixmap(p_info.at(i).filePath()), p_info.at(i).fileName(), p_info.at(i).metadataChangeTime(),
//                           QString("unknown"), p_info.at(i).fileName().split(".").at(0), p_info.at(i).size());
//        ui->ImageDataList->addItem(item);
//        ui->ImageDataList->setItemWidget(item, delegate);
//        m_ImageItmeList.append(delegate);
//        i++;
//    }
}

//void MediaManager::SyncButton(bool p_sync)
//{
//    m_ImageFinishCnt = 0;
//    m_VideoFinishCnt = 0;
//    if(m_CurrentPage == PAGE_VIDEO)
//    {
//        ui->VideoSortWayCBox->setEnabled(p_sync);
//        ui->SwitchPhotoDataBtn->setEnabled(p_sync);
//    }
//    else
//    {
//        ui->SortWayComboBox->setEditable(p_sync);
//        ui->SwitchVideoDataBtn->setEnabled(p_sync);
//    }
//    ui->SearchBtn->setEnabled(p_sync);
//    ui->ResetBtn->setEnabled(p_sync);
//    ui->SwitchVideoDataBtn->setEnabled(p_sync);
//}

void MediaManager::SortFileList(int p_type)
{
    if(p_type == PAGE_UNKNOW || p_type == PAGE_VIDEO)
    {
        if(m_VideoList.count() > 0)
        {
            QList<QString> videoTime;
            QList<QFileInfo> videoTemp;
            while(m_VideoList.count() > 0)
            {
                videoTime.append(m_VideoList.first().metadataChangeTime().toString("yyyyMMddhhmmss"));
                videoTemp.append(m_VideoList.front());
                m_VideoList.pop_front();
            }
            std::sort(videoTime.begin(), videoTime.end());
            while(videoTime.size() > 0)
            {
                for(int i = 0; i < videoTemp.count(); i++)
                {
                    if(videoTemp.at(i).metadataChangeTime().toString("yyyyMMddhhmmss") ==
                            videoTime.last())
                    {
                        m_VideoList.append(videoTemp.at(i));
                        videoTemp.removeAt(i);
                        videoTime.pop_back();
                        break;
                    }
                }
            }
        }
    }
    if(p_type == PAGE_UNKNOW || p_type == PAGE_IMAGE)
    {
        if(m_ImageList.count() > 0)
        {
            QList<QString> imageTime;
            QList<QFileInfo> imageTemp;
            while(m_ImageList.count() > 0)
            {
                imageTime.append(m_ImageList.first().metadataChangeTime().toString("yyyyMMddhhmmss"));
                imageTemp.append(m_ImageList.front());
                m_ImageList.pop_front();
            }
            std::sort(imageTime.begin(), imageTime.end());
            while(imageTime.size() > 0)
            {
                for(int i = 0; i < imageTemp.count(); i++)
                {
                    if(imageTemp.at(i).metadataChangeTime().toString("yyyyMMddhhmmss") ==
                            imageTime.last())
                    {
                        m_ImageList.append(imageTemp.at(i));
                        imageTemp.removeAt(i);
                        imageTime.pop_back();
                        break;
                    }
                }
            }
        }
    }
}

int MediaManager::FileCount(int p_type, QString p_path, QFileInfoList* p_list)
{
    int Count1 = 0;
    QDir dir(p_path);
    dir.setFilter(QDir::Files | QDir::NoSymLinks | QDir::NoDotAndDotDot | QDir::AllDirs);
    QFileInfoList list = dir.entryInfoList();
    foreach(QFileInfo fileInfo, list)
    {
        if(fileInfo.isDir())
        {
            Count1 = Count1 + FileCount(p_type, fileInfo.filePath(), p_list);
        }
        QString FileFormat = fileInfo.suffix();
        if(p_type == 1)
        {
            if(FileFormat.contains("mp4", Qt::CaseInsensitive) == true ||
                    FileFormat.contains("avi", Qt::CaseInsensitive) == true)
            {
                p_list->append(fileInfo);
                Count1++;
            }
        }
        else if(p_type == 2)
        {
            if(FileFormat.contains("jpg", Qt::CaseInsensitive) == true ||
                    FileFormat.contains("png", Qt::CaseInsensitive) == true)
            {
                p_list->append(fileInfo);
                Count1++;
            }
        }
    }
    return Count1;
}

void MediaManager::on_SearchBtn_clicked()
{
    QString value = ui->SearchLEdit->text();
    if(value.length() <= 0)
        return;
    int itemCnt = 0;
    QFileInfoList* srcInfo = nullptr;
    QFileInfoList dstInfo;
    if(m_CurrentPage == PAGE_VIDEO)
    {
        if(m_VideoSearch == value)
            return;
        m_VideoSearch = value;
        itemCnt = m_VideoList.count();
        srcInfo = &m_VideoList;
    }
    else if(m_CurrentPage == PAGE_IMAGE)
    {
        if(m_ImageSearch == value)
            return;
        m_ImageSearch = value;
        itemCnt = m_ImageList.count();
        srcInfo = &m_ImageList;
    }
    else
        return;

    for(int i = 0; i < itemCnt; i++)
    {
        if(srcInfo->at(i).fileName().contains(value))
           dstInfo.append(srcInfo->at(i));
    }
    if(dstInfo.count() <= 0)
    {
        WarningDialog warn(this);
        warn.SetTitle(tr("查找"));
        warn.SetBody(tr("未找到此项"));
        warn.exec();
        return;
    }
    ClearAllItems(m_CurrentPage);
    if(m_CurrentPage == PAGE_VIDEO)
        AddVideoData(dstInfo);
    else if(m_CurrentPage == PAGE_IMAGE)
        AddImageData(dstInfo);
}

void MediaManager::on_SortWayComboBox_activated(int index)
{
    if(m_ImageSortWay == index)
        return;
    m_ImageSortWay = index;
    ui->SearchLEdit->clear();
    ui->DateLEdit->clear();
    ClearAllItems(PAGE_IMAGE);
    if(index == 0)
        AddImageData(m_ImageList);
    else if(index == 1)
    {
        QFileInfoList dstInfo;
        for(int i = m_ImageList.count() - 1; i >= 0; i--)
            dstInfo.append(m_ImageList.at(i));
        AddImageData(dstInfo);
    }
    else if(index == 2 || index == 3)
    {
        int count = m_ImageList.count();
        QFileInfoList dstInfo;
        std::list<std::string> list;
        for(int i = 0; i < count; i++)
        {
            list.push_back(m_ImageList.at(i).fileName().toStdString());
        }
        list.sort();
        if(index == 2)
        {
            std::list<std::string>::iterator iter = list.begin();
            while(iter != list.end())
            {
                for(int i = 0; i < count; i++)
                {
                    if(m_ImageList.at(i).fileName() == iter->c_str())
                    {
                        dstInfo.append(m_ImageList.at(i));
                        break;
                    }
                }
                iter++;
            }
        }
        else
        {
            std::list<std::string>::reverse_iterator iter = list.rbegin();
            while(iter != list.rend())
            {
                for(int i = 0; i < count; i++)
                {
                    if(m_ImageList.at(i).fileName() == iter->c_str())
                    {
                        dstInfo.append(m_ImageList.at(i));
                        break;
                    }
                }
                iter++;
            }
        }
        AddImageData(dstInfo);
    }
}

void MediaManager::on_AllDeleteBtn_clicked()
{
    QFileInfoList* pFileinfo = nullptr;
    QList<mediaItem*>* pList = nullptr;
    QList<int> idxList;
    if(m_CurrentPage == PAGE_VIDEO)
    {
        pFileinfo = &m_VideoList;
        pList = &m_VideoItmeList;

    }
    else
    {
        pFileinfo = &m_ImageList;
        pList = &m_ImageItmeList;
    }
    for(int i = pList->count() - 1; i >= 0; i--)
    {
        if(pList->at(i)->GetCheckBoxState())
            idxList.append(i);
    }
    WarningDialog warn(this);
    warn.SetTitle(tr("批量删除"));
    if(idxList.count() <= 0)
    {
        warn.SetBody(tr("没有可删除项"));
        warn.exec();
        return;
    }
    warn.SetBody(tr("确认删除选中媒体文件?"));
    if(!warn.exec())
        return;

    foreach(int i, idxList)
    {
        if(m_CurrentPage == PAGE_IMAGE)
        {
            QString path = pFileinfo->at(i).absolutePath();
            path += "\\Crawler_title.db";
            QString path1 = pFileinfo->at(i).filePath();
            QStringList list = path1.split("/");
            QString jpgName = list.at(list.size() - 1);
            Srod::PipeVideo::Bug  bug;
            if(SROD_PV_InitTitleService(path.toStdString().c_str()) == 0)
            {
                char buf[1024] = {0};
                int len = 1024;
                int ret = SROD_PV_QueryDbByJpg(jpgName.toStdString().c_str(), buf, &len);
                 PBSerializer<Srod::PipeVideo::Bug>::ParseFromArray(bug, buf, len);
                ret =  SROD_PV_DeleteBugOther(pFileinfo->at(i).fileName().toStdString().c_str());
                SROD_PV_UninitDataService();
            }

             QString Dbpath =  pFileinfo->at(i).absolutePath() + "\\" + QString::fromStdString(bug.video_id());
             QString m_DBpath = Dbpath.replace("mp4","db");
//            QString path = pFileinfo->at(i).absolutePath();
//            QStringList list = path.split("/");
//            QString m_DBpath = path + "/" + list.at(list.size() - 1) + ".db";
            DeleteBugDB(m_DBpath, pFileinfo->at(i).fileName());
            QListWidgetItem* item = ui->ImageDataList->item(i);
            ui->ImageDataList->removeItemWidget(item);
            delete item;
            QFile::remove(pFileinfo->at(i).filePath());
            m_ImageCount[0] = i;
            emit SigImageRowUpdate(m_ImageCount, 1);
        }
        else if(m_CurrentPage == PAGE_VIDEO)
        {
            QString dbPath = pFileinfo->at(i).absolutePath() + "/" +"Crawler_title.db";
            if(SROD_PV_InitTitleService(dbPath.toStdString().c_str()) == 0)
            {
                SROD_PV_DeleteMovie(pFileinfo->at(i).fileName().toStdString().c_str());
                SROD_PV_UninitDataService();
            }
            QListWidgetItem* item = ui->VideoDataList->item(i);
            ui->VideoDataList->removeItemWidget(item);
            delete item;

            QString path = pFileinfo->at(i).filePath();
            QString pp = path.replace("mp4","db");
            QFile::remove(pFileinfo->at(i).filePath());
            QFileInfo dbInfo(pp);
            if(dbInfo.isFile())
               QFile::remove(pp);
            m_VideoCount[0] = i;
            emit SigVideoRowUpdate(m_VideoCount, 1);
            delete m_PixList.at(i);
            m_PixList.removeAt(i);
            m_VideoDuraList.removeAt(i);
        }
        pFileinfo->removeAt(i);
        pList->removeAt(i);
    }
    ui->AllCheck->setCheckState(Qt::CheckState::Unchecked);
}

void MediaManager::on_DateBtn_clicked()
{
    if(ui->calendarWidget->isVisible())
        ui->calendarWidget->setVisible(false);
    else
        ui->calendarWidget->setVisible(true);
}

void MediaManager::on_calendarWidget_activated(const QDate &date)
{
    QString currData = date.toString("yyyy/MM/dd");
    QString firstData = ui->DateLEdit->text();
    if(firstData.contains('-'))
        ui->DateLEdit->clear();
    if (ui->DateLEdit->text().length() <= 0)
    {
        ui->DateLEdit->setText(currData);
    }
    else
    {
        if(firstData > currData)
        {
            ui->DateLEdit->clear();
            ui->calendarWidget->setVisible(false);
            if(m_CurrentPage == PAGE_VIDEO)
            {
                m_VideoCalendar = "";
            }
            else
            {
                m_ImageCalendar = "";
            }
            return;
        }
        ui->DateLEdit->setText(firstData + " - " + currData);
        ui->calendarWidget->setVisible(false);
        QFileInfoList* pFileinfo = nullptr;
        QFileInfoList dstInfo;
        if(m_CurrentPage == PAGE_VIDEO)
        {
            m_VideoCalendar = ui->DateLEdit->text();
            pFileinfo = &m_VideoList;
        }
        else
        {
            m_ImageCalendar = ui->DateLEdit->text();
            pFileinfo = &m_ImageList;
        }
        foreach (QFileInfo temp, *pFileinfo)
        {
            QString fileData = temp.metadataChangeTime().toString("yyyyMMdd");
           firstData =  firstData.remove("/");
           currData = currData.remove("/");
            if(fileData >= firstData && fileData <= currData)
                dstInfo.append(temp);
        }
        ClearAllItems(m_CurrentPage);
        if(dstInfo.count() > 0)
        {
            if(m_CurrentPage == PAGE_VIDEO)
                AddVideoData(dstInfo);
            else
                AddImageData(dstInfo);
        }
    }
}

void MediaManager::on_VideoSortWayCBox_activated(int index)
{
    if(m_VideoSortWay == index)
        return;
    m_VideoSortWay = index;
    ui->SearchLEdit->clear();
    ui->DateLEdit->clear();
    ClearAllItems(PAGE_VIDEO);
    m_AgainPix = m_PixList;
    if(index == 0)
        AddVideoData(m_VideoList);
    else if(index == 1)
    {
        QFileInfoList dstInfo;
        for(int i = m_VideoList.count() - 1; i >= 0; i--)
            dstInfo.append(m_VideoList.at(i));
        m_AgainPix.clear();
        for(int j = m_PixList.size() -1;j >=0;j--)
        {
            m_AgainPix.append(m_PixList.at(j));
        }
        AddVideoData(dstInfo);
    }
    else if(index == 2 || index == 3)
    {
        m_AgainPix.clear();
        int count = m_VideoList.count();
        QFileInfoList dstInfo;
        std::list<std::string> list;
        for(int i = 0; i < count; i++)
        {
            list.push_back(m_VideoList.at(i).fileName().toStdString());
        }
        list.sort();
        if(index == 2)
        {
            std::list<std::string>::iterator iter = list.begin();
            while(iter != list.end())
            {
                for(int i = 0; i < count; i++)
                {
                    if(m_VideoList.at(i).fileName() == iter->c_str())
                    {
                        dstInfo.append(m_VideoList.at(i));
                        QPixmap *pix = m_VideoPix.value(m_VideoList.at(i).fileName());
                        m_AgainPix.append(pix);
                        break;
                    }
                }
                iter++;
            }
        }
        else
        {
            std::list<std::string>::reverse_iterator iter = list.rbegin();
            while(iter != list.rend())
            {
                for(int i = 0; i < count; i++)
                {
                    if(m_VideoList.at(i).fileName() == iter->c_str())
                    {
                        dstInfo.append(m_VideoList.at(i));
                        QPixmap *pix = m_VideoPix.value(m_VideoList.at(i).fileName());
                        m_AgainPix.append(pix);
                        break;
                    }
                }
                iter++;
            }
        }
        AddVideoData(dstInfo);
    }
}

//void MediaManager::AddVideoItem(mediaItem* p_obj, const QFileInfo p_name)
//{
//    if(p_obj == nullptr)
//        return;
//    long long dura = 0;
//    QImage image = QImage(1920, 1080, QImage::Format_RGBA8888);
//    SROD_Player_GetDuration(p_name.filePath().toStdString().c_str(), &dura, (uint8_t*)image.bits());
//    QPixmap* p_pix = new QPixmap(QPixmap::fromImage(image));
//    p_obj->SetValue(p_pix, p_name.fileName(), p_name.metadataChangeTime(),
//                    QString("unknown"), p_name.fileName().split(".").at(0), p_name.size());
//    emit SigAddVideoFinish(p_pix, dura);
//    return;
//}

//void MediaManager::AddVideoItemAgain(QPixmap *p_pix, const QFileInfo p_name, mediaItem* p_obj)
//{
//    if(p_obj == nullptr)
//    {
//        return;
//    }
//    p_obj->SetValue(p_pix, p_name.fileName(), p_name.metadataChangeTime(),
//                    QString("unknown"), p_name.fileName().split(".").at(0), p_name.size());
//    emit SigAddVideoFinish(nullptr, 0);
//}

//void MediaManager::AddImageItem(mediaItem* p_obj, const QFileInfo p_name)
//{
//    if(p_obj == nullptr)
//    {
//        return;
//    }
//    p_obj->SetValue(QPixmap(p_name.filePath()), p_name.fileName(), p_name.metadataChangeTime(),
//                       QString("unknown"), p_name.fileName().split(".").at(0), p_name.size());
//    emit SigAddImageFinish();
//}
