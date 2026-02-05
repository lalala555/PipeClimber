#include "playerdialog.h"
#include "ui_playerdialog.h"
#include <QDateTime>
#include "common.h"
#include <QDebug>
#include "SrodCallback.h"
#include "SrodPipeVideoApi.h"
#include "SrodPipeVideoDefine.pb.h"
#include "PBSerializer.h"
#include "videobtn.h"
#include "SrodPlayerApi.h"
#include "photoeditor.h"
#include <QDir>
#include <warningdialog.h>
#include "bugreportwidget.h"
#include "slopeformwidget.h"
#include "myslider.h"


#define PLAYER_SPEED_STYLE      QStringLiteral("#SpeedBtn{border-image: url(:/ImageResources/media/shipin-footicon2-1.png);}\
#SpeedBtn::pressed{border-image: url(:/ImageResources/media/shipin-footicon2-2.png);}")

int CALLBACK PlaybackCallback(void* pUser, int handle, int type, int error, void* pInParam, int inLength, void* pOutParam, int* outLength)
{
    if (pUser == nullptr)
        return 0;
    PlayerDialog* temp = (PlayerDialog*)pUser;
    emit temp->UpdatePlayStatus(pInParam, inLength);
}

PlayerDialog::PlayerDialog(QFileInfoList p_Filelist, QString p_name, QList<QPixmap*>* p_pixmap, QList<long long>* p_dura, int index,QWidget* parent) :
    QDialog(parent),
    ui(new Ui::PlayerDialog),
    m_DoubleclickTimer(nullptr)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground, true);
    LoadStyleSheet(this, ":/uistyle/media/playerdialog.qss");
    m_Dialog = new WarningDialog(this);
    m_Filelist = p_Filelist;
    m_ItemList.clear();
    m_Dbpath = "";
    m_PixmapMap = p_pixmap;
    m_index = index;
    m_currentPix = nullptr;
    if (m_PixmapMap->size() > m_index)
        m_currentPix = m_PixmapMap->at(m_index);
    m_DurationMap = p_dura;
    m_Player = 0;
    for (int i = 0; i < p_Filelist.count(); i++)
    {
        if (p_Filelist.at(i).fileName() == p_name)
        {
            m_CurrIdx = i;
            break;
        }
    }
    m_FirstPlayFile = p_Filelist.at(m_CurrIdx).filePath();
    m_LastPlayTime = 0;
    m_LastSlider = 0;
    m_CurrentSpeed = 1000;
    ui->RightWidget->setVisible(true);
    ui->PlayBtn->setEnabled(false);

    ui->ListBtn->setVisible(false);
    ui->CurrTime->setText("00:00:00");
    //ui->VideoLab->setUpdatesEnabled(false);
    m_FirstPlay = new QTimer(this);
    m_FirstPlay->setInterval(100);
    ui->TestBtn->hide();
    // ui->StopBtn->hide();
    connect(m_FirstPlay, &QTimer::timeout, this, &PlayerDialog::SlotFirstPlay);
    connect(this, &PlayerDialog::UpdatePlayStatus, this, &PlayerDialog::UpdateStatus, Qt::QueuedConnection);
    connect(this, &PlayerDialog::SigPlayBtnState, this, &PlayerDialog::SlotPlayBtnState);
    ui->CloseBtn->setEnabled(false);
    m_FirstPlay->start();
    ui->VideoSlider->setMouseTracking(true);
     timer = new QTimer(this);
     connect(ui->VideoSlider,&MySlider::costomSliderClicked,this,&PlayerDialog::SlotTest);
//     connect(ui->VideoSlider,&MySlider::costomSliderClicked,[&](int aa){
//          PlayCtrl(Srod::Playback::RESUME, 0);
//          PlayCtrl(Srod::Playback::PAUSE, 0);
//     });
}

PlayerDialog::~PlayerDialog()
{
    ClearVideoList();
    auto iter = m_ImageMap.begin();
    while (iter != m_ImageMap.end())
    {
        for (int i = 0; i < iter.value()->count(); i++)
        {
            delete iter.value()->at(i);
            iter.value()->pop_front();
        }
        iter.value()->clear();
        delete iter.value();
        iter++;
    }
    m_ImageMap.clear();
    delete ui;
}

void PlayerDialog::UpdateStatus(void* p_buf, int p_len)
{
    Srod::Playback::PlaybackStatus playStatus;
    int ret = PBSerializer<Srod::Playback::PlaybackStatus>::ParseFromArray(playStatus, p_buf, p_len);
    if (ret != Srod::Error::SROD_ERR_SUCCESS)
        return;
    m_PlayState = playStatus.state();
   // emit m_Dialog->cancel_waiting_signal();
     ui->PlayBtn->setEnabled(true);
    if (playStatus.state() == Srod::Playback::STOPPED)
    {
        emit SigPlayBtnState(false);
        ui->VideoSlider->setValue(1000);
        ui->CurrTime->setText(GetStringTime(m_DurationMap->at(ui->VideoListWidget->currentRow())));
        ui->VideoSlider->setEnabled(false);
        return;
    }
    else if (playStatus.state() == Srod::Playback::PAUSED)
    {
        emit SigPlayBtnState(false);
        if (!ui->VideoSlider->isEnabled())
            ui->VideoSlider->setEnabled(true);
    }
    else if (playStatus.state() == Srod::Playback::PLAYING)
    {
        emit SigPlayBtnState(true);
        if (!ui->VideoSlider->isEnabled())
            ui->VideoSlider->setEnabled(true);
    }
    uint currTime = playStatus.play_time() / 1000 + (playStatus.play_time() % 1000 > 500 ? 1 : 0);
    if (m_LastPlayTime != currTime)
        ui->CurrTime->setText(GetStringTime(currTime));
    m_LastPlayTime = currTime;

    ui->VideoSlider->setValue(playStatus.position() * 1000);
    //    qDebug()<< " playback status: " << playStatus.state() <<"len: " << playStatus.length() <<"rate: " <<
    //               playStatus.rate() << "pos: " << playStatus.position() << "time: " << playStatus.play_time();
}

void PlayerDialog::SetDefectInfo(QString p_language, QString p_standard)
{
    m_Language = p_language;
    m_Standard = p_standard;
    if (m_Language == "en")
        ui->VideoLab->setStyleSheet("border-image: url(:/ImageResources/homepage/home-video-bg-en.png);");
    InitPlayList();
}

void PlayerDialog::SlotImageClick(int p_time)
{
    PlayCtrl(Srod::Playback::SET_POSITION, p_time);
    ui->VideoSlider->setValue(p_time);
}

void PlayerDialog::SlotPlayBtnState(bool p_state)
{
    if (ui->PlayBtn->isChecked() != p_state)
        ui->PlayBtn->setChecked(p_state);
}

void PlayerDialog::SlotEnableDoubleclick()
{
    ui->VideoListWidget->setEnabled(true);
    delete m_DoubleclickTimer;
    m_DoubleclickTimer = nullptr;
}

void PlayerDialog::SlotTest(int pp)
{
    int sd = pp *  m_DurationMap->at(m_CurrIdx);
    //  PlayCtrl(Srod::Playback::SET_POSITION, pp);
    m_LastPlayTime =  pp *  m_DurationMap->at(m_CurrIdx)/1000.0 ;
     PlayCtrl(Srod::Playback::SET_TIME, sd);
   //
}

void PlayerDialog::keyPressEvent(QKeyEvent* p_event)
{
    switch (p_event->key())
    {
    case Qt::Key_Escape:
        break;
    default:
        QDialog::keyPressEvent(p_event);
    }
}

void PlayerDialog::run()
{
    qDebug() << "Thread01::run" << QThread::currentThread() << endl;
}

void PlayerDialog::on_PlayBtn_clicked(bool checked)
{
    if (m_PlayState == Srod::Playback::PAUSED)
        PlayCtrl(Srod::Playback::RESUME, 0);
    else if (m_PlayState == Srod::Playback::PLAYING)
        PlayCtrl(Srod::Playback::PAUSE, 0);
    else if (m_PlayState == Srod::Playback::STOPPED)
    {
        StopPlay();
        StartPlay(m_Filelist.at(m_CurrIdx).filePath());
    }
}

void PlayerDialog::on_StopBtn_clicked()
{
    if (m_PlayState == Srod::Playback::PAUSED || m_PlayState == Srod::Playback::PLAYING)
    {
        StopPlay();
        m_PlayState = Srod::Playback::STOPPED;
    }
    // disconnect(this, &PlayerDialog::UpdatePlayStatus, this, &PlayerDialog::UpdateStatus);
    //SROD_PV_UninitPlayback();
}

void PlayerDialog::on_VideoSlider_valueChanged(int value)
{
    if (m_LastSlider == 0)
    {
        m_LastSlider = value;
        return;
    }
    if (qAbs(value - m_LastSlider) > 50)
    {
       // PlayCtrl(Srod::Playback::SET_POSITION, value);
        float sd = value *  m_DurationMap->at(m_CurrIdx);

      //   PlayCtrl(Srod::Playback::SET_TIME, sd);

         int er = sd/1000;
         ui->CurrTime->setText(GetStringTime(er));
    }
    m_LastSlider = value;
   // PlayCtrl(Srod::Playback::RESUME, 0);
    // PlayCtrl(Srod::Playback::PAUSE, 0);
}

void PlayerDialog::on_SoundBtn_clicked(bool checked)
{

}

void PlayerDialog::on_FullBtn_clicked(bool checked)
{
    if (checked)
    {
        on_PackupBtn_clicked();
        ui->VideoCtrlWidget->setGeometry(0, 132, 1630, 44);
        ui->VideoLab->setGeometry(0, 0, 1630, 900);
        ui->VideoSlider->setGeometry(ui->VideoSlider->x(), ui->VideoSlider->y(),
                                     ui->VideoSlider->width() + 400, ui->VideoSlider->height());
        ui->StopBtn->setGeometry(ui->StopBtn->x() + 400, ui->StopBtn->y(), ui->StopBtn->width(), ui->StopBtn->height());
        ui->SpeedBtn->setGeometry(ui->SpeedBtn->x() + 400, ui->SpeedBtn->y(), ui->SpeedBtn->width(), ui->SpeedBtn->height());
        ui->CropBtn->setGeometry(ui->CropBtn->x() + 400, ui->CropBtn->y(), ui->CropBtn->width(), ui->CropBtn->height());
        ui->FullBtn->setGeometry(ui->FullBtn->x() + 400, ui->FullBtn->y(), ui->FullBtn->width(), ui->FullBtn->height());
        ui->ListBtn->setEnabled(false);
        SetUiVisible(false);
    }
    else
    {
        on_ListBtn_clicked(true);
        ui->VideoCtrlWidget->setGeometry(40, 65, 1200, 44);
        ui->VideoLab->setGeometry(40, 84, 1200, 675);
        ui->VideoSlider->setGeometry(ui->VideoSlider->x(), ui->VideoSlider->y(),
                                     ui->VideoSlider->width() - 400, ui->VideoSlider->height());
        ui->StopBtn->setGeometry(ui->StopBtn->x() - 400, ui->StopBtn->y(), ui->StopBtn->width(), ui->StopBtn->height());
        ui->SpeedBtn->setGeometry(ui->SpeedBtn->x() - 400, ui->SpeedBtn->y(), ui->SpeedBtn->width(), ui->SpeedBtn->height());
        ui->CropBtn->setGeometry(ui->CropBtn->x() - 400, ui->CropBtn->y(), ui->CropBtn->width(), ui->CropBtn->height());
        ui->FullBtn->setGeometry(ui->FullBtn->x() - 400, ui->FullBtn->y(), ui->FullBtn->width(), ui->FullBtn->height());
        ui->ListBtn->setEnabled(true);
        SetUiVisible(true);
    }
}

void PlayerDialog::SetUiVisible(bool p_state)
{
    ui->TitleLabel->setVisible(p_state);
    ui->DialogNameLab->setVisible(p_state);
    ui->CloseBtn->setVisible(p_state);
    ui->BottomLabel->setVisible(p_state);
    ui->CurrTime->setVisible(p_state);
    ui->CurrVideoLab->setVisible(p_state);
    ui->CurrVideoValue->setVisible(p_state);
    ui->ReportBtn->setVisible(p_state);
    ui->SlopeBtn->setVisible(p_state);
}

void PlayerDialog::on_PackupBtn_clicked()
{
    ui->RightWidget->setVisible(false);
    ui->ListBtn->setVisible(true);
}

void PlayerDialog::on_ListBtn_clicked(bool checked)
{
    ui->RightWidget->setVisible(true);
    ui->ListBtn->setVisible(false);
}

void PlayerDialog::on_CloseBtn_clicked()
{
    StopPlay();
    disconnect(this, &PlayerDialog::UpdatePlayStatus, this, &PlayerDialog::UpdateStatus);
    SROD_PV_UninitPlayback();
    close();
}

void PlayerDialog::InitPlayList()
{
    int i = 0;
    foreach (QFileInfo fileInfo, m_Filelist)
    {
       // QImage preview;
       // preview = QImage(1920, 1080, QImage::Format_RGBA8888);
        QWidget* delegate = CreateItem(m_PixmapMap->at(i), fileInfo, GetStringTime(m_DurationMap->at(i)), i == m_CurrIdx);
        m_ItemList.append(delegate);
        QListWidgetItem* item = new QListWidgetItem(ui->VideoListWidget);
        item->setSizeHint(QSize(325, 100));
        ui->VideoListWidget->addItem(item);
        ui->VideoListWidget->setItemWidget(item, delegate);
        InitImageList(fileInfo, i);
        i++;
    }
   // m_FirstPlayFile = m_Filelist.at(m_CurrIdx).filePath();
    ui->VideoListWidget->setCurrentRow(m_CurrIdx);
}

QWidget* PlayerDialog::CreateItem(QPixmap* p_Image, QFileInfo p_Fileinfo, QString p_Duration, bool p_selected)
{
    QWidget* wid = new QWidget(ui->VideoListWidget);
    wid->setGeometry(0, 0, 325, 100);
    QLabel* ImageLab = new QLabel(wid);
    ImageLab->setObjectName("ImageLab");
    ImageLab->setGeometry(20, 10, 80, 80);
    QLabel* NameLab = new QLabel(wid);
    NameLab->setObjectName("NameLab");
    NameLab->setGeometry(120, 20, 200, 16);
    QLabel* DurationLab = new QLabel(wid);
    DurationLab->setGeometry(120, 46, 200, 16);
    QLabel* TimeLab = new QLabel(wid);
    TimeLab->setGeometry(120, 72, 200, 16);

    ImageLab->setPixmap(*p_Image);
    ImageLab->setScaledContents(true);
    NameLab->setText(p_Fileinfo.fileName());
    NameLab->setToolTip(NameLab->text());
    DurationLab->setText(p_Duration);
    TimeLab->setText(p_Fileinfo.metadataChangeTime().toString("yyyy-MM-dd hh:mm:ss"));
    if (p_selected)
        LoadStyleSheet(wid, ":/uistyle/media/playerlistselected.qss");
    else
        LoadStyleSheet(wid, ":/uistyle/media/playerlist.qss");
    return wid;
}

int PlayerDialog::StartPlay(const QString p_FilePath)
{
   // QEventLoop eventLoop;
//    m_Dialog->set_btn_cancel(false);
//    m_Dialog->show();
//    connect(m_Dialog,&WaitDialog::cancel_waiting_signal,this,[=](){
//        m_Dialog->close();
//    });
    SROD_PV_InitPlayback((unsigned long)ui->VideoLab->winId(), PlaybackCallback, this);
    char buf[1024] = {0};
    int len = 0;
    Srod::PipeVideo::VideoRecord mediaInfo;
    QString strName = p_FilePath;
    strName.replace("/", "\\");
    PlayCtrl(Srod::Playback::SET_RATE, 1000);
    mediaInfo.set_id("0");
    mediaInfo.set_username("admin");
    mediaInfo.set_file_name(strName.toStdString().c_str());
    mediaInfo.set_updated_ts(0);
    len = mediaInfo.ByteSizeLong();
    mediaInfo.SerializeToArray(buf, 1024);
    ui->CurrVideoValue->setText(m_Filelist.at(m_CurrIdx).baseName());
    ui->CurrVideoValue->setToolTip(ui->CurrVideoValue->text());
    int ret = SROD_PV_StartPlayback(buf, len);
    SetImageUI(m_CurrIdx, true);
    return ret;
}

int PlayerDialog::StopPlay()
{
    SROD_PV_UninitPlayback();
    SROD_PV_StopPlayback();
    ui->CurrVideoValue->clear();
    ui->CurrTime->setText("00:00:00");
    ui->PlayBtn->setChecked(false);
    ui->VideoSlider->setValue(0);
    return 0;
}

int PlayerDialog::PlayCtrl(Srod::Playback::PLAYBACK_CTRL_TYPE p_Type, int p_Value)
{
    char buf[1024] = {0};
    int len = 0;
    Srod::Playback::PlaybackCtrlParam playCtrl;
    playCtrl.set_type(p_Type);
    playCtrl.set_param(p_Value);
    len = playCtrl.ByteSizeLong();
    playCtrl.SerializeToArray(buf, 1024);
    if (p_Type == Srod::Playback::SET_RATE)
    {
        QString SpeedStyle = PLAYER_SPEED_STYLE;
        switch (p_Value)
        {
        case 500:
            SpeedStyle.replace("2-1", "2-7");
            SpeedStyle.replace("2-2", "2-8");
            break;
        case 1000:
            break;
        case 1500:
            SpeedStyle.replace("2-1", "2-3");
            SpeedStyle.replace("2-2", "2-4");
            break;
        case 2000:
            SpeedStyle.replace("2-1", "2-5");
            SpeedStyle.replace("2-2", "2-6");
            break;
        }
        ui->SpeedBtn->setStyleSheet(SpeedStyle);
    }
    return SROD_PV_PlaybackCtrl(buf, len);
}

void PlayerDialog::InitImageList(const QFileInfo p_info, int p_idx)
{
    QString dbPath = p_info.filePath().split(".").at(0) + ".db";
    QFileInfo db(dbPath);
    if (!db.isFile())
        return;
    int dbType = 1;
    if (m_Language == "en")
        dbType = 2;
    if (SROD_PV_InitDataService(dbType, dbPath.toStdString().c_str()) != 0)
        return;
    char buf[20480] = {0};
    int len = 20480;
    Srod::PipeVideo::BugList temp;
    std::string array = p_info.fileName().toStdString();
    if (SROD_PV_QueryAllBugs(dbType, array.c_str(), buf, &len) != 0)
        return;
    if (PBSerializer<Srod::PipeVideo::BugList>::ParseFromArray(temp, buf, len) != 0)
        return;
    int BugCnt = temp.bugs_size();
    if (BugCnt <= 0 || BugCnt > 15)
        return;

    QList<QWidget*>* pList = new QList<QWidget*>();
    for (int i = 0; i < BugCnt; i++)
    {
        QString imagePath = p_info.absolutePath() + "/" + temp.bugs(i).image_id().c_str();
        VideoBtn* videoWdt = new VideoBtn(imagePath, temp.bugs(i).time_in_video(), m_DurationMap->at(p_idx), ui->widget);
        connect(videoWdt, &VideoBtn::SigClick, this, &PlayerDialog::SlotImageClick);
        float scale = temp.bugs(i).time_in_video() / (m_DurationMap->at(p_idx) + 0.0);
        int nX = scale * 860 + 80;
        videoWdt->setGeometry(nX, 20, 52, 55);
        videoWdt->lower();
        videoWdt->hide();
        pList->append(videoWdt);
    }
    m_ImageMap[p_idx] = pList;
}

void PlayerDialog::ClearVideoList()
{
    for (int i = ui->VideoListWidget->count(); i > 0 ; i--)
    {
        QListWidgetItem* temp = ui->VideoListWidget->item(i - 1);
        ui->VideoListWidget->removeItemWidget(temp);
        delete temp;
    }
    ui->VideoListWidget->clear();
}

void PlayerDialog::SetImageUI(int p_idx, bool p_state)
{
    if (m_ImageMap.find(p_idx) != m_ImageMap.end())
    {
        QList<QWidget*>* pList = m_ImageMap[m_CurrIdx];
        for (int i = 0; i < pList->count(); i++)
        {
            if (p_state)
            {
                pList->at(i)->raise();
                pList->at(i)->show();
            }
            else
            {
                pList->at(i)->lower();
                pList->at(i)->hide();
            }
        }
    }
}

void PlayerDialog::on_VideoListWidget_doubleClicked(const QModelIndex &index)
{ 
    StopPlay();
    int newIdx = index.row();
    if(m_DurationMap->at(newIdx) == 0 && m_Filelist.at(newIdx).filePath().contains(".mp4"))
    {
        WarningDialog warn;
        warn.SetBody(tr("视频文件已损坏，请更换资源播放"));
        warn.SetTitle(tr("提示"));
        int ret = warn.exec();
        if (ret == QDialog::Rejected || ret == QDialog::Accepted)
            return;
    }
    ui->VideoListWidget->setEnabled(false);
    m_currentPix = m_PixmapMap->at(newIdx);
    LoadStyleSheet(m_ItemList.at(m_CurrIdx), ":/uistyle/media/playerlist.qss");
    ui->VideoListWidget->setCurrentRow(newIdx);
    LoadStyleSheet(m_ItemList.at(newIdx), ":/uistyle/media/playerlistselected.qss");
    SetImageUI(m_CurrIdx, false);
    m_CurrIdx = newIdx;

    StartPlay(m_Filelist.at(m_CurrIdx).filePath());
    if (m_DoubleclickTimer == nullptr)
        m_DoubleclickTimer = new QTimer(this);
    connect(m_DoubleclickTimer, &QTimer::timeout, this, &PlayerDialog::SlotEnableDoubleclick);
    m_DoubleclickTimer->setSingleShot(true);
    m_DoubleclickTimer->start(2000);

}

void PlayerDialog::SlotFirstPlay()
{
    m_FirstPlay->stop();
    StartPlay(m_FirstPlayFile);
    delete m_FirstPlay;
    m_FirstPlay = nullptr;
    ui->CloseBtn->setEnabled(true);
}

void PlayerDialog::on_SpeedBtn_clicked()
{
    if (m_CurrentSpeed == 500)
        m_CurrentSpeed += 1000;
    else if (m_CurrentSpeed == 1000)
        m_CurrentSpeed = 500;
    else if (m_CurrentSpeed == 2000)
        m_CurrentSpeed = 1000;
    else
        m_CurrentSpeed += 500;
    PlayCtrl(Srod::Playback::SET_RATE, m_CurrentSpeed);
}

void PlayerDialog::on_CropBtn_clicked()
{
    if (m_PlayState == Srod::Playback::STOPPED)
        return;
    char buf[512] = {0};
    int len = 512;
    ui->CropBtn->setEnabled(false);
    QString fileName = "/Record" + QDateTime::currentDateTime().toString("yyyyMMddhhmmss") + ".jpg";
    QString ImageName = m_Filelist.at(m_CurrIdx).absolutePath() + fileName;
    ImageName.replace("/", "\\");
    int ret = SROD_PV_PlaybackSnapshot(ImageName.toStdString().c_str(), buf, &len);
    if (ret != 0)
        return;
    if (m_PlayState == Srod::Playback::PLAYING)
        PlayCtrl(Srod::Playback::PAUSE, 0);
    QFileInfo fInfo(ImageName);
    PhotoEditor photoPage(fInfo, m_Language, m_Standard);
    photoPage.SetPhotoInfo("", "", GetStringTime(m_LastPlayTime));
    photoPage.SetVideoName(m_Filelist.at(m_CurrIdx).fileName());
    photoPage.LoadTimerStart();
    if (photoPage.exec() != QDialog::Accepted)
        QFile::remove(ImageName);
    VideoBtn* videoWdt = new VideoBtn(ImageName, m_LastPlayTime, m_DurationMap->at(m_CurrIdx), ui->widget);
    connect(videoWdt, &VideoBtn::SigClick, this, &PlayerDialog::SlotImageClick);
    float scale = m_LastPlayTime / (m_DurationMap->at(m_CurrIdx) + 0.0);
    int nX = scale * 860 + 80;
    videoWdt->setGeometry(nX, 20, 52, 55);
    videoWdt->raise();
    videoWdt->show();
    if (m_ImageMap.find(m_CurrIdx) == m_ImageMap.end())
        m_ImageMap[m_CurrIdx] = new QList<QWidget*>;
    m_ImageMap[m_CurrIdx]->append(videoWdt);
    ui->CropBtn->setEnabled(true);
    SigRecordCrop(ImageName);
}

void PlayerDialog::on_TestBtn_clicked()
{
    char buf[512] = {0};
    int len = 512;


    timer->setInterval(20);

    connect(timer,&QTimer::timeout,[&]{
        if(cc > 100)
        {
            timer->stop();
            QMessageBox box;
            box.setText("ok");
            box.exec();
            return;
        }
        QString fileName = "/Record" + QDateTime::currentDateTime().toString("yyyyMMddhhmmsszzz") + ".jpg";
        QString ImageName = m_Filelist.at(m_CurrIdx).absolutePath() + fileName;
        ImageName.replace("/", "\\");
        int ret = SROD_PV_PlaybackSnapshot(ImageName.toStdString().c_str(), buf, &len);
         QFileInfo fInfo(ImageName);
        PhotoEditor photoPage(fInfo, m_Language, m_Standard);
        photoPage.SetPhotoInfo("", "", GetStringTime(m_LastPlayTime));
        photoPage.SetVideoName(m_Filelist.at(m_CurrIdx).fileName());
       // photoPage.test();

        std::string aa = photoPage. m_CurrentVideo.toStdString();
        m_BugInfo.set_video_id(aa);
       // photoPage.m_BugInfo.set_image_id
        photoPage. m_BottomFormEn->GetText(&m_BugInfo);
        photoPage.m_DefectFormEn->GetText(&m_BugInfo);
        photoPage.m_BugInfo = m_BugInfo;
        photoPage.SaveBug();
        cc++;
    });
    timer->start();
}

void PlayerDialog::on_ReportBtn_clicked()
{
    //海外版才会生成简易报告
    if (m_Language != "en")
    {
        WarningDialog dia;
        dia.SetTitle(tr("提示"));
        dia.SetBody(tr("功能开发中..."));
        dia.exec();
        return;
    }
    WarningDialog dia;
    if (m_PlayState != Srod::Playback::STOPPED)
    {
        dia.SetTitle(tr("提示"));
        dia.SetBody(tr("请先停止视频，然后生成报告"));
        dia.exec();
        return;
    }
    //获取到该视频对应的路径
    QString filepath =  m_Filelist[m_CurrIdx].dir().path();
//    QStringList imagesList; //所有的jpg文件
//    QDir dir(filepath);//当前程序工作路径 作为目录路径
//    if (!dir.exists())
//        return;
//    dir.setFilter(QDir::Files | QDir::NoSymLinks);
//    QStringList filters;
//    filters << "*.png" << "*.jpg";
//    dir.setNameFilters(filters);
//    imagesList = dir.entryList();
    //查找该视频有无缺陷
     QList<QWidget*>* videolist = m_ImageMap.value(m_CurrIdx);


    if (videolist == nullptr)
    {
        dia.SetTitle(tr("提示"));
        dia.SetBody(tr("该视频暂无对应缺陷，无法生成报告"));
        dia.exec();
        return;
    }

   // QStringList list = filepath.split("/");
    if(m_Filelist.size() <1)
        return;
    QStringList list = m_Filelist.at(m_CurrIdx).filePath().split("/");
    m_Dbpath = filepath + "/" + list.at(list.size() - 1);
    m_Dbpath.replace("mp4","db");
    QFileInfo DBfile(m_Dbpath);
    if (!DBfile.isFile())
    {
        dia.SetTitle(tr("提示"));
        dia.SetBody(tr("数据库缺失或损坏，无法生成报告"));
        dia.exec();
        return;
    }
    BugReportWidget dlg(m_Dbpath, m_currentPix);
    dlg.exec();

}

void PlayerDialog::on_SlopeBtn_clicked()
{
    WarningDialog dia;
    if (m_PlayState != Srod::Playback::STOPPED)
    {
        dia.SetTitle(tr("提示"));
        dia.SetBody(tr("请先停止视频，然后生成报告"));
        dia.exec();
        return;
    }
    //获取到该视频对应的路径
    QString filepath =  m_Filelist[m_CurrIdx].dir().path();
    QStringList list = m_Filelist.at(m_CurrIdx).filePath().split("/");
    m_Dbpath = filepath + "/" + list.at(list.size() - 1);
    m_Dbpath.replace("mp4","db");
    QFileInfo DBfile(m_Dbpath);
    if (!DBfile.isFile())
    {
        dia.SetTitle(tr("提示"));
        dia.SetBody(tr("数据库缺失或损坏，无法生成报告"));
        dia.exec();
        return;
    }
    SlopeFormWidget  wid(m_Dbpath, m_Language);
    wid.exec();
}

