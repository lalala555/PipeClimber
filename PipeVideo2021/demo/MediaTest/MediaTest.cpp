#include "MediaTest.h"
#include "SrodPlayerApi.h"
#include "SrodMediaApi.h"
#include <QDateTime>
#include <QTimer>
#include "SrodError.pb.h"

MediaTest::MediaTest(QWidget* parent)
    : QMainWindow(parent)
    , m_playerHandle(0)
    , m_mediaHandle(0)
    , m_playerHandle_2(0)
    , m_mediaHandle_2(0)
{
    ui.setupUi(this);
    ui.ckbEnable->setChecked(true);
    ui.editUrl->setText("192.168.16.251");
    ui.editUser->setText("admin");
    ui.editPwd->setText("admin123");

    ui.ckbEnable_2->setChecked(false);
    ui.editUrl_2->setText("192.168.1.61");
    ui.editUser_2->setText("admin");
    ui.editPwd_2->setText("");

    m_mediaStatus = Media_Stop;
    m_recordStatus = Srod::PipeVideo::RECORD_IDLE;
    enableBtn();

    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(on_timerModify()));
    connect(this, SIGNAL(sig_RecordStatus(int, int, long long)), this, SLOT(on_RecordStatus(int, int, long long)));
    m_nModifyCnt = 0;
}

MediaTest::~MediaTest()
{
    on_btnStop_clicked();
    if (0 != m_playerHandle)
        SROD_Player_Uninit(m_playerHandle);
    if (0 != m_playerHandle_2)
        SROD_Player_Uninit(m_playerHandle_2);
}

void MediaTest::enableBtn()
{
    ui.btnPlay->setEnabled(Media_Stop == m_mediaStatus);
    ui.btnStop->setEnabled(Media_Stop != m_mediaStatus);
    ui.ckbModifyOSD->setEnabled(Media_Stop != m_mediaStatus);
    ui.btnStartRecord->setEnabled(Media_Running == m_mediaStatus && Srod::PipeVideo::RECORD_IDLE == m_recordStatus);
    ui.btnStopRecord->setEnabled(Media_Running == m_mediaStatus && Srod::PipeVideo::RECORD_IDLE != m_recordStatus);
    ui.btnPause->setEnabled(Media_Running == m_mediaStatus && Srod::PipeVideo::RECORD_STOP != m_recordStatus && Srod::PipeVideo::RECORD_IDLE != m_recordStatus);
    if (Srod::PipeVideo::RECORD_PAUSE == m_recordStatus)
        ui.btnPause->setText("Resume");
    else
        ui.btnPause->setText("Pause");
    ui.btnSnapshot->setEnabled(Media_Running == m_mediaStatus);
}

void MediaTest::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    auto rect = ui.wgtPlay->geometry();
    if (0 != m_playerHandle)
        SROD_Player_ResizeWindow(m_playerHandle, rect.width(), rect.height());
    auto rect_2 = ui.wgtPlay_2->geometry();
    if (0 != m_playerHandle_2)
        SROD_Player_ResizeWindow(m_playerHandle_2, rect_2.width(), rect_2.height());
}

void MediaTest::on_btnPlay_clicked()
{
    if (Qt::Checked == ui.ckbEnable->checkState())
    {
        if (0 == m_playerHandle)
        {
            SROD_Player_Enable_Hardware_Acceleration(false);
            m_playerHandle = SROD_Player_Init(1, (long long)ui.wgtPlay->winId());
            createOSD();
        }
        auto url = ui.editUrl->text().toStdString();
        auto user = ui.editUser->text().toStdString();
        auto pwd = ui.editPwd->text().toStdString();
        m_mediaHandle = SROD_Media_init(url.c_str(), user.c_str(), pwd.c_str(), 0);
        if (0 == m_mediaHandle)
            return;

        SROD_Media_OpenStream(m_mediaHandle, m_playerHandle);
    }
    if (Qt::Checked == ui.ckbEnable_2->checkState())
    {
        if (0 == m_playerHandle_2)
        {
            SROD_Player_Enable_Hardware_Acceleration(false);
            m_playerHandle_2 = SROD_Player_Init(1, (long long)ui.wgtPlay_2->winId());
            //createOSD();
        }
        auto url = ui.editUrl_2->text().toStdString();
        auto user = ui.editUser_2->text().toStdString();
        auto pwd = ui.editPwd_2->text().toStdString();
        m_mediaHandle_2 = SROD_Media_init(url.c_str(), user.c_str(), pwd.c_str(), 0);
        if (0 == m_mediaHandle_2)
            return;

        SROD_Media_OpenStream(m_mediaHandle_2, m_playerHandle_2);
    }

    m_mediaStatus = Media_Running;
    enableBtn();
}

void MediaTest::createOSD()
{
    //for (int type = Srod::PipeVideo::VIDEO_OSD_TYPE_TITLES; type <= Srod::PipeVideo::VIDEO_OSD_TYPE_TRAILER; ++type)
    //{
    //    Srod::PipeVideo::VideoOSD videoOSD;
    //    auto font = videoOSD.mutable_font();
    //    font->set_file("./fonts/simkai.ttf");
    //    font->set_color("white");
    //    font->set_size(16);
    //    videoOSD.set_effective(5);
    //    videoOSD.set_osd_type(static_cast<Srod::PipeVideo::VIDEO_OSD_TYPE>(type));
    //    auto osds = videoOSD.mutable_osds();

    //    Srod::PipeVideo::OSDField field;
    //    field.set_type(Srod::PipeVideo::OSD_FIELD_TIME);
    //    field.set_enable(true); //是否启用
    //    field.set_x(100 * type); //x坐标
    //    field.set_y(10); //y坐标
    //    field.set_text(""); //字符串
    //    osds->insert({ "incde_0", field });
    //    for (int i = 1; i < 5; ++i)
    //    {
    //        field.set_type(Srod::PipeVideo::OSD_FIELD_TEXT);
    //        field.set_y((10 + font->size()) * (i + 1));

    //        std::string strText = "osd_" + std::to_string(type) + " Text_" + std::to_string(i);
    //        field.set_text(strText);

    //        std::string index = "index_" + std::to_string(i);
    //        osds->insert({ index, field });
    //    }
    //    char data[1024] = {0};
    //    int len = videoOSD.ByteSizeLong();
    //    videoOSD.SerializeToArray(data, 1024);
    //    SROD_Player_SetOSD(m_playerHandle, data, len);
    //}
}

void MediaTest::on_btnStop_clicked()
{
    if (0 != m_mediaHandle)
    {
        if (Srod::PipeVideo::RECORD_STOP != m_recordStatus && Srod::PipeVideo::RECORD_IDLE != m_recordStatus)
            SROD_Player_StopRecord(m_playerHandle, true);

        int nRet = SROD_Media_CloseStream(m_mediaHandle, m_playerHandle);
        if (Srod::Error::SROD_ERR_SUCCESS != nRet)
            return;

        SROD_Media_uninit(m_mediaHandle);
        m_mediaHandle = 0;
    }
    if (0 != m_mediaHandle_2)
    {
        int nRet = SROD_Media_CloseStream(m_mediaHandle_2, m_playerHandle_2);
        if (Srod::Error::SROD_ERR_SUCCESS != nRet)
            return;

        SROD_Media_uninit(m_mediaHandle_2);
        m_mediaHandle_2 = 0;
    }
    m_mediaStatus = Media_Stop;
    enableBtn();
}

void MediaTest::on_btnSnapshot_clicked()
{
    ui.btnSnapshot->setEnabled(false);
    QDateTime curr = QDateTime::currentDateTime();
    QString file = curr.toString("yyyyMMdd_hhmmss");
    QString path = "./record/" + file + ".jpg";
    SROD_Player_Snapshot(m_playerHandle, path.toLatin1().data());
    ui.btnSnapshot->setEnabled(true);
}

void MediaTest::on_ckbModifyOSD_stateChanged(int state)
{
    if (m_timer->isActive())
        m_timer->stop();
    else
        m_timer->start(1000);
}

void MediaTest::on_timerModify()
{
    std::string strText = "osd_" + std::to_string(Srod::PipeVideo::OSD_FIELD_TEXT) + " Modify_" + std::to_string(m_nModifyCnt++);
    SROD_Player_ModifyOSD(m_playerHandle, Srod::PipeVideo::VIDEO_OSD_TYPE_VIDEO, "index_4", strText.c_str());
}

void MediaTest::on_btnStartRecord_clicked()
{
    if (Srod::PipeVideo::RECORD_IDLE != m_recordStatus)
        return;

    m_nRecDropCnt = 0;
    QDateTime curr = QDateTime::currentDateTime();
    QString file = curr.toString("yyyyMMdd_hhmmss");
    QString path = "./record/" + file + ".mp4";
    SROD_Player_StartRecord(m_playerHandle, path.toLatin1().data(), MediaTest::cbRecordStatus, this);
    m_recordStatus = Srod::PipeVideo::RECORD_ING;
    enableBtn();
}

void MediaTest::on_btnPause_clicked()
{
    if (Srod::PipeVideo::RECORD_ING == m_recordStatus)
    {
        SROD_Player_PauseRecord(m_playerHandle, true);
        m_recordStatus = Srod::PipeVideo::RECORD_PAUSE;
    }
    else if (Srod::PipeVideo::RECORD_PAUSE == m_recordStatus)
    {
        SROD_Player_PauseRecord(m_playerHandle, false);
        m_recordStatus = Srod::PipeVideo::RECORD_ING;
    }
    enableBtn();
}

void MediaTest::on_btnStopRecord_clicked()
{
    if (Srod::PipeVideo::RECORD_IDLE == m_recordStatus || Srod::PipeVideo::RECORD_STOP == m_recordStatus)
        return;

    SROD_Player_StopRecord(m_playerHandle, false);
    enableBtn();
}

void __stdcall MediaTest::cbRecordStatus(int status, int error, long long timestamp, void* dwUser)
{
    if (nullptr == dwUser)
        return;

    MediaTest* ptr = (MediaTest*)dwUser;
    emit ptr->sig_RecordStatus(status, error, timestamp);
}

void MediaTest::on_RecordStatus(int status, int error, long long timestamp)
{
    if (Srod::PipeVideo::RECORD_ING == status)
    {
        if (Srod::Error::SROD_ERR_SUCCESS == error)
        {
            QString str;
            str.sprintf("rec:%lld s", timestamp / 1000);
            ui.lblTimestamp->setText(str);
        }
        else if (Srod::Error::SROD_ERR_RECORD_DROP == error)
        {
            m_nRecDropCnt++;
            QString str;
            str.sprintf("drop:%d", m_nRecDropCnt);
            //ui.lblRecordDrop->setText(str);
        }
    }
    else if (Srod::PipeVideo::RECORD_STOP == status)
    {
        m_recordStatus = Srod::PipeVideo::RECORD_STOP;
        enableBtn();
    }
}
