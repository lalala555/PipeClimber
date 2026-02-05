#include "settingdialog.h"
#include "ui_settingdialog.h"
#include "SrodPipeVideoApi.h"
#include "PBSerializer.h"
#include <map>
#include <QDebug>
#include <QHBoxLayout>
#include "common.h"
#include <QMouseEvent>
#include <QColorDialog>
#include <QFileDialog>
#include <QDir>
#include "SrodMediaApi.h"
#include "SrodPlayerApi.h"
#include "warningdialog.h"
#include <QAxObject>
#include <QDateTime>
#include "joystick/srod7133cdialog.h"
#include "joystick/ctrlboxdialog.h"
#include <QTranslator>
#include <QTimer>
#include "SrodIpcApi.h"
#include "probationdialog.h"
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "waitdialog.h"
#include <QNetworkConfigurationManager>
#include <QHostInfo>
#include <joystick/joysticksettingdialog.h>
//一条OSD配置1100字节左右
#define OSD_MAX_SIZE 10240

#define USER_MAX_SIZE 2048

#define OSD_FONT                    QStringLiteral("font-size: %1px; font-family: %2; color: #%3;")
#define OSD_COLOR                   QStringLiteral("border-radius: 10px; background-color: #%1; border: 2px solid #000000;")

static QPoint lastPoint;
static bool isPressed = false;

enum OSDNameList{
    ENM_OSD_TASKLOCATION        = 1,
    ENM_OSD_TASKNAME,
    ENM_OSD_TASKNUM,
    ENM_OSD_TESTORG,
    ENM_OSD_STARTNO,
    ENM_OSD_ENDNO,
    ENM_OSD_DEPTH,
    ENM_OSD_TESTER,
    ENM_OSD_TESTDIRECTION,
    ENM_OSD_TESTDAE,
    ENM_OSD_PIPETYPE,
    ENM_OSD_PIPEMATRIAL,
    ENM_OSD_PIPELENGTH,
    ENM_OSD_PIPEDIAMETER,
    ENM_OSD_LONGITUDE,
    ENM_OSD_LATITUDE,
    ENM_OSD_ALTITUDE,
    ENM_OSD_REMAKE,
    ENM_OSD_TIME,
    ENM_OSD_DISTANCE,
    ENM_OSD_SPEED,
    ENM_OSD_ZOOM,
    ENM_OSD_SLOPE,
    ENM_OSD_TITLE
};

enum OSDPage{
    ENM_OSDPAGE_HEAD = 0,
    ENM_OSDPAGE_BODY,
    ENM_OSDPAGE_TAIL,
    ENM_OSDPAGE_NONE
};

enum VideoPropertyType{
    ENM_VIDEOPEOPERTY_ALL = 100,
    ENM_VIDEOPEOPERTY_BRIGHTNESS,
    ENM_VIDEOPEOPERTY_CONTRAST,
    ENM_VIDEOPEOPERTY_HUE,
    ENM_VIDEOPEOPERTY_SATURATION,
    ENM_VIDEOPEOPERTY_SHARPNESS,
};

SettingDialog::SettingDialog(Srod::PipeVideo::PVConfig p_cfg, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SettingDialog),
    m_PreviewThread(nullptr),
    m_PreviewObj(nullptr),
    m_VideoLab(nullptr),
    m_WarningDialog(nullptr),
    m_strstr(""),
    m_isBatch(false),
    m_PullDialog(nullptr)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground, true);
    LoadStyleSheet(ui->page1, ":/uistyle/setting/page1.qss");

    LoadStyleSheet(this, ":/uistyle/setting/setting.qss");
    qRegisterMetaType<VideoProperty>("VideoProperty");
    m_OSDTable = ui->OSDTableWidget;
    m_CurrentOSDIdx = m_OSDTable->model()->index(-1, 0);

    m_SystemCfg = p_cfg;
    for(int i = 0; i < 8; i++)
    {
        m_CalibrationA[i] = 0;
        m_CalibrationB[i] = 0;
    }
    m_NameRuleObjList.append(ui->TasknameCBox);
    m_NameRuleObjList.append(ui->TaskNumCBox);
    m_NameRuleObjList.append(ui->StartNoBox);
    m_NameRuleObjList.append(ui->PipediameterCBox);
    m_NameRuleObjList.append(ui->TestPositionBox);
    m_NameRuleObjList.append(ui->TestdirectionCBox);
    m_NameRuleObjList.append(ui->PipeTypeCBox);  
    m_NameRuleObjList.append(ui->PipematerialCBox);
    ui->TestStandardLabel->setVisible(false);
    ui->TestStandardCBox->setVisible(false);
    ui->TimeSetLabel->setVisible(false);
    ui->TimeCBox->setVisible(false);
    ui->PtzSetLabel->setVisible(false);
    ui->PtzSpeedCBox->setVisible(false);
    memset(m_NameRule, 0, 8);
    InitUI();
    LoadSystemConfig();
    LoadOSDCfg();
    LoadSystemCfg();
    LoadOSDPosition();

}

SettingDialog::~SettingDialog()
{
    delete ui;
}

void SettingDialog::LoadLastPage()
{
    m_isPreview = false;
    ui->PointLab->setVisible(false);
    for(int i = 0; i < m_PointList.count(); i++)
    {
        //if(m_PointList.at(i)->isVisible())
            m_PointList.at(i)->setVisible(false);
    }
    if(ui->PageWidget->currentIndex() == 3)
    {
        if(m_SystemCfg.device_type() == "Analog" || m_SystemCfg.device_type() == "Analog_Old")
        {
         //  emit  SigAngPreview(m_PlayerID,m_MediaHandle,m_VideoLab->winId());
           emit SigStartVideoPreview();
           emit SigGetVideoProprety();
           m_isPreview = true;
        }
       // if(m_SystemCfg.ptz_type() == "SD1050F" && !m_usbPreview)
       else  if( !m_usbPreview)
        {
            m_usbPreview = true;
            if(m_MainPlayerID > 0)
             SROD_Preview_Init(m_MainPlayerID,m_wid);
           // emit SigUsbPreview(m_PlayerID,m_MediaHandle);
        }
        m_VideoLab->setVisible(true);
        ui->VideoLabel->setVisible(true);

    }
    else
    {
          m_VideoLab->setVisible(false);
          ui->VideoLabel->setVisible(false);
    }
}

void SettingDialog::LoadSystemConfig()
{
    char strCfg[USER_MAX_SIZE] = { 0 };
    int len = USER_MAX_SIZE;
    //SROD_PV_LoadConfig(strCfg, &len);
    //PBSerializer<Srod::PipeVideo::PVConfig>::ParseFromArray(m_SystemCfg, strCfg, len);
    //memset(strCfg, 0, USER_MAX_SIZE);
    SROD_PV_UserOperation(OP_QUERY, nullptr, 0, strCfg, &len);
    PBSerializer<Srod::PipeVideo::UserList>::ParseFromArray(m_UserList, strCfg, len);
    memset(strCfg, 0, USER_MAX_SIZE);
    SROD_PV_GetCurrentUser(strCfg, &len);
    PBSerializer<Srod::PipeVideo::User>::ParseFromArray(m_CurrentUser, strCfg, len);
}

int SettingDialog::SaveSystemConfig()
{
    char strCfg[USER_MAX_SIZE] = { 0 };
    int len = USER_MAX_SIZE;

    if(m_SystemCfg.osd_index() < m_OSDTable->rowCount())
        m_SystemCfg.set_osd_index(m_OSDTable->currentRow());
    else
        m_SystemCfg.set_osd_index(0);

    if(ui->JpgCBox->isChecked())
        m_SystemCfg.set_image_format("jpg");
    else
        m_SystemCfg.set_image_format("png");
    if(ui->Mp4CBox->isChecked())
        m_SystemCfg.set_video_format("mp4");
    else
        m_SystemCfg.set_video_format("avi");
    if(ui->FilePathLEdit->text().length() > 0)
        m_SystemCfg.set_data_dir(ui->FilePathLEdit->text().toStdString());

    m_SystemCfg.set_joyhandle(m_strstr.toStdString());
    int NameRule = 0;
    for(int i = 0; i < 8; i++)
    {
        NameRule |= (m_NameRule[i] << i);
    }
    m_SystemCfg.set_name_rule(NameRule);

    int unitIdx = ui->DistanceCBox->currentIndex();
    QString strUnit = "meter";
    if(unitIdx == 1)
        strUnit = "foot";
    m_SystemCfg.set_meter_unit(strUnit.toStdString());
    unitIdx = ui->SpeedCBox->currentIndex();
    strUnit = "second";
    if(unitIdx == 1)
        strUnit = "minute";
    m_SystemCfg.set_speed_unit(strUnit.toStdString());
    int languageIdx = ui->LanguageCBox->currentIndex();
    QString strLanguage("zh_CN");
    QString qm = "./language/PipeVideoUI_zh_CN.qm";
    if(languageIdx == 1)
    {
        strLanguage = "zh_HK";
    }
    else if(languageIdx == 2)
    {
        strLanguage = "en";
        qm = "./language/PipeVideoUI_en.qm";
    }
    if(m_SystemCfg.language() != strLanguage.toStdString())
    {
        QTranslator m_Translator;
        m_SystemCfg.set_language(strLanguage.toStdString());
        qApp->removeTranslator(&m_Translator);
        m_Translator.load(qm);
        qApp->installTranslator(&m_Translator);
        ui->retranslateUi(this);
        emit SigLanguageChange(languageIdx);
    }
    PBSerializer<Srod::PipeVideo::PVConfig>::SerializeToArray(m_SystemCfg, strCfg, &len);
    Srod::PipeVideo::SYSTEM_THEME_TYPE theme = Srod::PipeVideo::THEME_LIGHT;
    if(ui->ThemeCBox->currentIndex() == 0)
        theme = Srod::PipeVideo::THEME_LIGHT;
     if(ui->ThemeCBox->currentIndex() == 1)
         theme = Srod::PipeVideo::THEME_DARK;
    if(theme == m_SystemCfg.theme())
    {

    }
    else
    {
        m_SystemCfg.set_theme(theme);
        emit SigThemeChange(theme);
        LoadStyleSheet(ui->page2, ":/uistyle/setting/page2.qss");
    }
    //新增保存遥控器类型，重启后生效
    int32_t currIdx = ui->JoystickCBox->currentIndex();
    //改变
//   if(currIdx != m_SystemCfg.joystick_type())
 // {
       if(currIdx == 0)
       {
           emit SigDisconnectJoy(true);
       }
//       if(currIdx == 3)
//       {
//           emit SigDisconnectJoy(false);
//       }

  // }
   m_SystemCfg.set_joystick_type(currIdx);

    PBSerializer<Srod::PipeVideo::PVConfig>::SerializeToArray(m_SystemCfg, strCfg, &len);
    PBSerializer<Srod::PipeVideo::PVConfig>::SerializeToArray(m_SystemCfg, strCfg, &len);
    return  SROD_PV_SaveConfig(strCfg, len);

}

void SettingDialog::OSDConfig(int p_type)
{
    char strCfg[OSD_MAX_SIZE] = { 0 };
    int len = OSD_MAX_SIZE;
    if(p_type == OP_QUERY)
    {
        if(0 != SROD_PV_VideoOSDOperation(p_type, nullptr, 0, strCfg, &len))
            FillDefaultValue();
        else
            PBSerializer<Srod::PipeVideo::VideoOSDList>::ParseFromArray(m_OSDdata, strCfg, len);
        if(m_OSDdata.osds_size() <= 0)
            return;
        for(int i = 0; i < m_OSDdata.osds_size(); i++)
        {
            m_OSDTable->insertRow(i);
            for(int j = 0; j < m_OSDTable->columnCount(); j++)
            {
                QTableWidgetItem *item = new QTableWidgetItem(QString(""));
                if(j == 0)
                    item->setText(m_OSDdata.osds(i).id().c_str());
                else
                {
                    auto iter = m_OSDdata.osds(i).osds().find(m_OSDNameList.at(j - 1));
                    QString text = iter->second.text().c_str();
                    item->setText(text.mid(text.indexOf(":") + 1));
                }
                m_OSDTable->setItem(i, j, item);
                m_OSDTable->item(i, j)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            }
        }
    }
    else if(p_type == OP_DELETE)
    {
        int len = m_OSDdata.osds(m_OSDTable->currentRow()).ByteSizeLong();
        m_OSDdata.osds(m_OSDTable->currentRow()).SerializeToArray(strCfg, OSD_MAX_SIZE);
        SROD_PV_VideoOSDOperation(p_type, strCfg, len, nullptr, 0);
    }
}

void SettingDialog::CloseDialog()
{
    ui->OSDTabWidget->clear();
    ui->OSDTableWidget->clear();
    ui->CalibrationTableWidget->clear();
}

void SettingDialog::SetCalibration(const CarCalibrating &p_car, int p_type)
{
    if(p_type == ENM_CALIBRATION_TOP)
    {
        m_TopPressure = p_car.TopPressure.attribute().pressure_calibrating();
        GetAB(m_TopPressure.measure_low(), m_TopPressure.measure_high(), m_TopPressure.calibrating_low(),
              m_TopPressure.calibrating_high(), m_CalibrationA[1], m_CalibrationB[1]);
        SetCalibrationValue(ENM_CALIBRATION_TOP, m_TopPressure);
    }
    else if(p_type == ENM_CALIBRATION_DOWN)
    {
        m_DownPressure = p_car.DownPressure.attribute().cabin_pressure_calibrating();
        GetAB(m_DownPressure.measure_low(), m_DownPressure.measure_high(), m_DownPressure.calibrating_low(),
              m_DownPressure.calibrating_high(), m_CalibrationA[2], m_CalibrationB[2]);
        SetCalibrationValue(ENM_CALIBRATION_DOWN, m_DownPressure);
    }
    else if(p_type == ENM_CALIBRATION_LIFT)
    {
        m_LiftPressure = p_car.LiftPressure.attribute().lifter_pressure_calibrating();
        GetAB(m_LiftPressure.measure_low(), m_LiftPressure.measure_high(), m_LiftPressure.calibrating_low(),
              m_LiftPressure.calibrating_high(), m_CalibrationA[3], m_CalibrationB[3]);
        SetCalibrationValue(ENM_CALIBRATION_LIFT, m_LiftPressure);
    }
    else if(p_type == ENM_CALIBRATION_PITCH)
    {
        m_PitchAngle = p_car.PitchAngle.attribute().pitch_calibrating();
        GetAB(m_PitchAngle.measure_low(), m_PitchAngle.measure_high(), m_PitchAngle.calibrating_low(),
              m_PitchAngle.calibrating_high(), m_CalibrationA[4], m_CalibrationB[4]);
        SetCalibrationValue(ENM_CALIBRATION_PITCH, m_PitchAngle);
    }
    else if(p_type == ENM_CALIBRATION_ROLL)
    {
        m_RollAngle = p_car.RollAngle.attribute().roll_calibrating();
        GetAB(m_RollAngle.measure_low(), m_RollAngle.measure_high(), m_RollAngle.calibrating_low(),
              m_RollAngle.calibrating_high(), m_CalibrationA[5], m_CalibrationB[5]);
        SetCalibrationValue(ENM_CALIBRATION_ROLL, m_RollAngle);
    }
    else if(p_type == ENM_CALIBRATION_HEIGHT)
    {
        m_Height = p_car.Height.attribute().lifter_height_calibrating();
        GetAB(m_Height.measure_low(), m_Height.measure_high(), m_Height.calibrating_low(),
          m_Height.calibrating_high(), m_CalibrationA[6], m_CalibrationB[6]);
        SetCalibrationValue(ENM_CALIBRATION_HEIGHT, m_Height);
    }
}

void SettingDialog::SetCalibration(const Srod::Device::PtzAttributeParam &p_ptz)
{
    m_PtzPressure = p_ptz.attribute().pressure_calibrating();
    GetAB(m_PtzPressure.measure_low(), m_PtzPressure.measure_high(), m_PtzPressure.calibrating_low(),
          m_PtzPressure.calibrating_high(), m_CalibrationA[7], m_CalibrationB[7]);
    SetCalibrationValue(ENM_CALIBRATION_PTZ, m_PtzPressure);
}

void SettingDialog::SetPull(QList<int> &values)
{
   m_PullDialog->SetPull(values);
}

void SettingDialog::SetEle(int value1,int value2)
{
   m_PullDialog->SetEle(value1,value2);
}

void SettingDialog::SetCalibrationOld(const Srod::Device::CalibratingParam &param, int p_type)
{
    if(p_type == ENM_CALIBRATION_TOP)
    {
        m_TopPressure = param;
        GetAB(m_TopPressure.measure_low(), m_TopPressure.measure_high(), m_TopPressure.calibrating_low(),
              m_TopPressure.calibrating_high(), m_CalibrationA[1], m_CalibrationB[1]);
        SetCalibrationValue(ENM_CALIBRATION_TOP, m_TopPressure);
    }
    else if(p_type == ENM_CALIBRATION_DOWN)
    {
        m_DownPressure = param;
        GetAB(m_DownPressure.measure_low(), m_DownPressure.measure_high(), m_DownPressure.calibrating_low(),
              m_DownPressure.calibrating_high(), m_CalibrationA[2], m_CalibrationB[2]);
        SetCalibrationValue(ENM_CALIBRATION_DOWN, m_DownPressure);
    }
    else if(p_type == ENM_CALIBRATION_LIFT)
    {
        m_LiftPressure = param;
        GetAB(m_LiftPressure.measure_low(), m_LiftPressure.measure_high(), m_LiftPressure.calibrating_low(),
              m_LiftPressure.calibrating_high(), m_CalibrationA[3], m_CalibrationB[3]);
        SetCalibrationValue(ENM_CALIBRATION_LIFT, m_LiftPressure);
    }
    else if(p_type == ENM_CALIBRATION_PITCH)
    {
        m_PitchAngle = param;
        GetAB(m_PitchAngle.measure_low(), m_PitchAngle.measure_high(), m_PitchAngle.calibrating_low(),
              m_PitchAngle.calibrating_high(), m_CalibrationA[4], m_CalibrationB[4]);
        SetCalibrationValue(ENM_CALIBRATION_PITCH, m_PitchAngle);
    }
    else if(p_type == ENM_CALIBRATION_ROLL)
    {
        m_RollAngle = param;
        GetAB(m_RollAngle.measure_low(), m_RollAngle.measure_high(), m_RollAngle.calibrating_low(),
              m_RollAngle.calibrating_high(), m_CalibrationA[5], m_CalibrationB[5]);
        SetCalibrationValue(ENM_CALIBRATION_ROLL, m_RollAngle);
    }
    else if(p_type == ENM_CALIBRATION_HEIGHT)
    {
        m_Height = param;
        GetAB(m_Height.measure_low(), m_Height.measure_high(), m_Height.calibrating_low(),
          m_Height.calibrating_high(), m_CalibrationA[6], m_CalibrationB[6]);
        SetCalibrationValue(ENM_CALIBRATION_HEIGHT, m_Height);
    }
}

void SettingDialog::SetCalibration(const Srod::Device::CableCarAttributeParam &p_Cablecar)
{
    m_MeterCalib = p_Cablecar.attribute().meter_calibrating();
    GetAB(m_MeterCalib.measure_low(), m_MeterCalib.measure_high(), m_MeterCalib.calibrating_low(),
          m_MeterCalib.calibrating_high(), m_CalibrationA[0], m_CalibrationB[0]);
    SetCalibrationValue(ENM_CALIBRATION_METER, m_MeterCalib);
}

void SettingDialog::SetCalibrationValue(const int p_value)
{
    if(ui->MeasureLBtn->isChecked())
        ui->MeasureLValue->setText(QString::number(p_value));
    else
        ui->MeasureHValue->setText(QString::number(p_value));
}

Srod::PipeVideo::VideoOSD SettingDialog::GetCurrentOSD()
{
    return m_OSDdata.osds(m_CurrentOSDIdx.row());
}

QString SettingDialog::GetCurrentPipeNo()
{
    auto osdMap = m_OSDdata.osds(m_CurrentOSDIdx.row()).osds();
    QString pipeNo = osdMap[m_OSDNameList.at(ENM_OSD_STARTNO)].text().c_str();
    return pipeNo.mid(pipeNo.indexOf(":") + 1);
}

QString SettingDialog::GetNameRule()
{
    return m_CurrentNameRule;
}

QString SettingDialog::GetNameRuleNew()
{
    auto osdMap = m_OSDdata.osds(m_CurrentOSDIdx.row()).osds();
      QString  strTemp1 = osdMap[m_OSDNameList.at(ENM_OSD_TASKNAME - 1)].text().c_str();
      QString str1 = strTemp1.mid(strTemp1.indexOf(":") + 1);
      QString  strTemp2 = osdMap[m_OSDNameList.at(ENM_OSD_TASKLOCATION - 1)].text().c_str();
      QString str2 = strTemp2.mid(strTemp2.indexOf(":") + 1);
      return str1 +"_" + str2;
}

QString SettingDialog::GetLocation()
{
    auto osdMap = m_OSDdata.mutable_osds(m_CurrentOSDIdx.row())->mutable_osds();
    QString strTemp = (*osdMap)[m_OSDNameList.at(ENM_OSD_TASKLOCATION - 1)].text().c_str();
    QString location =  strTemp.mid(strTemp.indexOf(":") + 1);
    return location;
}

void SettingDialog::SelectPage(int p_idx)
{
    if(p_idx == 0)
        on_OSDSetBtn_clicked(true);
    else if(p_idx == 1)
        on_SystemSetBtn_clicked(true);
    else if(p_idx == 2)
        on_UserSetBtn_clicked(true);
    else if(p_idx == 3)
        on_OtherSetBtn_clicked(true);
    else if(p_idx == 4)
        on_AdvancedSetBtn_clicked(true);
}


void SettingDialog::SetCablecarVer(QString p_ver)
{
    m_CablecarVer = p_ver;
}

void SettingDialog::SetCarTopVer(QString p_ver)
{
    m_CarTopVer = p_ver;
}

void SettingDialog::SetCarLowVer(QString p_ver)
{
    m_CarLowVer = p_ver;

}

void SettingDialog::SetPtzVer(QString p_ver)
{
    m_PtzVer = p_ver;
}

void SettingDialog::ShowDeviceVer()
{
    ui->CablecarVer->setText(m_CablecarVer);
    ui->CarTopVer->setText(m_CarTopVer);
    ui->CarLowVer->setText(m_CarLowVer);
    ui->PtzVer->setText(m_PtzVer);
}

bool SettingDialog::eventFilter(QObject *watched, QEvent *event)
{
    if(QString(watched->metaObject()->className()) == "QLabel")
    {
        QLabel *label = qobject_cast<QLabel*>(watched);
        QMouseEvent *mouseEvent =  static_cast<QMouseEvent*>(event);
        if(event->type() == QEvent::MouseButtonPress)
        {
            if(label->rect().contains(mouseEvent->pos()) && mouseEvent->button() == Qt::LeftButton )
            {
                lastPoint = mouseEvent->pos();
                isPressed = true;
                return true;
            }
        }
        else if(event->type() == QEvent::MouseMove && isPressed)
        {
            QWidget * parentWidget = qobject_cast<QWidget*>(watched->parent());
            int dx = mouseEvent->pos().x() - lastPoint.x();
            int dy = mouseEvent->pos().y() - lastPoint.y();
            if(((label->x() + dx) > (0 - 20))&&
               ((label->x() + dx) < (parentWidget->width() -40))&&
               ((label->y() + dy) > (0 + 5))&&
               ((label->y() + dy) < (parentWidget->height() -40)))
            {
                label->move(label->x() + dx, label->y() + dy);
                return true;
            }
        }
        else if(event->type() == QEvent::MouseButtonRelease && isPressed)
        {
            int currRow = m_OSDTable->currentRow();
            auto osdMap = m_OSDdata.mutable_osds(currRow)->mutable_osds();
            int i = 0;
            for(; i < OSD_COUNT; i++)
            {
                if((uint)label == (uint)m_OSDPosition[i])
                    break;
            }
            switch(m_CurrentOSDTitle)
            {
            case::ENM_OSDPAGE_HEAD:
                (*osdMap)[m_OSDNameList.at(i)].mutable_head_pos()->set_x(label->x());
                (*osdMap)[m_OSDNameList.at(i)].mutable_head_pos()->set_y(label->y());
                break;
            case::ENM_OSDPAGE_BODY:
                (*osdMap)[m_OSDNameList.at(i)].mutable_body_pos()->set_x(label->x());
                (*osdMap)[m_OSDNameList.at(i)].mutable_body_pos()->set_y(label->y());
                break;
            case::ENM_OSDPAGE_TAIL:
                (*osdMap)[m_OSDNameList.at(i)].mutable_tail_pos()->set_x(label->x());
                (*osdMap)[m_OSDNameList.at(i)].mutable_tail_pos()->set_y(label->y());
                break;
            }
            isPressed = false;
            return true;
        }
    }
    return false;
}

void SettingDialog::InitUI()
{
    m_isPreview = false;
    ui->LiftZeroBtn->setVisible(false);
    ui->LiftUpBtn->setVisible(false);
    ui->LiftDownBtn->setVisible(false);
    ui->PtzCenterBtn->setVisible(false);
    //QRegExpValidator* Rule1 = new QRegExpValidator(QRegExp("^[0-9A-Za-z_]+$"), this);
    QRegExpValidator* Rule3 = new QRegExpValidator(QRegExp("[\u4e00-\u9fa5a-zA-Z0-9/#\\\[\\\].`~!@#$%^&()_+-=;',{}]+$"), this);
    QDoubleValidator *floatVal = new QDoubleValidator(0.0, 9999.99, 2, this);
    QRegExpValidator* Rule5 = new QRegExpValidator(QRegExp("[a-zA-Z0-9.]+$"), this);

    QIntValidator *intval = new QIntValidator(0,100,this);
    intval->setRange(0,100);
    ui->SoftwareLEdit->setText("V2.142");
    ui->TaskNameValue->setValidator(Rule3);
    ui->TestCompanyValue->setValidator(Rule3);
    ui->TestingStaffValue->setValidator(Rule3);
    ui->TaskNumValue->setValidator(Rule3);
    ui->PipeTypeValue->setValidator(Rule3);
    ui->LongitudeValue->setValidator(Rule5);
    ui->LatitudeValue->setValidator(Rule5);
    ui->AltitudeValue->setValidator(Rule5);
    ui->PipeMaterialValue->setValidator(Rule3);
    ui->StartNoValue->setValidator(Rule3);
    ui->StopNoValue->setValidator(Rule3);
    ui->PipeLengthValue->setValidator(Rule5);
    ui->PipeDiameterValue->setValidator(Rule5);
    ui->WellDeepValue->setValidator(Rule5);
    ui->RemarkValue->setValidator(Rule3);
    ui->TestingLocationValue->setValidator(Rule3);
    ui->BrightnessValue->setValidator(intval);
    ui->ContrastValue->setValidator(intval);
    ui->HueValue->setValidator(intval);
    ui->SaturationValue->setValidator(intval);
    ui->SharpnessValue->setValidator(intval);
   // QRegExpValidator* Rule4 = new QRegExpValidator(QRegExp("^-?([0,1]?\\d?\\d|2[0-4]\\d|25[0-5])$"), this);
     QRegExpValidator* Rule4 = new QRegExpValidator(QRegExp("^-?(400|[1-3]{0,1}[0-9]{0,2}) "), this);

    ui->CalibrationLValue->setValidator(Rule4);
    ui->CalibrationHValue->setValidator(Rule4);
    ui->StopLValue->setValidator(Rule4);
    ui->StopHValue->setValidator(Rule4);
    ui->WanningLValue->setValidator(Rule4);
    ui->WanningHValue->setValidator(Rule4);
    ui->TestDateValue->setValidator(new QIntValidator(0, 99999999, this));
    ui->TestingDirectionValue->lineEdit()->setValidator(Rule3);
    ui->TestingDirectionValue->lineEdit()->setMaxLength(25);
    ui->PipeTypeValue->lineEdit()->setValidator(Rule3);
    ui->PipeTypeValue->lineEdit()->setMaxLength(25);
    ui->PipeMaterialValue->lineEdit()->setValidator(Rule3);
    ui->PipeMaterialValue->lineEdit()->setMaxLength(25);

    m_OSDTable->horizontalHeader()->setDefaultSectionSize(70);  //设置默认宽度
    m_OSDTable->verticalHeader()->setDefaultSectionSize(50);   //设置一行默认高度
    m_OSDTable->setColumnWidth(0, 50);
    m_OSDTable->setColumnWidth(1, 320);
    m_OSDTable->setColumnWidth(2, 150);
    m_OSDTable->setColumnWidth(4, 280);
    m_OSDTable->setColumnWidth(10, 190);
    ui->CalibrationTableWidget->horizontalHeader()->setDefaultSectionSize(95);
    ui->CalibrationTableWidget->verticalHeader()->setDefaultSectionSize(50);
    ui->CalibrationTableWidget->horizontalHeader()->setDisabled(true);
    ui->CalibrationTableWidget->setColumnWidth(0, 45);
    ui->UserTableWidget->verticalHeader()->setDefaultSectionSize(40);
    ui->UserTableWidget->horizontalHeader()->setDisabled(true);
    ui->UserTableWidget->setColumnWidth(0, 100);
    ui->UserTableWidget->setColumnWidth(1, 350);
    ui->UserTableWidget->setColumnWidth(2, 350);
    ui->UserTableWidget->setColumnWidth(3, 650);

    ui->LanguageCBox->setEnabled(false);
    ui->CheckUpdateBtn->hide();//检查更新屏蔽

    ui->PointLab->setVisible(false);
    m_PointList.append(ui->Point1);
    m_PointList.append(ui->Point2);
    m_PointList.append(ui->Point3);
    m_PointList.append(ui->Point4);
    m_PointList.append(ui->Point5);
    m_PointList.append(ui->Point6);
    m_PointList.append(ui->Point7);
    m_PointList.append(ui->Point8);
    m_PointList.append(ui->Point9);
    m_PointList.append(ui->Point10);
    m_PointList.append(ui->Point11);
    m_PointList.append(ui->Point12);
    m_PointList.append(ui->Point13);
    foreach(QLabel* temp, m_PointList)
    {
        temp->setVisible(false);
    }

    ui->OSDSetBtn->setChecked(true);
    ui->OSDSetBtn->setEnabled(false);
    ui->SystemSetBtn->setChecked(false);
    ui->SystemSetBtn->setEnabled(true);
    ui->UserSetBtn->setChecked(false);
    ui->UserSetBtn->setEnabled(true);
    ui->OtherSetBtn->setChecked(false);
    ui->OtherSetBtn->setEnabled(true);
    ui->AdvancedSetBtn->setChecked(false);
    ui->AdvancedSetBtn->setEnabled(true);
    ui->PageWidget->setCurrentIndex(0);


    m_OSDTitleHead.append(tr("检测地点"));
    m_OSDTitleHead.append(tr("任务名称"));
    m_OSDTitleHead.append(tr("任务编号"));
    m_OSDTitleHead.append(tr("检测单位"));
    m_OSDTitleHead.append(tr("起始井号"));
    m_OSDTitleHead.append(tr("结束井号"));
    m_OSDTitleHead.append(tr("沙井深度"));
    m_OSDTitleHead.append(tr("检测员"));
    m_OSDTitleHead.append(tr("检测方向"));
    m_OSDTitleHead.append(tr("检测日期"));
    m_OSDTitleHead.append(tr("管道类型"));
    m_OSDTitleHead.append(tr("管道材料"));
    m_OSDTitleHead.append(tr("管道长度"));
    m_OSDTitleHead.append(tr("管径"));
    m_OSDTitleHead.append(tr("经度"));
    m_OSDTitleHead.append(tr("纬度"));
    m_OSDTitleHead.append(tr("海拔"));
    m_OSDTitleHead.append(tr("备注"));
    m_OSDTitleHead.append(tr("时间"));
    m_OSDTitleHead.append(tr("计米距离"));
    m_OSDTitleHead.append(tr("速度"));
    m_OSDTitleHead.append(tr("倍数"));
    m_OSDTitleHead.append(tr("坡度"));
    m_OSDTitleHead.append(tr("标题"));

    for(int i = 0; i < OSD_COUNT; i++)
    {
        QListWidgetItem *item=new QListWidgetItem;
        item->setSizeHint(QSize(300, 40));
        ui->OSDListWidget->addItem(item);
        m_OSDItemList.append(item);
        QWidget *widget = new QWidget;
        widget->setGeometry(0, 0, 300, 40);
        QHBoxLayout *layout=new QHBoxLayout;
        QLabel *lab=new QLabel(widget);
        lab->setText(m_OSDTitleHead[i]);
        QPushButton *pushBtn=new QPushButton(widget);
        pushBtn->setCheckable(true);
        connect(pushBtn, &QPushButton::clicked, this, &SettingDialog::SlotOSDPosition);
        if(m_OSDTitleHead[i] == tr("时间"))
        {
            disconnect(pushBtn, &QPushButton::clicked, this, &SettingDialog::SlotOSDPosition);
            pushBtn->setEnabled(false);
            pushBtn->setCheckable(false);
        }
        pushBtn->setMinimumSize(32, 32);
        LoadStyleSheet(widget, ":/uistyle/setting/item.qss");
        layout->setSpacing(20);
        layout->addWidget(lab);
        layout->addWidget(pushBtn);
        layout->setStretchFactor(lab, 20);
        layout->setStretchFactor(pushBtn, 1);
        layout->setContentsMargins(10, 4, 10, 4);
        widget->setLayout(layout);
        m_OSDTitleList.append(widget);
        ui->OSDListWidget->setItemWidget(item, widget);
    }

    m_OSDPosition.append(ui->TestingLocationOSD);
    m_OSDPosition.append(ui->TaskNameOSD);
    m_OSDPosition.append(ui->TaskNumOSD);
    m_OSDPosition.append(ui->TestCompanyOSD);
    m_OSDPosition.append(ui->StartNoOSD);
    m_OSDPosition.append(ui->StopNoOSD);
    m_OSDPosition.append(ui->WellDeepOSD);
    m_OSDPosition.append(ui->TestingStaffOSD);
    m_OSDPosition.append(ui->TestingDirectionOSD);
    m_OSDPosition.append(ui->TestDateOSD);
    m_OSDPosition.append(ui->PipeTypeOSD);
    m_OSDPosition.append(ui->PipeMaterialOSD);
    m_OSDPosition.append(ui->PipeLengthOSD);
    m_OSDPosition.append(ui->PipeDiameterOSD);
    m_OSDPosition.append(ui->LongitudeOSD);
    m_OSDPosition.append(ui->LatitudeValueOSD);
    m_OSDPosition.append(ui->AltitudeOSD);
    m_OSDPosition.append(ui->RemarkOSD);
    m_OSDPosition.append(ui->TimeOSD);
    m_OSDPosition.append(ui->DistanceOSD);
    m_OSDPosition.append(ui->SpeedOSD);
    m_OSDPosition.append(ui->ZoomOSD);
    m_OSDPosition.append(ui->SlopeOSD);
    m_OSDPosition.append(ui->TitleOSD);
    foreach(QLabel* temp, m_OSDPosition)
    {
        temp->installEventFilter(this);
    }
    ui->OSDTabWidget->setCurrentIndex(0);

    /*----------------------------------Calibration---------------------------*/
    m_CalibList.append(&m_MeterCalib);
    m_CalibList.append(&m_TopPressure);
    m_CalibList.append(&m_DownPressure);
    m_CalibList.append(&m_LiftPressure);
    m_CalibList.append(&m_PitchAngle);
    m_CalibList.append(&m_RollAngle);
    m_CalibList.append(&m_Height);
    m_CalibList.append(&m_PtzPressure);
    for(int i = 0; i < 8; i++)
    {
        for(int j = 2; j < ui->CalibrationTableWidget->columnCount(); j++)
        {
            QTableWidgetItem *item = new QTableWidgetItem(QString("0"));
            ui->CalibrationTableWidget->setItem(i, j, item);
        }
    }
    ui->CalibrationTableWidget->selectRow(0);
    m_CalibCurrentRow = 0;
    on_CalibrationTableWidget_itemPressed(ui->CalibrationTableWidget->item(0, 0));
    //获得上锁时间
    m_EndTime = m_SystemCfg.end_time().c_str();
    QDateTime dateTime = QDateTime::fromTime_t(m_EndTime.toLongLong());
    // 输出日期
    QString TStr = dateTime.toString("yyyy-MM-dd");
    if(TStr == "1970-01-01")
       ui->ProbationValue->setText("");
    else
       ui->ProbationValue->setText(TStr);

    //画面设置默认为0
    ui->BrightnessValue->setText(QString::number(0));
    ui->ContrastValue->setText(QString::number(0));
    ui->HueValue->setText(QString::number(0));
    ui->SaturationValue->setText(QString::number(0));
    ui->SharpnessValue->setText(QString::number(0));
    //屏蔽
  // ui->LiftUpBtn->hide();
  // ui->LiftDownBtn->hide();
    //屏蔽翻转镜头，升降架
    if(m_SystemCfg.device_model() == "SD100B")
    {
        ui->LiftUpBtn->hide();
        ui->LiftDownBtn->hide();
        ui->ImageFlipLabel->hide();
        ui->HFlipBtn->hide();
        ui->VFlipBtn->hide();
        ui->ResetBtn->hide();
    }
    if(m_SystemCfg.ptz_type() == "SD1050F")
    {
        ui->ImageFlipLabel->hide();
        ui->HFlipBtn->hide();
        ui->VFlipBtn->hide();
        ui->ResetBtn->hide();
    }
    ui->OSDTabWidget->tabBar()->setExpanding(true);

}

void SettingDialog::GetStopHeight(float &stopLValue, float &stopHValue)
{
    if(ui->CalibrationTableWidget->item(6,8))
    {
        stopLValue = ui->CalibrationTableWidget->item(6,8)->text().toFloat();
        stopHValue = ui->CalibrationTableWidget->item(6,9)->text().toFloat();
    }
}

QString SettingDialog::GetPtzType()
{
    return QString::fromStdString(m_SystemCfg.ptz_type());
}

QString SettingDialog::GetMeterUnit()
{
    return QString::fromStdString(m_SystemCfg.meter_unit());
}

void SettingDialog::SetSystemPage()
{
    ui->SystemTabWidget->setCurrentWidget(ui->SysyemTab);
}

bool SettingDialog::OSDDataCheck(int p_Row)
{
    if(m_OSDTable->rowCount() <= 0)
        return false;
    bool AllCheck = true;
    if(p_Row >= m_OSDTable->rowCount())
    {
        for(int i = 1; i < 14; i++)
        {
            m_PointList[i - 1]->setVisible(false);
        }
        ui->PointLab->setVisible(false);
        return true;
    }
    for(int i = 1; i < 14; i++)
    {
        if(m_OSDTable->item(p_Row, i)->text().length() <= 0)
        {
            m_PointList[i - 1]->setVisible(true);
            AllCheck = false;
        }
        else
            m_PointList[i - 1]->setVisible(false);
    }
    ui->PointLab->setVisible(!AllCheck);
    return AllCheck;
}

void SettingDialog::LoadOSDCfg()
{
    m_OSDNameList.append("inspect_location");
    m_OSDNameList.append("task_name");
    m_OSDNameList.append("task_number");
    m_OSDNameList.append("inspect_org");
    m_OSDNameList.append("start_manhole_code");
    m_OSDNameList.append("end_manhole_code");
    m_OSDNameList.append("manhole_start_depth");
    m_OSDNameList.append("inspector");
    m_OSDNameList.append("inspect_direction");
    m_OSDNameList.append("inspect_date");
    m_OSDNameList.append("pipe_type");
    m_OSDNameList.append("pipe_matrial");
    m_OSDNameList.append("pipe_length");
    m_OSDNameList.append("pipe_diameter");
    m_OSDNameList.append("longitude");
    m_OSDNameList.append("latitude");
    m_OSDNameList.append("altitude");
    m_OSDNameList.append("remark");
    m_OSDNameList.append("time");
    m_OSDNameList.append("distance");
    m_OSDNameList.append("speed");
    m_OSDNameList.append("zoom");
    m_OSDNameList.append("slope");
    m_OSDNameList.append("title");
    OSDConfig(OP_QUERY);
    if(m_OSDdata.osds_size() <= 0)
        return;
    if(m_SystemCfg.osd_index() >= 0 && m_SystemCfg.osd_index() < m_OSDdata.osds_size())
    {
        Jump2RowOSD(false, m_OSDTable->model()->index(m_SystemCfg.osd_index(), 0));
    }
    else
    {
        char strCfg[USER_MAX_SIZE] = { 0 };
        int len = USER_MAX_SIZE;
        Jump2RowOSD(false, m_OSDTable->model()->index(0, 0));
        m_SystemCfg.set_osd_index(0);
        PBSerializer<Srod::PipeVideo::PVConfig>::SerializeToArray(m_SystemCfg, strCfg, &len);
        SROD_PV_SaveConfig(strCfg, len);
    }
    m_LastOSDPos = m_OSDdata;
}

void SettingDialog::ResetConfig()
{
    UpdateOSDTable();
    Jump2RowOSD(false, m_OSDTable->model()->index(m_SystemCfg.osd_index(), 0));
    m_OSDdata = m_LastOSDPos;
    LoadSystemCfg();
}

void SettingDialog::ExitSettings()
{
    m_VideoLab->setVisible(false);
    UninitOtherSetting();
    ResetConfig();
}

void SettingDialog::LoadOSDPosition()
{
    int currRow = ui->OSDTableWidget->currentRow();
    if(currRow < 0)
        return;
    auto osdMap = m_OSDdata.mutable_osds(currRow)->mutable_osds();
    for(int i = 0; i < OSD_COUNT; i++)
    {
        Srod::PipeVideo::OSDField field = (*osdMap)[m_OSDNameList.at(i)];
        QString strOSD;
        strOSD = m_OSDTitleHead[i];
        if(i < 18)
            strOSD = strOSD + ": " + ui->OSDTableWidget->item(currRow, i + 1)->text();
        m_OSDPosition[i]->setText(strOSD);
    }
}

void SettingDialog::Jump2RowOSD(bool p_needCjeck, QModelIndex p_idx)
{
    if(p_idx.row() == m_CurrentOSDIdx.row())
        return;

    if(p_needCjeck)
    {
        if(!OSDDataCheck(m_CurrentOSDIdx.row()))
        {
            m_OSDTable->selectRow(m_CurrentOSDIdx.row());
            return;
        }
    }

    m_OSDTable->selectRow(p_idx.row());
    m_CurrentOSDIdx = p_idx;
    UpdateOSDUI(p_idx.row());
}

void SettingDialog::CreateOSD2Save(int p_row)
{
    Srod::PipeVideo::VideoOSD *newOSD = m_OSDdata.add_osds();
    SetOsdValue(newOSD, true, p_row);
}

bool SettingDialog::SaveOSDConfig()
{
    //判断某些字段不能为空
    if(!OSDDataCheck(m_OSDTable->currentRow()))
        return false;
    char buf[OSD_MAX_SIZE] = {0};
    int dataRow = m_OSDdata.osds_size();
    for(int i = 0; i < m_OSDTable->rowCount(); i++)
    {
        if(i < dataRow)
        {
            auto osdMap = m_OSDdata.mutable_osds(i)->mutable_osds();
            for(int j = 1; j < OSD_COUNT; j++)
            {
                QString value = m_OSDTitleHead.at(j - 1) + ":";
                if(j < m_OSDTable->columnCount())
                {

                    std::string val = (value + m_OSDTable->item(i, j)->text()).toStdString();
                    (*osdMap)[m_OSDNameList.at(j - 1)].set_text(val);
                }
                else
                {
                    (*osdMap)[m_OSDNameList.at(j - 1)].set_text((value + "0").toStdString());
                }
            }
            int len = m_OSDdata.osds(i).ByteSizeLong();
            m_OSDdata.osds(i).SerializeToArray(buf, OSD_MAX_SIZE);
            SROD_PV_VideoOSDOperation(OP_UPDATE, buf, len, nullptr, 0);
        }
        else
        {
            CreateOSD2Save(i);
            memset(buf, 0, OSD_MAX_SIZE);
            int len = m_OSDdata.osds(i).ByteSizeLong();
            m_OSDdata.osds(i).SerializeToArray(buf, OSD_MAX_SIZE);
            int nRet = SROD_PV_VideoOSDOperation(OP_CREATE, buf, len, nullptr, 0);
            if(nRet == Srod::Error::SROD_ERR_ALREADY_EXIST)
                SROD_PV_VideoOSDOperation(OP_UPDATE, buf, len, nullptr, 0);
        }
    }
    m_LastOSDPos = m_OSDdata;
    SetOSD(m_CurrentOSDTitle);
    return true;
}

int SettingDialog::GetOSDIndex()
{
    return m_CurrentOSDIdx.row();
}

void SettingDialog::GetAlarmValue(int &lowValue, int &highValue, int index)
{
    if(m_CalibList.count() < 8)
        return;
    lowValue = m_CalibList.at(index)->alarm_low();
    highValue = m_CalibList.at(index)->alarm_high();

}

void SettingDialog::GetLimitValue(int &lowValue, int &highValue, int index)
{
    if(m_CalibList.count() < 8)
        return;
    lowValue = m_CalibList.at(index)->limit_low();
    highValue = m_CalibList.at(index)->limit_high();
}

void SettingDialog::SetPage(int p_idx)
{
    m_isPreview = false;
    bool isPlay = false;
    bool state = false;
    if(ui->PageWidget->currentIndex() != p_idx)
        ui->PageWidget->setCurrentIndex(0);
    ui->OSDSetBtn->setChecked(false);
    ui->OSDSetBtn->setEnabled(true);
    ui->SystemSetBtn->setChecked(false);
    ui->SystemSetBtn->setEnabled(true);
    ui->UserSetBtn->setChecked(false);
    ui->UserSetBtn->setEnabled(true);
    ui->OtherSetBtn->setChecked(false);
    ui->OtherSetBtn->setEnabled(true);
    ui->AdvancedSetBtn->setChecked(false);
    ui->AdvancedSetBtn->setEnabled(true);
    switch (p_idx)
    {
    case 0:
        ui->OSDSetBtn->setChecked(true);
        ui->OSDSetBtn->setEnabled(false);
        break;
    case 1:
        ui->SystemSetBtn->setChecked(true);
        ui->SystemSetBtn->setEnabled(false);
        break;
    case 2:
        ui->UserSetBtn->setChecked(true);
        ui->UserSetBtn->setEnabled(false);
        break;
    case 3:
        ui->OtherSetBtn->setChecked(true);
        ui->OtherSetBtn->setEnabled(false);
        isPlay = !isPlay;
        state = true;
        break;
    case 4:
        ui->AdvancedSetBtn->setChecked(true);
        ui->AdvancedSetBtn->setEnabled(false);
        on_CalibrationTableWidget_itemPressed(ui->CalibrationTableWidget->item(0,0));
        break;
    }
    ui->PageWidget->setCurrentIndex(p_idx);
    if(isPlay && state && !m_isPreview)
    {
        if(m_SystemCfg.device_type() == "Analog" || m_SystemCfg.device_type() == "Analog_Old")
        {          
           // emit  SigAngPreview(m_PlayerID,m_MediaHandle,m_VideoLab->winId());
            emit SigStartVideoPreview();
            emit SigGetVideoProprety();
        }
        else if (!m_usbPreview)
        {
           // emit SigUsbPreview(m_PlayerID,m_MediaHandle);
            m_usbPreview = true;
            if(m_MainPlayerID > 0)
               SROD_Preview_Init(m_MainPlayerID,m_wid);
        }
        m_isPreview = true;
    }
  //  pSwitchPage = new QTimer(this);
 //   pSwitchPage->setSingleShot(true);
  //  pSwitchPage->start(50);
  //  connect(pSwitchPage,&QTimer::timeout,[=](){
         m_VideoLab->setVisible(state);
         ui->VideoLabel->setVisible(state);
//   });
}

void SettingDialog::SetOSD(int p_idx)
{
    int currRow = m_OSDTable->currentRow();
    if(p_idx == ENM_OSDPAGE_NONE ||
            currRow >= m_OSDdata.osds_size())
    {
        EnableOSDPosition(false);
        return;
    }
    uchar enable = 0;
    QString title;
    QString strFont(OSD_FONT);
    Srod::PipeVideo::VideoOSD osd = m_OSDdata.osds(currRow);
    Srod::PipeVideo::OSDPosition osdPos;
    auto osdMap = osd.osds();
    m_CurrentOSDTitle = p_idx;
    switch (p_idx)
    {
    case ENM_OSDPAGE_HEAD:
        EnableOSDPosition(true);
        ui->OSDHeadBtn->setChecked(true);
        ui->OSDHeadBtn->setEnabled(false);
        enable = (uchar)0x01;
        title = "开始录像";
        m_CurrColor = osd.head_font().color().c_str();
        m_CurrFontSize = osd.head_font().size();
        m_CurrFonts = osd.head_font().file().c_str();
        strFont = strFont.arg(osd.head_font().size()).arg(osd.head_font().file().c_str()).arg(osd.head_font().color().c_str());
        break;
    case ENM_OSDPAGE_BODY:
        EnableOSDPosition(true);
        ui->OSDBodyBtn->setChecked(true);
        ui->OSDBodyBtn->setEnabled(false);
        enable = (uchar)0x02;
        m_CurrColor = osd.body_font().color().c_str();
        m_CurrFontSize = osd.body_font().size();
        m_CurrFonts = osd.body_font().file().c_str();
        strFont = strFont.arg(osd.body_font().size()).arg(osd.body_font().file().c_str()).arg(osd.body_font().color().c_str());
        break;
    case ENM_OSDPAGE_TAIL:
        EnableOSDPosition(true);
        ui->OSDTailBtn->setChecked(true);
        ui->OSDTailBtn->setEnabled(false);
        enable = (uchar)0x04;
        title = "停止录像";
        m_CurrColor = osd.tail_font().color().c_str();
        m_CurrFontSize = osd.tail_font().size();
        m_CurrFonts = osd.tail_font().file().c_str();
        strFont = strFont.arg(osd.tail_font().size()).arg(osd.tail_font().file().c_str()).arg(osd.tail_font().color().c_str());
        break;
    }

    ui->FontSizeCBox->setCurrentText(QString::number(m_CurrFontSize));
    ui->FontsCBox->setCurrentText(m_CurrFonts);
    int colorIdx = 0;
    if(m_CurrColor == "FFFFFF")
        colorIdx = 1;
    else if(m_CurrColor == "000000")
        colorIdx = 2;
    else if(m_CurrColor == "FF0000")
        colorIdx = 3;
    else if(m_CurrColor == "00FF00")
        colorIdx = 4;
    else if(m_CurrColor == "0000FF")
        colorIdx = 5;
    ui->FontColorCBox->setCurrentIndex(colorIdx);
    SetPosFont();
    for(int i = 0; i < OSD_COUNT; i++)
    {
        QString strOSD = m_OSDTitleHead[i];
        if(i < 18)
            strOSD = strOSD + ": " + m_OSDTable->item(currRow, i + 1)->text();
        m_OSDPosition[i]->setText(strOSD);
        if(enable != (uchar)0x02)
        {
            if(enable == (uchar)0x01)
            {
                osdPos = osdMap[m_OSDNameList.at(i)].head_pos();
            }
            else
            {
                osdPos = osdMap[m_OSDNameList.at(i)].tail_pos();
            }
            if(i >= 19)
            {
                bool bHide = true;
                if(i == 23)
                {
                    bHide = false;
                    m_OSDPosition[i]->setText(title);
                }
                ui->OSDListWidget->item(i)->setHidden(bHide);
            }
        }
        else
        {
            osdPos = osdMap[m_OSDNameList.at(i)].body_pos();
            bool bHide = false;
            if(i == 23)
                bHide = true;
            ui->OSDListWidget->item(i)->setHidden(bHide);
        }
        uchar enableData = osdMap[m_OSDNameList.at(i)].enable();
        //m_OSDPosition[i]->setStyleSheet(strFont);
        m_OSDPosition[i]->setGeometry(osdPos.x(), osdPos.y(), m_OSDPosition[i]->width(), m_OSDPosition[i]->height());
        m_OSDPosition[i]->adjustSize();
        char checked = ((char)1 << p_idx) & enableData;
        if(checked > 0)
        {
            LoadStyleSheet(m_OSDTitleList[i], ":/uistyle/setting/itemchecked.qss");
            m_OSDPosition[i]->setVisible(true);
        }
        else
        {
            LoadStyleSheet(m_OSDTitleList[i], ":/uistyle/setting/item.qss");
            m_OSDPosition[i]->setVisible(false);
        }
    }
}

void SettingDialog::EnableOSDPosition(bool p_enable)
{
    for(int i = 0; i < OSD_COUNT; i++)
    {
        m_OSDPosition[i]->setVisible(p_enable);
        foreach(QPushButton* temp, m_OSDTitleList[i]->findChildren<QPushButton*>())
        {
            temp->setEnabled(p_enable);
        }
        ui->OSDHeadBtn->setChecked(false);
        ui->OSDHeadBtn->setEnabled(p_enable);
        ui->OSDBodyBtn->setChecked(false);
        ui->OSDBodyBtn->setEnabled(p_enable);
        ui->OSDTailBtn->setChecked(false);
        ui->OSDTailBtn->setEnabled(p_enable);
        ui->FontSizeCBox->setEnabled(p_enable);
        ui->FontsCBox->setEnabled(p_enable);
        ui->FontColorCBox->setEnabled(p_enable);
        ui->OSDColorBtn->setEnabled(p_enable);
    }
}

void SettingDialog::SetPosFont()
{
    Srod::PipeVideo::OsdFont *pFont = nullptr;
    switch(m_CurrentOSDTitle)
    {
    case ENM_OSDPAGE_HEAD:
        pFont = m_OSDdata.mutable_osds(m_OSDTable->currentRow())->mutable_head_font();
        break;
    case ENM_OSDPAGE_BODY:
        pFont = m_OSDdata.mutable_osds(m_OSDTable->currentRow())->mutable_body_font();
        break;
    case ENM_OSDPAGE_TAIL:
        pFont = m_OSDdata.mutable_osds(m_OSDTable->currentRow())->mutable_tail_font();
        break;
    }
    int scaleSize = m_CurrFontSize / 2;
    QString strFont = QString(OSD_FONT).arg(scaleSize)
            .arg(m_CurrFonts).arg(m_CurrColor);
    pFont->set_size(m_CurrFontSize);
    pFont->set_file(m_CurrFonts.toStdString());
    pFont->set_color(m_CurrColor.toStdString());
    QString colorStyle = QString(OSD_COLOR).arg(m_CurrColor);
    ui->ColorShow->setStyleSheet(colorStyle);
    for(int i = 0; i < OSD_COUNT; i++)
    {
        m_OSDPosition[i]->setStyleSheet(strFont);
        m_OSDPosition[i]->adjustSize();
    }
}

bool SettingDialog::SaveCalibrationData()
{
    for(int i = 0; i < 8; i++)
    {
        bool needSave = false;
        QString strData = ui->CalibrationTableWidget->item(i, 2)->text();
        if(strData.length() <= 0)
            strData = "0";
        if(strData.toInt() != m_CalibList.at(i)->measure_low())
        {
            needSave = true;
            m_CalibList[i]->set_measure_low(strData.toInt());
        }
        strData = ui->CalibrationTableWidget->item(i, 3)->text();
        if(strData.length() <= 0)
            strData = "0";
        if(strData.toInt() != m_CalibList.at(i)->calibrating_low())
        {
            needSave = true;
            m_CalibList[i]->set_calibrating_low(strData.toInt());
        }
        strData = ui->CalibrationTableWidget->item(i, 4)->text();
        if(strData.length() <= 0)
            strData = "0";
        if(strData.toInt() != m_CalibList.at(i)->measure_high())
        {
            needSave = true;
            m_CalibList[i]->set_measure_high(strData.toInt());
        }
        strData = ui->CalibrationTableWidget->item(i, 5)->text();
        if(strData.length() <= 0)
            strData = "0";
        if(strData.toInt() != m_CalibList.at(i)->calibrating_high())
        {
            needSave = true;
            m_CalibList[i]->set_calibrating_high(strData.toInt());
        }
        strData = ui->CalibrationTableWidget->item(i, 8)->text();
        if(strData.length() <= 0)
            strData = "0";
        if(strData.toInt() != m_CalibList.at(i)->limit_low())
        {
            needSave = true;
            m_CalibList[i]->set_limit_low(strData.toInt());
        }
        strData = ui->CalibrationTableWidget->item(i, 9)->text();
        if(strData.length() <= 0)
            strData = "0";
        if(strData.toInt() != m_CalibList.at(i)->limit_high())
        {
            needSave = true;
            m_CalibList[i]->set_limit_high(strData.toInt());
        }
        strData = ui->CalibrationTableWidget->item(i, 10)->text();
        if(strData.length() <= 0)
            strData = "0";
        if(strData.toInt() != m_CalibList.at(i)->alarm_low())
        {
            needSave = true;
            m_CalibList[i]->set_alarm_low(strData.toInt());
        }
        strData = ui->CalibrationTableWidget->item(i, 11)->text();
        if(strData.length() <= 0)
            strData = "0";
        if(strData.toInt() != m_CalibList.at(i)->alarm_high())
        {
            needSave = true;
            m_CalibList[i]->set_alarm_high(strData.toInt());
        }
        if(needSave)
        {
           if(m_SystemCfg.device_model() == "SD100A")
           {
               char strCfg[64] = {0};
               int len = 64;
               Srod::Device::CalibratingParam param = *m_CalibList[i];
               PBSerializer<Srod::Device::CalibratingParam>::SerializeToArray(param, strCfg, &len);
               int ret = SROD_PV_SaveCalib(i,strCfg, len);
               SigSaveCali(i);
           }
           else
           {
               SigSaveCalibration(i, *m_CalibList[i]);
           }
        }
    }
    return true;
}

void SettingDialog::GetAB(int p_realLow, int p_realHigh, int p_setLow, int p_setHigh,  float &p_A, float &p_B)
{
    if(p_realLow == p_realHigh)
    {
        p_A = 0;
        p_B = p_realLow;
    }
    else
    {
        float den = p_setHigh - p_setLow - 0.0;
        float num = p_realHigh - p_realLow - 0.0;
        p_A = den / num;
        p_B = (float)(p_setLow * p_realHigh - p_setHigh * p_realLow) / (float)(p_realHigh - p_realLow);
        const float EPSINON = 0.0000001;
        if(fabsf(p_A) < EPSINON )
            p_A = 0;
    }
}

void SettingDialog::SetCalibrationValue(int p_type, Srod::Device::CalibratingParam p_data)
{
    short measureL = p_data.measure_low();
    short measureH = p_data.measure_high();
    short calibratingL = p_data.calibrating_low();
    short calibratingH = p_data.calibrating_high();
    short limitL = p_data.limit_low();
    short limitH = p_data.limit_high();
    short alarmL = p_data.alarm_low();
    short alarmH = p_data.alarm_high();
    ui->CalibrationTableWidget->item(p_type, 2)->setText(QString::number(measureL));
    ui->CalibrationTableWidget->item(p_type, 3)->setText(QString::number(calibratingL));
    ui->CalibrationTableWidget->item(p_type, 4)->setText(QString::number(measureH));
    ui->CalibrationTableWidget->item(p_type, 5)->setText(QString::number(calibratingH));
    ui->CalibrationTableWidget->item(p_type, 6)->setText(QString::number(m_CalibrationA[p_type], 'f', 2));
    ui->CalibrationTableWidget->item(p_type, 7)->setText(QString::number(m_CalibrationB[p_type], 'f', 2));
    ui->CalibrationTableWidget->item(p_type, 8)->setText(QString::number(limitL));
    ui->CalibrationTableWidget->item(p_type, 9)->setText(QString::number(limitH));
    ui->CalibrationTableWidget->item(p_type, 10)->setText(QString::number(alarmL));
    ui->CalibrationTableWidget->item(p_type, 11)->setText(QString::number(alarmH));
    ui->CalibrationTableWidget->update();
}

void SettingDialog::BuildNameRule()
{
    int i = 0;
    int nCount = 0;
    if(m_CurrentOSDIdx.row() < 0)
        return;
    auto osdMap = m_OSDdata.mutable_osds(m_CurrentOSDIdx.row())->mutable_osds();
    m_CurrentNameRule.clear();
    while(i < 8)
    {
        nCount += m_NameRule[i];
        if(m_NameRule[i] == 1)
        {
            QString strTemp;
            switch(i)
            {
                case 0:
                    strTemp = (*osdMap)[m_OSDNameList.at(ENM_OSD_TASKNAME - 1)].text().c_str();
                    break;
                case 1:
                    strTemp = (*osdMap)[m_OSDNameList.at(ENM_OSD_TASKNUM - 1)].text().c_str();
                    break;
                case 2:
                    strTemp = (*osdMap)[m_OSDNameList.at(ENM_OSD_STARTNO - 1)].text().c_str();
                    break;
                case 3:
                    strTemp = (*osdMap)[m_OSDNameList.at(ENM_OSD_PIPEDIAMETER - 1)].text().c_str();
                    break;
                case 4:
                    strTemp = (*osdMap)[m_OSDNameList.at(ENM_OSD_TASKLOCATION - 1)].text().c_str();
                    break;
                case 5:
                    strTemp = (*osdMap)[m_OSDNameList.at(ENM_OSD_TESTDIRECTION - 1)].text().c_str();
                    break;
                case 6:
                    strTemp = (*osdMap)[m_OSDNameList.at(ENM_OSD_PIPETYPE - 1)].text().c_str();
                    break;
                case 7:
                    strTemp = (*osdMap)[m_OSDNameList.at(ENM_OSD_PIPEMATRIAL - 1)].text().c_str();
                    break;
            }
            m_CurrentNameRule += strTemp.mid(strTemp.indexOf(":") + 1);
            m_CurrentNameRule += "_";
        }
        i++;
    }
    if(nCount >= 4)
    {
        for(int i = 0; i < 8; i++)
        {
            if(m_NameRule[i] == (uchar)0)
                m_NameRuleObjList[i]->setEnabled(false);
        }
    }
    else if(nCount == 0)
    {
        QString  strTemp = (*osdMap)[m_OSDNameList.at(ENM_OSD_TASKNAME - 1)].text().c_str();
        m_CurrentNameRule += strTemp.mid(strTemp.indexOf(":") + 1);
    }
    else
    {
        for(int i = 0; i < 8; i++)
        {
            m_NameRuleObjList[i]->setEnabled(true);
        }
    }
}

void SettingDialog::LoadSystemCfg()
{
    ui->FilePathLEdit->setText(m_SystemCfg.data_dir().c_str());
    QString VideoFmt = m_SystemCfg.video_format().c_str();
    QString ImageFmt = m_SystemCfg.image_format().c_str();
    if(VideoFmt.contains("mp4", Qt::CaseInsensitive))
        ui->Mp4CBox->setChecked(true);
    else
        ui->AviCBox->setChecked(true);
    if(ImageFmt.contains("jpg", Qt::CaseInsensitive))
        ui->JpgCBox->setChecked(true);
    else
        ui->PngCBox->setChecked(true);
    int NameRule = m_SystemCfg.name_rule();
    foreach(QCheckBox* temp, m_NameRuleObjList)
        temp->setChecked(false);
    for(int i = 0; i < 8; i++)
    {
        if(((NameRule >> i) & 0x01) > 0)
            m_NameRuleObjList.at(i)->setChecked(true);
        else
            m_NameRuleObjList.at(i)->setChecked(false);
    }
    BuildNameRule();
    QString language = m_SystemCfg.language().c_str();
    int languageIdx = 0;
    if(language == "zh_HK")
        languageIdx = 1;
    else if(language == "en")
        languageIdx = 2;
    ui->LanguageCBox->setCurrentIndex(languageIdx);
    int unitIdx = 0;
    if(m_SystemCfg.meter_unit() == "foot")
        unitIdx = 1;
    ui->DistanceCBox->setCurrentIndex(unitIdx);
    int speedIdx = 0;
    if(m_SystemCfg.speed_unit() == "minute")
        speedIdx = 1;
    ui->SpeedCBox->setCurrentIndex(speedIdx);
    int themeIdx = 0;
    if(m_SystemCfg.theme() == Srod::PipeVideo::THEME_DARK)
        themeIdx = 1;
    ui->ThemeCBox->setCurrentIndex(themeIdx);
    ui->JoystickCBox->setCurrentIndex(m_SystemCfg.joystick_type());
    if(unitIdx == 0)
    {
        ui->unit1->setText("m");
        ui->unit1_2->setText("mm");
        ui->unit1_3->setText("m");
    }
    else
    {
        ui->unit1->setText("ft");
        ui->unit1_2->setText("in");
        ui->unit1_3->setText("ft");
    }
}

void SettingDialog::UpdateOSDUI(int p_row)
{
    int currRow = p_row;
    QList<QObject*> list;
    list.append(ui->TestingLocationValue);
    list.append(ui->TaskNameValue);
    list.append(ui->TaskNumValue);
    list.append(ui->TestCompanyValue);
    list.append(ui->StartNoValue);
    list.append(ui->StopNoValue);
    list.append(ui->WellDeepValue);
    list.append(ui->TestingStaffValue);
    list.append(ui->TestingDirectionValue);
    list.append(ui->TestDateValue);
    list.append(ui->PipeTypeValue);
    list.append(ui->PipeMaterialValue);
    list.append(ui->PipeLengthValue);
    list.append(ui->PipeDiameterValue);
    list.append(ui->LongitudeValue);
    list.append(ui->LatitudeValue);
    list.append(ui->AltitudeValue);
    list.append(ui->RemarkValue);
    for(int i = 1; i < OSD_COUNT; i++)
    {
        if(i < m_OSDTable->columnCount())
        {
            QString value;
            if(currRow < 0)
                value = "";
            else
                value = m_OSDTable->item(currRow, i)->text();
            QString objType = list.at(i - 1)->metaObject()->className();
            if(objType.contains("QLineEdit"))
            {
                qobject_cast<QLineEdit*>(list.at(i - 1))->setText(value);
            }
            else if(objType.contains("QComboBox"))
            {
                qobject_cast<QComboBox*>(list.at(i - 1))->setCurrentText(value);
            }
        }
    }
    SetOSD(ENM_OSDPAGE_BODY);
}

void SettingDialog::UpdateOSDTable()
{
    for(int j = m_OSDdata.osds_size(); j < m_OSDTable->rowCount(); j++)
    {
        m_OSDTable->removeRow(j);
    }
    for(int i = 0; i < m_OSDdata.osds_size(); i++)
    {
        if(i < m_OSDTable->rowCount())
        {
            for(int j = 1; j < m_OSDTable->columnCount(); j++)
            {
                auto iter = m_OSDdata.osds(i).osds().find(m_OSDNameList.at(j - 1));
                QString text = iter->second.text().c_str();
                m_OSDTable->item(i, j)->setText(text.mid(text.indexOf(":") + 1));
            }
        }
        else
        {
            m_OSDTable->insertRow(i);
            for(int j = 0; j < m_OSDTable->columnCount(); j++)
            {
                QTableWidgetItem *item = new QTableWidgetItem(QString(""));
                if(j == 0)
                    item->setText(m_OSDdata.osds(i).id().c_str());
                else
                {
                    auto iter = m_OSDdata.osds(i).osds().find(m_OSDNameList.at(j - 1));
                    QString text = iter->second.text().c_str();
                    item->setText(text.mid(text.indexOf(":") + 1));
                }
                m_OSDTable->setItem(i, j, item);
                m_OSDTable->item(i, j)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            }
        }
    }
}

void SettingDialog::InitOtherSetting()
{
    m_VideoLab = new QDialog(this);
    m_VideoLab->setWindowFlag(Qt::FramelessWindowHint);
    m_VideoLab->setGeometry(771, 266, 800, 460);

    m_VideoLab->setStyleSheet("background-color: rgba(255, 255, 255, 0);");

    m_VideoLab->setVisible(false);
    m_VideoLab->hide();
    m_wid = m_VideoLab->winId();
    m_PreviewThread = new QThread(this);
    m_PreviewObj = new PreviewThread();
    m_PreviewObj->moveToThread(m_PreviewThread);
    connect(this, &SettingDialog::SigInitHCNetSDK, m_PreviewObj, &PreviewThread::SlotInitHCNetSDK);
    connect(this, &SettingDialog::SigUninitHCNetSDK, m_PreviewObj, &PreviewThread::SlotUninitHCNetSDK);
    connect(this, &SettingDialog::SigSetVideoProprety, m_PreviewObj, &PreviewThread::SlotSetVideoProperty);
    connect(this, &SettingDialog::SigGetVideoProprety, m_PreviewObj, &PreviewThread::SlotGetVideoProperty);
    connect(this, &SettingDialog::SigStartVideoPreview, m_PreviewObj, &PreviewThread::SlotStartVideoPreview);
    connect(this, &SettingDialog::SigStopVideoPreview, m_PreviewObj, &PreviewThread::SlotStopVideoPreview);
    connect(this, &SettingDialog::SigSetVideoMirror, m_PreviewObj, &PreviewThread::SlotSetVideoMirror);
    connect(m_PreviewObj, &PreviewThread::SigGetVideoProperty, this, &SettingDialog::SlotGetVideoProprety);
    connect(this, &SettingDialog::SigAngPreview, m_PreviewObj, &PreviewThread::SlotOpenSteam);
    int deviceType = 1;
    if(m_SystemCfg.device_type() == "Analog" || m_SystemCfg.device_type() == "Analog_Old")
        deviceType = 2;
     if(m_SystemCfg.ptz_type() == "SD1050F")
         deviceType = 3;
    m_PreviewObj->SetWid(deviceType, m_wid);
    m_PreviewThread->start();
    //模拟版本视频与预览视频使用一个句柄
    if(deviceType == 2)
    {
        m_PlayerID = SROD_Player_Init(2, m_wid);

        m_MediaHandle = m_SourceMedia;
        emit SigInitHCNetSDK();
    }
    else if(deviceType == 1)
    {
//        emit SigInitHCNetSDK();
//        emit SigGetVideoProprety();
//        emit SigStartVideoPreview();

        emit SigInitHCNetSDK();
        emit SigGetVideoProprety();
    //   if(m_MainPlayerID > 0)
       // SROD_Preview_Init(m_MainPlayerID,m_wid);
//        connect(this, &SettingDialog::SigUsbPreview, m_PreviewObj, &PreviewThread::SlotInitVideo);
//        connect(m_PreviewObj, &PreviewThread::SigPreviewOk,this, &SettingDialog::UpdatePreview);
//        m_MediaHandle = m_SourceMedia;

        m_usbPreview = false;
    }
    else
    {
       // connect(this, &SettingDialog::SigUsbPreview, m_PreviewObj, &PreviewThread::SlotInitVideo);
       // m_MediaHandle = m_SourceMedia;
        emit SigGetVideoProprety();
     //  m_PlayerID = SROD_Player_Init(1, m_wid);

       //  SROD_Preview_Init(m_MainPlayerID,m_wid);

        m_usbPreview = false;
     //   emit SigUsbPreview(m_PlayerID,m_MediaHandle);
    }

    //增加辅助放线
    if(m_PullDialog == nullptr)
    {
        m_PullDialog = new PullDialog(this);
        connect(m_PullDialog,&PullDialog::SigCmd,this,&SettingDialog::SigCmd);
        connect(m_PullDialog,&PullDialog::SigQueryCmd,this,&SettingDialog::SigQueryCmd);
        QVBoxLayout *layout = new QVBoxLayout();
        layout->addWidget(m_PullDialog);
        ui->PullWidget->setLayout(layout);
    }
    m_PullDialog->Clear();
}

void SettingDialog::UninitOtherSetting()
{
    if(m_VideoLab != nullptr)
    {
        delete m_VideoLab;
        m_VideoLab = nullptr;
    }
    if (m_PreviewThread != nullptr)
    {
        m_PreviewThread->quit();
        m_PreviewThread->wait();
        m_PreviewThread->deleteLater();
        m_PreviewThread = nullptr;
    }

    if(m_SystemCfg.device_type() == "Analog" || m_SystemCfg.device_type() == "Analog_Old")
    {
     //  SROD_Media_uninit(m_MediaHandle);
     // SROD_Player_Uninit(m_PlayerID);
        if(m_isPreview == true)
             m_PreviewObj->SlotStopVideoPreview();
       // SROD_Media_CloseStream(m_MediaHandle,m_PlayerID);
    }
    else
    {
       SROD_Preview_UnInit(m_MainPlayerID);
    }

    if (m_PreviewObj != nullptr)
    {
         if(m_SystemCfg.ptz_type() == "SD1050F")
         {
              m_PreviewObj->SlotCloseUsb(m_PlayerID);
         }
       //  m_PreviewObj->SlotStopVideoPreview();
         m_PreviewObj->SlotUninitHCNetSDK();
         disconnect(this, &SettingDialog::SigInitHCNetSDK, m_PreviewObj, &PreviewThread::SlotInitHCNetSDK);
         disconnect(this, &SettingDialog::SigUninitHCNetSDK, m_PreviewObj, &PreviewThread::SlotUninitHCNetSDK);
         disconnect(this, &SettingDialog::SigSetVideoProprety, m_PreviewObj, &PreviewThread::SlotSetVideoProperty);
         disconnect(this, &SettingDialog::SigGetVideoProprety, m_PreviewObj, &PreviewThread::SlotGetVideoProperty);
         disconnect(this, &SettingDialog::SigStartVideoPreview, m_PreviewObj, &PreviewThread::SlotStartVideoPreview);
         disconnect(this, &SettingDialog::SigStopVideoPreview, m_PreviewObj, &PreviewThread::SlotStopVideoPreview);
         disconnect(this, &SettingDialog::SigSetVideoMirror, m_PreviewObj, &PreviewThread::SlotSetVideoMirror);
         disconnect(m_PreviewObj, &PreviewThread::SigGetVideoProperty, this, &SettingDialog::SlotGetVideoProprety);
         disconnect(this, &SettingDialog::SigAngPreview, m_PreviewObj, &PreviewThread::SlotOpenSteam);


        delete m_PreviewObj;
        m_PreviewObj = nullptr;
    }


}

bool SettingDialog::CheckCom(QString p_com, int baud)
{
    if(p_com.length() < 3)
        return false;
    QList <QSerialPortInfo> SerialPortInfo = QSerialPortInfo::availablePorts();
    foreach (QSerialPortInfo info, SerialPortInfo)
    {
        if(p_com.contains(info.portName(), Qt::CaseInsensitive))
        {
            QSerialPort* serial = new QSerialPort(this);
            serial->setPortName(p_com);
            serial->setBaudRate(baud);
            serial->setStopBits(QSerialPort::OneStop);
            serial->setParity(QSerialPort::NoParity);
            serial->setDataBits(QSerialPort::Data8);
            serial->setFlowControl(QSerialPort::NoFlowControl);
            if(!serial->open(QIODevice::ReadWrite))
            {
                delete serial;
                return false;
            }
            serial->close();
            delete serial;
            return true;
        }
    }
    return false;
}

bool SettingDialog::RolloverLimit(int p_value)
{
    if(m_CalibList.count() < 5)
        return false;
    if(m_CalibList.at(5)->limit_low() == 0 && m_CalibList.at(5)->limit_high() == 0)
        return false;
    if(p_value > m_CalibList.at(5)->limit_low() && p_value <  m_CalibList.at(5)->limit_high())
        return false;
    else
        return true;
}

bool SettingDialog::PitchoverLimit(int p_value)
{
    if(m_CalibList.count() < 4)
        return false;
    if(m_CalibList.at(4)->limit_low() == 0 && m_CalibList.at(4)->limit_high() == 0)
        return false;
    if(p_value > m_CalibList.at(4)->limit_low() && p_value <  m_CalibList.at(4)->limit_high())
        return false;
    else
        return true;
}

bool SettingDialog::RollOverWarnValue(int p_value)
{
  if(m_CalibList.count() < 5)
      return false;
  if(m_CalibList.at(5)->alarm_high() == 0 && m_CalibList.at(5)->alarm_low() == 0)
      return false;
  if(p_value > m_CalibList.at(5)->alarm_high() || p_value < m_CalibList.at(5)->alarm_low())
      return true;
  else
      return false;
}

bool SettingDialog::PitchOverWarnValue(int p_value)
{
    if(m_CalibList.count() < 4)
        return false;
    if(m_CalibList.at(4)->alarm_high() == 0 && m_CalibList.at(4)->alarm_low() == 0)
        return false;
    if(p_value > m_CalibList.at(4)->alarm_high() || p_value < m_CalibList.at(4)->alarm_low())
        return true;
    else
        return false;
}

bool SettingDialog::CarHeightOverWarnValue(int p_value)
{
    if(m_CalibList.count() < 6)
        return false;
    if(m_CalibList.at(6)->alarm_high() == 0 && m_CalibList.at(6)->alarm_low() == 0)
        return false;
    if(p_value > m_CalibList.at(6)->alarm_high() || p_value < m_CalibList.at(6)->alarm_low())
        return true;
    else
        return false;
}

void SettingDialog::GetVideoPropertySilder()
{
    ui->BrightnessSlider->setValue(m_VideoProperty.brightness);
    ui->ContrastSlider->setValue(m_VideoProperty.contrast);
    ui->HueSlider->setValue(m_VideoProperty.hue);
    ui->SaturationSlider->setValue(m_VideoProperty.saturation);
    ui->SharpnessSlider->setValue(m_VideoProperty.sharpness);
}

void SettingDialog::SetVideoPropertySilder(int p_idx, int p_val)
{
    if(p_idx == ENM_VIDEOPEOPERTY_BRIGHTNESS)
        m_VideoProperty.brightness = p_val;
    if(p_idx == ENM_VIDEOPEOPERTY_CONTRAST)
        m_VideoProperty.contrast = p_val;
    if(p_idx == ENM_VIDEOPEOPERTY_HUE)
        m_VideoProperty.hue = p_val;
    if(p_idx == ENM_VIDEOPEOPERTY_SATURATION)
        m_VideoProperty.saturation = p_val;
    if(p_idx == ENM_VIDEOPEOPERTY_SHARPNESS)
        m_VideoProperty.sharpness = p_val;
    emit SigSetVideoProprety(m_VideoProperty);
}

void SettingDialog::SlotOSDPosition(bool p_checked)
{
    QPushButton* btnObj = qobject_cast<QPushButton*>(sender());
    int idx = -1;
    int i = 0;
    foreach(QWidget* widget, m_OSDTitleList)
    {
        foreach(QPushButton* temp, widget->findChildren<QPushButton*>())
        {
            if((uint)btnObj == (uint)temp)
            {
                idx = i;
                break;
            }
        }
        if(idx >= 0)
            break;
        i++;
    }
    if(idx < 0)
        return;
    int currRow = m_OSDTable->currentRow();
    auto osdMap = m_OSDdata.mutable_osds(currRow)->mutable_osds();
    uchar enableData = (*osdMap)[m_OSDNameList.at(idx)].enable();
    uchar checked = ((uchar)1 << m_CurrentOSDTitle) & enableData;
    if(checked > 0)
    {
        LoadStyleSheet(m_OSDTitleList[idx], ":/uistyle/setting/item.qss");
        m_OSDPosition[idx]->setVisible(false);
        int aa = enableData &~ ((uchar)1 << m_CurrentOSDTitle);
       (*osdMap)[m_OSDNameList.at(idx)].set_enable(aa);
    }
    else
    {
        LoadStyleSheet(m_OSDTitleList[idx], ":/uistyle/setting/itemchecked.qss");
        m_OSDPosition[idx]->setVisible(true);
        int aa = enableData | ((uchar)1 << m_CurrentOSDTitle);
        (*osdMap)[m_OSDNameList.at(idx)].set_enable(aa);
    }
}

void SettingDialog::SlotGetVideoProprety(VideoProperty p_attr)
{
    m_VideoProperty = p_attr;
    GetVideoPropertySilder();
}

void SettingDialog::SlotChangeChannel(int p_channel)
{
    SROD_PV_JoystickChannel(p_channel);
}

void SettingDialog::SlotConnectSerial(int p_type, QString p_str, int p_baud)
{
    emit SigJoystick(p_type, p_str, p_baud);
}

void SettingDialog::SlotSaveCode(QString code,QString time)
{
    QDateTime dateTime = QDateTime::fromTime_t(time.toLongLong());
        // 输出日期
    QString TStr = dateTime.toString("yyyy-MM-dd");
    ui->ProbationValue->setText(TStr);
    char strCfg[USER_MAX_SIZE] = { 0 };
    int len = USER_MAX_SIZE;
    m_SystemCfg.set_code(code.toStdString());
    m_SystemCfg.set_end_time(time.toStdString());
    PBSerializer<Srod::PipeVideo::PVConfig>::SerializeToArray(m_SystemCfg, strCfg, &len);
    SROD_PV_SaveConfig(strCfg, len);
    emit SigSaveCode(code,time);
}

void SettingDialog::UpdatePreview(bool status)
{
    QWidget* obj = nullptr;
    obj = ui->VideoLabel;
    if(status)
        obj->setUpdatesEnabled(false);
    else
    {
        obj->setUpdatesEnabled(true);
        obj->update();
    }
}

void SettingDialog::SlotUpdateRemark(Srod::PipeVideo::VideoOSDList OSDdata)
{
    m_OSDdata = OSDdata;
    emit SigUpdateOSD();
}

void SettingDialog::on_BrightnessValue_editingFinished()
{
     ui->BrightnessSlider->setValue(ui->BrightnessValue->text().toInt());
}

void SettingDialog::on_ContrastValue_editingFinished()
{
     ui->ContrastSlider->setValue(ui->ContrastValue->text().toInt());
}

void SettingDialog::on_HueValue_editingFinished()
{
     ui->HueSlider->setValue(ui->HueValue->text().toInt());
}

void SettingDialog::on_SaturationValue_editingFinished()
{
     ui->SaturationSlider->setValue(ui->SaturationValue->text().toInt());
}

void SettingDialog::on_SharpnessValue_editingFinished()
{
     ui->SharpnessSlider->setValue(ui->SharpnessValue->text().toInt());
}

void SettingDialog::on_CloseBtn_clicked()
{
    ExitSettings();
    done(QDialog::Rejected);
    close();
}

void SettingDialog::on_CancelBtn_clicked()
{
    ExitSettings();
    done(QDialog::Rejected);
    close();
}

void SettingDialog::on_SaveBtn_clicked()
{
  //首先检查语言
    QString text =" ";
    do
    {
        if(!SaveOSDConfig())
        {
            text = tr("字幕设置有误");
            break;
        }
        else
            emit SigUpdateOSD();
        if(!SaveCalibrationData())
        {
            text = tr("标定信息有误");
            break;
        }
        if(SaveSystemConfig() != 0)
        {
            text = tr("系统设置有误");
            break;
        }
       // SaveLanguage();
        text = tr("保存成功");
    }

    while(0);
    WarningDialog warn(this);
    warn.SetTitle(tr("保存"));
    warn.SetBody(text);
    warn.exec();
    return;
}

void SettingDialog::on_OSDSetBtn_clicked(bool checked)
{
    if(!checked)
        return;
    LoadStyleSheet(ui->page1, ":/uistyle/setting/page1.qss");
    SetPage(0);
}

void SettingDialog::on_SystemSetBtn_clicked(bool checked)
{
    if(!checked)
        return;
    LoadStyleSheet(ui->page2, ":/uistyle/setting/page2.qss");
    SetPage(1);
}

void SettingDialog::on_UserSetBtn_clicked(bool checked)
{
    if(!checked)
        return;
    LoadStyleSheet(ui->page3, ":/uistyle/setting/page3.qss");
    SetPage(2);
    WarningDialog warn(this);
    warn.SetTitle(tr("提示"));
    warn.SetBody(tr("修改账号信息需要在网络环境下进行"));
    warn.exec();
}

void SettingDialog::on_OtherSetBtn_clicked(bool checked)
{
    if(!checked)
        return;
    LoadStyleSheet(ui->page4, ":/uistyle/setting/page4.qss");
    SetPage(3);
}

void SettingDialog::on_AdvancedSetBtn_clicked(bool checked)
{
    if(!checked)
        return;
    LoadStyleSheet(ui->page5, ":/uistyle/setting/page5.qss");
    SetPage(4);
}

void SettingDialog::on_OSDFirstBtn_clicked()
{
    if(m_OSDTable->rowCount() <= 0)
        return;
    Jump2RowOSD(true, m_OSDTable->model()->index(0, 0));
}

void SettingDialog::on_OSDPreBtn_clicked()
{
    int rowCnt = m_OSDTable->rowCount();
    int currRow = m_OSDTable->currentRow();
    if(rowCnt <= 0)
        return;
    if(currRow > 0)
        Jump2RowOSD(true, m_OSDTable->model()->index(--currRow, 0));
}

void SettingDialog::on_OSDNextBtn_clicked()
{
    int rowCnt = m_OSDTable->rowCount();
    int currRow = m_OSDTable->currentRow();
    if(rowCnt <= 0)
        return;
    if(currRow < rowCnt - 1)
        Jump2RowOSD(true, m_OSDTable->model()->index(++currRow, 0));
}

void SettingDialog::on_OSDLastBtn_clicked()
{
    int rowCnt = m_OSDTable->rowCount();
    if(rowCnt <= 0)
        return;
    Jump2RowOSD(true, m_OSDTable->model()->index(rowCnt - 1, 0));
}

void SettingDialog::on_OSDAddBtn_clicked()
{
    if(!OSDDataCheck(m_OSDTable->currentRow()))
        return;
    int RowCnt = m_OSDTable->rowCount();
    m_OSDTable->insertRow(RowCnt);
    for(int i = 0; i < m_OSDTable->columnCount(); i++)
    {
        QTableWidgetItem *item = new QTableWidgetItem(QString(""));
        item->setText("");
        if(i == ENM_OSD_TESTDIRECTION)
            item->setText(ui->TestingDirectionValue->itemText(0));
        else if(i == ENM_OSD_PIPEMATRIAL)
            item->setText(ui->PipeMaterialValue->itemText(0));
        else if(i == ENM_OSD_PIPETYPE)
            item->setText(ui->PipeTypeValue->itemText(0));
        m_OSDTable->setItem(RowCnt, i, item);
        m_OSDTable->item(RowCnt, i)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    }
    uint MaxID = m_OSDTable->item(0, 0)->text().toUInt();
    for(int j = 1; j < m_OSDTable->rowCount(); j++)
    {
        if(m_OSDTable->item(j, 0)->text().toUInt() > MaxID)
            MaxID = m_OSDTable->item(j, 0)->text().toUInt();
    }
    m_OSDTable->item(RowCnt, 0)->setText(QString::number(MaxID + 1));
    Jump2RowOSD(false, m_OSDTable->model()->index(RowCnt, 0));
}

void SettingDialog::on_OSDDeleteBtn_clicked()
{
    WarningDialog warn(this);
    warn.SetTitle(tr("删除"));

    int rowCnt = m_OSDTable->rowCount();
    if(rowCnt <= 1)
    {
        warn.SetBody(tr("最后一行无法删除"));
        warn.exec();
        return;
    }
    warn.SetBody(tr("确认删除"));
    if(warn.exec() == QDialog::Accepted)
    {
        int i = 0;
        while(i < m_OSDdata.osds_size())
        {
            if(m_OSDTable->item(m_OSDTable->currentRow(), 0)->text() == m_OSDdata.osds(i).id().c_str())
            {
                char strCfg[OSD_MAX_SIZE] = { 0 };
                int len = m_OSDdata.osds(i).ByteSizeLong();
                m_OSDdata.osds(i).SerializeToArray(strCfg, OSD_MAX_SIZE);
                SROD_PV_VideoOSDOperation(OP_DELETE, strCfg, len, nullptr, 0);
                m_OSDdata.mutable_osds()->erase(m_OSDdata.osds().begin() + i);
                m_LastOSDPos.mutable_osds()->erase(m_LastOSDPos.osds().begin() + i);
            }
            i++;
        }
        int modelIdx = rowCnt - 2;
        if(modelIdx < -1)
            modelIdx = -1;
        int osdIdx = modelIdx;
        if(osdIdx < 0)
            osdIdx = 0;
        m_OSDTable->removeRow(m_OSDTable->currentRow());
        m_CurrentOSDIdx = m_OSDTable->model()->index(-1, 0);
        Jump2RowOSD(false, m_OSDTable->model()->index(modelIdx, 0));
        m_SystemCfg.set_osd_index(osdIdx);
        emit SigUpdateOSD();
    }
}

void SettingDialog::on_OSDExportBtn_clicked()
{
    WarningDialog warn(this);
    warn.SetTitle(tr("导出表格"));
    if(!OSDDataCheck(m_OSDTable->currentRow()))
    {
        warn.SetBody(tr("请完成修改后再导出表格"));
        warn.exec();
        return;
    }
    QString path = m_SystemCfg.data_dir().c_str();
    QDir dir(path);
    if (!dir.exists())
    {
        warn.SetBody(tr("导出目录不存在,请重新设置"));
        warn.exec();
        return;
    }
    path += QString("/TitlesInfo%1.xls").arg(QDateTime::currentDateTime().toString("yyyyMMddhhmmss"));

    QAxObject *excel = new QAxObject(this);
    if(excel->setControl("Excel.Application"))
    {

    }
    else
    {
        delete excel;
        warn.SetBody(tr("请先安装office软件"));
        warn.exec();
        return;
    }
    excel->dynamicCall("SetVisible (bool Visible)", "false");
    excel->setProperty("DisplayAlerts", false);
    QAxObject *books = excel->querySubObject("WorkBooks");
    books->dynamicCall("Add");
    QAxObject *book = excel->querySubObject("ActiveWorkBook");
    QAxObject *sheet = book->querySubObject("WorkSheets(int)", 1);

    QVariantList rowList;
    QStringList horizontalcolList;
    for(int cols=1; cols < ui->OSDTableWidget->horizontalHeader()->count(); cols++)
    {
        horizontalcolList.append(ui->OSDTableWidget->horizontalHeaderItem(cols)->text());
    }
    rowList.append(horizontalcolList);
    for(int rows=0; rows < ui->OSDTableWidget->rowCount(); rows++)
    {
        QStringList colList;
        for(int cols=1; cols < ui->OSDTableWidget->columnCount(); cols++)
        {
            colList.append(ui->OSDTableWidget->item(rows, cols)->text());
        }
        rowList.append(colList);
    }
    QVariant var = QVariant(rowList);
    QString rangeStr = convertToRangeStr(ui->OSDTableWidget->rowCount() + 1, ui->OSDTableWidget->columnCount()-1);
    QAxObject *range = sheet->querySubObject("Range(const QVariant&)", QVariant(rangeStr));
    range->dynamicCall("SetValue(const QVariant&)", var);
    book->dynamicCall("SaveAs(const QString&)", QDir::toNativeSeparators(path));
    book->dynamicCall("Close(Boolean)", false);
    excel->dynamicCall("Quit(void)");

    delete range;
    delete sheet;
    delete book;
    delete books;
    delete excel;
    warn.SetBody(tr("导出完成"));
    warn.exec();
}

QString SettingDialog::convertToRangeStr(int row, int col)
{
    QString start, stop;
    if(row <= 0 || col <= 0)
        return QString();

    start = QString("A1:");
    if(col > 26)
    {
        char firstChar = 'A' + (col-1) / 26;
        char secondChar = 'A' + (col-1) % 26;
        stop = QString(QByteArray(1, firstChar)) + \
                QString(QByteArray(1, secondChar)) + \
                QString::number(row);
    }
    else
    {
        char colChar = 'A' + col - 1;
        stop = QString(QByteArray(1, colChar))+QString::number(row);
    }
    return start+stop;
}

void SettingDialog::on_OSDHeadBtn_clicked(bool checked)
{
    if(!checked)
        return;
    SetOSD(ENM_OSDPAGE_HEAD);
}

void SettingDialog::on_OSDBodyBtn_clicked(bool checked)
{
    if(!checked)
        return;
    SetOSD(ENM_OSDPAGE_BODY);
}

void SettingDialog::on_OSDTailBtn_clicked(bool checked)
{
    if(!checked)
        return;
    SetOSD(ENM_OSDPAGE_TAIL);
}

void SettingDialog::on_OSDTableWidget_pressed(const QModelIndex &index)
{
    Jump2RowOSD(true, m_OSDTable->model()->index(m_OSDTable->currentRow(), 0));
}

void SettingDialog::on_TestingLocationValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_TASKLOCATION)->setText(arg1);
}


void SettingDialog::on_TaskNameValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_TASKNAME)->setText(arg1);
}


void SettingDialog::on_TaskNumValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_TASKNUM)->setText(arg1);
}

void SettingDialog::on_TestCompanyValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_TESTORG)->setText(arg1);
}

void SettingDialog::on_StartNoValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_STARTNO)->setText(arg1);
}

void SettingDialog::on_StopNoValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_ENDNO)->setText(arg1);
}

void SettingDialog::on_WellDeepValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_DEPTH)->setText(arg1);
}

void SettingDialog::on_TestingStaffValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_TESTER)->setText(arg1);
}

void SettingDialog::on_TestingDirectionValue_currentTextChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_TESTDIRECTION)->setText(arg1);
}

void SettingDialog::on_TestDateValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_TESTDAE)->setText(arg1);
}

void SettingDialog::on_PipeTypeValue_currentTextChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_PIPETYPE)->setText(arg1);
}

void SettingDialog::on_PipeMaterialValue_currentTextChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_PIPEMATRIAL)->setText(arg1);
}

void SettingDialog::on_PipeLengthValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_PIPELENGTH)->setText(arg1);
}

void SettingDialog::on_PipeDiameterValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_PIPEDIAMETER)->setText(arg1);
}

void SettingDialog::on_LongitudeValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_LONGITUDE)->setText(arg1);
}

void SettingDialog::on_LatitudeValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_LATITUDE)->setText(arg1);
}

void SettingDialog::on_AltitudeValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_ALTITUDE)->setText(arg1);
}

void SettingDialog::on_RemarkValue_textChanged(const QString &arg1)
{
    m_OSDTable->item(m_OSDTable->currentRow(), ENM_OSD_REMAKE)->setText(arg1);
}

void SettingDialog::on_FilePathBtn_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this, tr("选择保存路径"), QDir::currentPath());
    if(!dir.isEmpty())
    {
        ui->FilePathLEdit->setText(dir);
    }
}

void SettingDialog::on_BrightnessSlider_valueChanged(int value)
{
    ui->BrightnessValue->setText(QString::number(value));
    if(value == m_VideoProperty.brightness)
        return;
    if(!m_isBatch)
        SetVideoPropertySilder(ENM_VIDEOPEOPERTY_BRIGHTNESS, value);
}

void SettingDialog::on_ContrastSlider_valueChanged(int value)
{
    ui->ContrastValue->setText(QString::number(value));
    if(value == m_VideoProperty.contrast)
        return;
    if(!m_isBatch)
        SetVideoPropertySilder(ENM_VIDEOPEOPERTY_CONTRAST, value);
}

void SettingDialog::on_HueSlider_valueChanged(int value)
{
    ui->HueValue->setText(QString::number(value));
    if(value == m_VideoProperty.hue)
        return;
    if(!m_isBatch)
        SetVideoPropertySilder(ENM_VIDEOPEOPERTY_HUE, value);
}

void SettingDialog::on_SaturationSlider_valueChanged(int value)
{
    ui->SaturationValue->setText(QString::number(value));
    if(value == m_VideoProperty.saturation)
        return;
    if(!m_isBatch)
        SetVideoPropertySilder(ENM_VIDEOPEOPERTY_SATURATION, value);
}

void SettingDialog::on_SharpnessSlider_valueChanged(int value)
{
    ui->SharpnessValue->setText(QString::number(value));
    if(value == m_VideoProperty.sharpness)
        return;
    if(!m_isBatch)
        SetVideoPropertySilder(ENM_VIDEOPEOPERTY_SHARPNESS, value);
}

void SettingDialog::on_ResetBtn_clicked()
{
    ui->VFlipBtn->setChecked(false);
    ui->HFlipBtn->setChecked(false);

    if(m_SystemCfg.device_type() == "Analog" || m_SystemCfg.device_type() == "Analog_Old")
        SROD_Media_SetVideoMirrorSource(3,m_SourceMedia);
    else
        emit SigSetVideoMirror(3);

}

void SettingDialog::on_HFlipBtn_clicked(bool checked)
{
    int val = 0;
    if(checked)
    {
        if(ui->VFlipBtn->isChecked())
            val = 0;
        else
            val = 2;
    }
    else
    {
        if(ui->VFlipBtn->isChecked())
            val = 1;
        else
            val = 3;
    }    
    if(m_SystemCfg.device_type() == "Analog" || m_SystemCfg.device_type() == "Analog_Old")
       SROD_Media_SetVideoMirrorSource(val,m_SourceMedia);
    else
        emit SigSetVideoMirror(val);
}

void SettingDialog::on_VFlipBtn_clicked(bool checked)
{
    int val = 0;
    if(checked)
    {
        if(ui->HFlipBtn->isChecked())
            val = 0;
        else
            val = 1;
    }
    else
    {
        if(ui->HFlipBtn->isChecked())
            val = 2;
        else
            val = 3;
    }  
    if(m_SystemCfg.device_type() == "Analog" || m_SystemCfg.device_type() == "Analog_Old")
       SROD_Media_SetVideoMirrorSource(val,m_SourceMedia);
    else
         emit SigSetVideoMirror(val);

}

void SettingDialog::on_ProbationBtn_clicked()
{
   bool dark = false;
   if(m_SystemCfg.theme() == Srod::PipeVideo::THEME_DARK)
       dark = true;
   ProbationDialog *dia = new ProbationDialog(m_SystemCfg.code().c_str(),m_SystemCfg.end_time().c_str(),dark,this);
   // connect(dia,SIGNAL(SignalsLockOn(char *)),this,SIGNAL(SignalsLockOn(char *)));
    connect(dia,SIGNAL(SignalsSaveCode(QString,QString)),this,SLOT(SlotSaveCode(QString,QString)));
    dia->exec();
}

void SettingDialog::on_CrashBtn_clicked()
{
     QEventLoop eventLoop;
       int exit = 0;
    //  崩溃日志提交
    //   找到DumpCrashes文件夹
    QString currentpath =  QCoreApplication::applicationDirPath();
    QDir dir(currentpath + "/" + "DumpCrashes");
    m_WarningDialog = new WarningDialog(this);
    if(!dir.exists())
    {
        m_WarningDialog->SetBody(tr("无崩溃日志"));
        m_WarningDialog->SetTitle(tr("警告"));
        m_WarningDialog->exec();
        return;
    }

    QNetworkAccessManager manager;
    QUrl url;
    /* 设置通讯协议 */
    url.setScheme("ftp");
    /* 设置用户名 */
    url.setUserName("ftpuser");
    /* 设置密码 */
    url.setPassword("111111");
    /* 设置主机，也可以是域名 */
    url.setHost("150.138.181.89");
    /* 设置端口号，一般为21 */
    url.setPort(21);
    int num = 0;
    int filenum = 0;
    dir.setFilter(QDir::Files);
    //  WaitDialog *dia;
    m_WaitDialog = new WaitDialog(this);
    connect(m_WaitDialog,&WaitDialog::cancel_waiting_signal,&eventLoop,&QEventLoop::quit);
    connect(m_WaitDialog,&WaitDialog::cancel_waiting_signal,[&](){
        exit = 1;
        return;
    });
    QHostInfo::lookupHost("www.baidu.com",[=](QHostInfo host){
        if (host.error() != QHostInfo::NoError)
        {
            emit m_WaitDialog->cancel_waiting_signal();
            m_WaitDialog->close();
            m_WarningDialog->SetBody(tr("上传失败，请检查网络"));
            m_WarningDialog->SetTitle(tr("警告"));
            m_WarningDialog->exec();
            return;
        }
         });



    m_WaitDialog->set_text(tr("正在上传中，请稍后"));
    m_WaitDialog->set_btn_cancel(true);
    m_WaitDialog->show();

    foreach(QFileInfo info,dir.entryInfoList())
    {
        if(info.isFile() && info.suffix()=="dmp")
        {


//            QHostInfo::lookupHost("www.baidu.com",[=](QHostInfo host){
//                if (host.error() != QHostInfo::NoError)
//                {
//                    m_WaitDialog->close();
//                    m_WarningDialog->SetBody(tr("上传失败，请检查网络"));
//                    m_WarningDialog->SetTitle(tr("警告"));
//                    m_WarningDialog->exec();
//                    return;
//                }
//            });

            filenum+=1;
            //设置路径
            url.setPath(QString("/home/ftpuser/ftp_dir/%1").arg(info.fileName()));
            QFile file(info.filePath());
            file.open(QIODevice::ReadOnly);
            /* 读取本地文件数据 */
            QByteArray data = file.readAll();
            file.close();

            QNetworkRequest request(url);
            /* 上传数据，上传成功后会在远端创建/tmp/hello.png文件 */
            QNetworkReply* reply = manager.put(request, data);


            connect(reply, SIGNAL(finished()), &eventLoop, SLOT(quit()));


            //  connect(dia, SIGNAL(finished(int)), &eventLoop, SLOT(quit()));

            /* 进入等待，但事件循环依然进行 */
            eventLoop.exec();
            if(exit == 1)
            {
                return;
            }
            // dia->close();

//            if (reply->error() != QNetworkReply::NoError)
//            {
//                m_WaitDialog->close();

//                m_WarningDialog->SetBody(tr("上传失败，请检查网络"));
//                m_WarningDialog->SetTitle(tr("警告"));
//                m_WarningDialog->exec();
//                return;
//            }
            if (reply->error() == QNetworkReply::NoError)
            {
                num+=1;
            }
        }
    }
    if(filenum == 0)
    {
        m_WaitDialog->close();

        m_WarningDialog->SetBody(tr("上传失败或无崩溃日志"));
        m_WarningDialog->SetTitle(tr("警告"));
        m_WarningDialog->exec();
        return;
    }
    if(num == filenum)
    {
        m_WaitDialog->close();

        m_WarningDialog->SetBody(tr("上传成功"));
        m_WarningDialog->SetTitle(tr("提示"));
        m_WarningDialog->exec();
        return;
    }
}

void SettingDialog::on_OSDTabWidget_tabBarClicked(int index)
{
    if(ui->OSDTabWidget->currentIndex() == index)
    {
        return;
    }
    int currRow = m_OSDTable->currentRow();
    if(currRow >= m_OSDdata.osds_size())
        SetOSD(ENM_OSDPAGE_NONE);
    else if(!ui->OSDHeadBtn->isChecked() && !ui->OSDBodyBtn->isChecked() && !ui->OSDTailBtn->isChecked())
        SetOSD(ENM_OSDPAGE_BODY);
    ui->OSDTabWidget->setCurrentIndex(index);
}

void SettingDialog::on_FontSizeCBox_currentIndexChanged(const QString &arg1)
{
    if(ui->FontSizeCBox->currentIndex() < 0)
        return;
    else if(arg1.toUInt() == m_CurrFontSize)
        return;
    m_CurrFontSize = arg1.toUInt();
    SetPosFont();
}

void SettingDialog::on_FontsCBox_currentIndexChanged(const QString &arg1)
{
    if(ui->FontsCBox->currentIndex() < 0)
        return;
    QString newvalue = "";
    if(arg1 == "Arial")
    {
        newvalue = "宋体";
    }
    if(newvalue == NULL)
    {
        if(arg1 == m_CurrFonts)
            return;
        m_CurrFonts = arg1;
        SetPosFont();
    }
    else
    {
        if(newvalue == m_CurrFonts)
            return;
        m_CurrFonts = newvalue;
        SetPosFont();
    }

}

void SettingDialog::on_FontColorCBox_currentIndexChanged(const int &arg1)
{
    QString color;
    switch(arg1)
    {
    case 0:
        return;
    case 1:
        color = "FFFFFF";
        break;
    case 2:
        color = "000000";
        break;
    case 3:
        color = "FF0000";
        break;
    case 4:
        color = "00FF00";
        break;
    case 5:
        color = "0000FF";
        break;
    }
    if(color == m_CurrColor)
        return;
    m_CurrColor = color;
    SetPosFont();
}

void SettingDialog::on_OSDColorBtn_clicked()
{
    QString strColor;
    switch(m_CurrentOSDTitle)
    {
    case ENM_OSDPAGE_HEAD:
        strColor = tr("片头颜色");
        break;
    case ENM_OSDPAGE_BODY:
        strColor = tr("片中颜色");
        break;
    case ENM_OSDPAGE_TAIL:
        strColor = tr("片尾颜色");
        break;
    }
    QColor OSDColor = QColorDialog::getColor(Qt::white, this, strColor);
    if(!OSDColor.isValid())
        return;
    QString red;
    QString green;
    QString blue;
    uint p_r = OSDColor.red();
    uint p_g = OSDColor.green();
    uint p_b = OSDColor.blue();
    if(p_r < 16)
        red = "0";
    red += QString::number(p_r, 16);
    if(p_g < 16)
        green = "0";
    green += QString::number(p_g, 16);
    if(p_b < 16)
        blue = "0";
    blue += QString::number(p_b, 16);
    m_CurrColor = red + green + blue;
    SetPosFont();
}

void SettingDialog::on_JpgCBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        ui->PngCBox->setEnabled(true);
        ui->PngCBox->setCheckState(Qt::Unchecked);
        ui->JpgCBox->setEnabled(false);
    }
}

void SettingDialog::on_PngCBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        ui->JpgCBox->setEnabled(true);
        ui->JpgCBox->setCheckState(Qt::Unchecked);
        ui->PngCBox->setEnabled(false);
    }
}

void SettingDialog::on_Mp4CBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        ui->AviCBox->setEnabled(true);
        ui->AviCBox->setCheckState(Qt::Unchecked);
        ui->Mp4CBox->setEnabled(false);
    }
}

void SettingDialog::on_AviCBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        ui->Mp4CBox->setEnabled(true);
        ui->Mp4CBox->setCheckState(Qt::Unchecked);
        ui->AviCBox->setEnabled(false);
    }
}

void SettingDialog::on_CalibrationTableWidget_itemPressed(QTableWidgetItem *item)
{
    int nRow = item->row();
//    if(nRow == m_CalibCurrentRow)
//        return;
    emit SigStartCalibration(0, false);
    if(ui->MeasureLBtn->isChecked())
        ui->MeasureLBtn->setChecked(false);
    if(ui->MeasureHBtn->isChecked())
        ui->MeasureHBtn->setChecked(false);
    m_CalibCurrentRow = nRow;
    ui->LiftZeroBtn->setVisible(false);
    ui->LiftUpBtn->setVisible(false);
    ui->LiftDownBtn->setVisible(false);
    ui->PtzCenterBtn->setVisible(false);
    ui->MeasureLValue->setVisible(true);
    ui->CalibrationLValue->setVisible(true);
    ui->MeasureHValue->setVisible(true);
    ui->CalibrationHValue->setVisible(true);
    ui->StopLValue->setVisible(true);
    ui->StopHValue->setVisible(true);
    ui->WanningLValue->setVisible(true);
    ui->WanningHValue->setVisible(true);
    ui->AValue->setVisible(true);
    ui->BValue->setVisible(true);
    ui->MeasureLBtn->setVisible(true);
    ui->MeasureHBtn->setVisible(true);
    if(nRow == 6)
    {
        ui->LiftZeroBtn->setVisible(true);
        ui->LiftZeroBtn->setGeometry(1210, 580, 150, 40);
        ui->LiftUpBtn->setVisible(true);
        ui->LiftUpBtn->setGeometry(1200, 530, 80, 40);
        ui->LiftDownBtn->setVisible(true);
        ui->LiftDownBtn->setGeometry(1290, 530, 80, 40);
    }
    else if(nRow >= 8)
    {
        if(nRow == 8)
        {
            ui->PtzCenterBtn->setVisible(true);
            ui->PtzCenterBtn->setGeometry(580, 555, 150, 40);
        }
        else
        {
            ui->PtzCenterBtn->setVisible(false);
        }
        ui->MeasureLValue->setVisible(false);
        ui->CalibrationLValue->setVisible(false);
        ui->MeasureHValue->setVisible(false);
        ui->CalibrationHValue->setVisible(false);
        ui->StopLValue->setVisible(false);
        ui->StopHValue->setVisible(false);
        ui->WanningLValue->setVisible(false);
        ui->WanningHValue->setVisible(false);
        ui->AValue->setVisible(false);
        ui->BValue->setVisible(false);
        ui->MeasureLBtn->setVisible(false);
        ui->MeasureHBtn->setVisible(false);
    }
    if(nRow < 8)
    {
        ui->MeasureLValue->setText(ui->CalibrationTableWidget->item(nRow, 2)->text());
        ui->CalibrationLValue->setText(ui->CalibrationTableWidget->item(nRow, 3)->text());
        ui->MeasureHValue->setText(ui->CalibrationTableWidget->item(nRow, 4)->text());
        ui->CalibrationHValue->setText(ui->CalibrationTableWidget->item(nRow, 5)->text());
        ui->AValue->setText(ui->CalibrationTableWidget->item(nRow, 6)->text());
        ui->BValue->setText(ui->CalibrationTableWidget->item(nRow, 7)->text());
        ui->StopLValue->setText(ui->CalibrationTableWidget->item(nRow, 8)->text());
        ui->StopHValue->setText(ui->CalibrationTableWidget->item(nRow, 9)->text());
        ui->WanningLValue->setText(ui->CalibrationTableWidget->item(nRow, 10)->text());
        ui->WanningHValue->setText(ui->CalibrationTableWidget->item(nRow, 11)->text());
    }
}

void SettingDialog::on_LiftZeroBtn_clicked()
{
    SigCalibrationCtrl(ENM_CALIBRATION_CMD_ZERO);
}

void SettingDialog::on_LiftUpBtn_pressed()
{
    SigCalibrationCtrl(ENM_CALIBRATION_CMD_UP);
}

void SettingDialog::on_LiftUpBtn_released()
{
    SigCalibrationCtrl(ENM_CALIBRATION_CMD_STOP);
}

void SettingDialog::on_LiftDownBtn_pressed()
{
    SigCalibrationCtrl(ENM_CALIBRATION_CMD_DOWN);
}

void SettingDialog::on_LiftDownBtn_released()
{
    SigCalibrationCtrl(ENM_CALIBRATION_CMD_STOP);
}

void SettingDialog::on_PtzCenterBtn_clicked()
{
    SigCalibrationCtrl(ENM_CALIBRATION_CMD_CENTER);
}

void SettingDialog::on_MeasureLBtn_clicked(bool checked)
{
    if(checked == true && ui->MeasureHBtn->isChecked())
        ui->MeasureHBtn->setChecked(false);
    emit SigStartCalibration(ui->CalibrationTableWidget->currentRow(), checked);
}

void SettingDialog::on_MeasureHBtn_clicked(bool checked)
{
    if(checked == true && ui->MeasureLBtn->isChecked())
        ui->MeasureLBtn->setChecked(false);
    emit SigStartCalibration(ui->CalibrationTableWidget->currentRow(), checked);
}

void SettingDialog::on_MeasureLValue_textChanged(const QString &arg1)
{
    ui->CalibrationTableWidget->item(m_CalibCurrentRow, 2)->setText(arg1);
}

void SettingDialog::on_MeasureHValue_textChanged(const QString &arg1)
{
    ui->CalibrationTableWidget->item(m_CalibCurrentRow, 4)->setText(arg1);
}

void SettingDialog::on_CalibrationLValue_textChanged(const QString &arg1)
{
    ui->CalibrationTableWidget->item(m_CalibCurrentRow, 3)->setText(arg1);
}

void SettingDialog::on_CalibrationHValue_textChanged(const QString &arg1)
{
    ui->CalibrationTableWidget->item(m_CalibCurrentRow, 5)->setText(arg1);
}

void SettingDialog::on_StopLValue_textChanged(const QString &arg1)
{
    ui->CalibrationTableWidget->item(m_CalibCurrentRow, 8)->setText(arg1);
    m_StopLValue = arg1.toFloat();
}

void SettingDialog::on_StopHValue_textChanged(const QString &arg1)
{
    ui->CalibrationTableWidget->item(m_CalibCurrentRow, 9)->setText(arg1);
    m_StopHValue = arg1.toFloat();
}

void SettingDialog::on_WanningLValue_textChanged(const QString &arg1)
{
    ui->CalibrationTableWidget->item(m_CalibCurrentRow, 10)->setText(arg1);
}

void SettingDialog::on_WanningHValue_textChanged(const QString &arg1)
{
    ui->CalibrationTableWidget->item(m_CalibCurrentRow, 11)->setText(arg1);
}

void SettingDialog::on_AValue_textChanged(const QString &arg1)
{
    ui->CalibrationTableWidget->item(m_CalibCurrentRow, 6)->setText(arg1);
}

void SettingDialog::on_BValue_textChanged(const QString &arg1)
{
    ui->CalibrationTableWidget->item(m_CalibCurrentRow, 7)->setText(arg1);
}

void SettingDialog::on_TasknameCBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        m_NameRule[0] = (uchar)0x01;
    }
    else if(arg1 == Qt::Unchecked)
    {
        m_NameRule[0] = (uchar)0;
    }
    BuildNameRule();
}

void SettingDialog::on_TaskNumCBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        m_NameRule[1] = (uchar)0x01;
    }
    else if(arg1 == Qt::Unchecked)
    {
        m_NameRule[1] = (uchar)0;
    }
    BuildNameRule();
}

void SettingDialog::on_StartNoBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        m_NameRule[2] = (uchar)0x01;
    }
    else if(arg1 == Qt::Unchecked)
    {
        m_NameRule[2] = (uchar)0;
    }
    BuildNameRule();
}

void SettingDialog::on_PipediameterCBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        m_NameRule[3] = (uchar)0x01;
    }
    else if(arg1 == Qt::Unchecked)
    {
        m_NameRule[3] = (uchar)0;
    }
    BuildNameRule();
}

void SettingDialog::on_TestPositionBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        m_NameRule[4] = (uchar)0x01;
    }
    else if(arg1 == Qt::Unchecked)
    {
        m_NameRule[4] = (uchar)0;
    }
    BuildNameRule();
}

void SettingDialog::on_TestdirectionCBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        m_NameRule[5] = (uchar)0x01;
    }
    else if(arg1 == Qt::Unchecked)
    {
        m_NameRule[5] = (uchar)0;
    }
    BuildNameRule();
}

void SettingDialog::on_PipeTypeCBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        m_NameRule[6] = (uchar)0x01;
    }
    else if(arg1 == Qt::Unchecked)
    {
        m_NameRule[6] = (uchar)0;
    }
    BuildNameRule();
}

void SettingDialog::on_PipematerialCBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
    {
        m_NameRule[7] = (uchar)0x01;
    }
    else if(arg1 == Qt::Unchecked)
    {
        m_NameRule[7] = (uchar)0;
    }
    BuildNameRule();
}

void SettingDialog::on_DistanceCBox_currentIndexChanged(const QString &arg1)
{
    if(arg1 == "Meter")
    {
        ui->unit1->setText("m");
        ui->unit1_2->setText("mm");
        ui->unit1_3->setText("m");
    }
    else
    {
        ui->unit1->setText("ft");
        ui->unit1_2->setText("in");
        ui->unit1_3->setText("ft");
    }
}

void SettingDialog::on_SetDefaultBtn_clicked()
{
     if(m_SystemCfg.ptz_type() == "SD1050F")
     {
         ui->BrightnessSlider->setValue(0);
         ui->ContrastSlider->setValue(50);
         ui->HueSlider->setValue(0);
         ui->SaturationSlider->setValue(64);
         ui->SharpnessSlider->setValue(72);
         m_VideoProperty.brightness = 0;
         m_VideoProperty.contrast = 50;
         m_VideoProperty.hue = 0;
         m_VideoProperty.saturation = 64;
         m_VideoProperty.sharpness = 72;
         emit SigSetVideoProprety(m_VideoProperty);
     }
     else
     {
         m_isBatch = true;
         ui->BrightnessSlider->setValue(64);
         ui->ContrastSlider->setValue(60);
         ui->HueSlider->setValue(60);
         ui->SaturationSlider->setValue(60);
         ui->SharpnessSlider->setValue(60);
         m_VideoProperty.brightness = 64;
         m_VideoProperty.contrast = 60;
         m_VideoProperty.hue = 60;
         m_VideoProperty.saturation = 60;
         m_VideoProperty.sharpness = 60;
        m_isBatch = false;
         emit SigSetVideoProprety(m_VideoProperty);
     }

}

void SettingDialog::on_JoystickBtn_clicked()
{
    int currIdx = ui->JoystickCBox->currentIndex();
    if(currIdx == 0)
    {
      //  emit SigDisconnectJoy(true);
    }
    else if(currIdx == 1)
    {
        Srod7133cDialog joyObj;
        connect(&joyObj, &Srod7133cDialog::SigConnectSerial, this, &SettingDialog::SlotConnectSerial);
        joyObj.SetSerialInfo(m_SystemCfg.joystick_com().c_str(), m_SystemCfg.joystick_baudrate());
        //connect(&joyObj, &Srod7133cDialog::SigJoystickCmd, this, &SettingDialog::SigJoystickCmd);
        if(joyObj.exec() == QDialog::Accepted)
        {
            QString serial;
            int baud;
            joyObj.GetSerialInfo(serial, baud);
            //if(serial != m_SystemCfg.joystick_com().c_str() || baud != m_SystemCfg.joystick_baudrate())
            //emit SigJoystick(currIdx, serial, baud);
            m_SystemCfg.set_joystick_type(currIdx);
            m_SystemCfg.set_joystick_com(serial.toStdString());
            m_SystemCfg.set_joystick_baudrate(baud);
        }
        disconnect(&joyObj, &Srod7133cDialog::SigConnectSerial, this, &SettingDialog::SlotConnectSerial);
    }
    else if(currIdx == 2)
    {
        JoystickSettingDialog dialog("");
        if(dialog.exec() == QDialog::Accepted)
        {
           m_strstr = dialog.widget_settings();
           emit SigUpdateHandle(m_strstr);
        }
    }
    else if(currIdx == 3)
    {
        //此处添加查找信道的方法
       int ret =  SROD_PV_GetJoystickChannel();
       int index = ret -1;

        CtrlBoxDialog ctrlBox;
        connect(&ctrlBox, &CtrlBoxDialog::SigConnectSerial, this, &SettingDialog::SlotConnectSerial);
        connect(&ctrlBox, &CtrlBoxDialog::SigChangeChannel, this, &SettingDialog::SlotChangeChannel);
        ctrlBox.SetSerialInfo(m_SystemCfg.joystick_com().c_str(), m_SystemCfg.joystick_baudrate(),index);
        if(ctrlBox.exec() == QDialog::Accepted)
        {
            QString serial;
            int baud;
            ctrlBox.GetSerialInfo(serial, baud);
            m_SystemCfg.set_joystick_type(currIdx);
            m_SystemCfg.set_joystick_com(serial.toStdString());
            m_SystemCfg.set_joystick_baudrate(baud);
        }
    }
}

void SettingDialog::FillDefaultValue()
{
    Srod::PipeVideo::VideoOSD* newOSD = m_OSDdata.add_osds();
    SetOsdValue(newOSD, false, 1);
    char buf[2048] = {0};
    int len = newOSD->ByteSizeLong();
    newOSD->SerializeToArray(buf, 2048);
    SROD_PV_VideoOSDOperation(OP_CREATE, buf, len, nullptr, 0);
}

void SettingDialog::SetOsdValue(Srod::PipeVideo::VideoOSD *newOSD, bool p_value, int p_row)
{
    QString head;
    if(p_row < m_OSDTable->rowCount())
        newOSD->set_id(m_OSDTable->item(p_row, 0)->text().toStdString());
    else
        newOSD->set_id(QString::number(p_row).toStdString());
    newOSD->set_username(m_CurrentUser.username());
    newOSD->set_updated_ts(QDateTime::currentMSecsSinceEpoch());
    Srod::PipeVideo::OsdFont* hfont = newOSD->mutable_head_font();
    hfont->set_file("微软雅黑");
    hfont->set_color("FFFFFF");
    hfont->set_size(24);
    hfont = newOSD->mutable_body_font();
    hfont->set_file("微软雅黑");
    hfont->set_color("FFFFFF");
    hfont->set_size(24);
    hfont = newOSD->mutable_tail_font();
    hfont->set_file("微软雅黑");
    hfont->set_color("FFFFFF");
    hfont->set_size(24);
    auto osdMap = newOSD->mutable_osds();
    Srod::PipeVideo::OSDField value;
    value.set_type(Srod::PipeVideo::OSD_FIELD_TEXT);
    value.set_enable(0x07);

    value.mutable_head_pos()->set_x(120);
    value.mutable_head_pos()->set_y(300);
    value.mutable_body_pos()->set_x(75);
    value.mutable_body_pos()->set_y(460);
    value.mutable_tail_pos()->set_x(120);
    value.mutable_tail_pos()->set_y(300);
    head = m_OSDTitleHead.at(ENM_OSD_TASKLOCATION - 1) + ":";
    if(!p_value)
        value.set_text((head + "深圳市龙华区").toStdString());
    else
        value.set_text((head + ui->TestingLocationValue->text()).toStdString());
    (*osdMap)[std::string("inspect_location")] = value;

    value.mutable_head_pos()->set_x(120);
    value.mutable_head_pos()->set_y(150);
    value.mutable_body_pos()->set_x(75);
    value.mutable_body_pos()->set_y(30);
    value.mutable_tail_pos()->set_x(120);
    value.mutable_tail_pos()->set_y(150);
    head = m_OSDTitleHead.at(ENM_OSD_TASKNAME - 1) + ":";
    if(!p_value)
        value.set_text((head + "排水管道普查").toStdString());
    else
        value.set_text((head + ui->TaskNameValue->text()).toStdString());
    (*osdMap)[std::string("task_name")] = value;

    value.mutable_head_pos()->set_x(120);
    value.mutable_head_pos()->set_y(180);
    value.mutable_body_pos()->set_x(75);
    value.mutable_body_pos()->set_y(55);
    value.mutable_tail_pos()->set_x(120);
    value.mutable_tail_pos()->set_y(180);
    head = m_OSDTitleHead.at(ENM_OSD_TASKNUM - 1) + ":";
    if(!p_value)
        value.set_text((head + "PC20").toStdString());
    else
        value.set_text((head + ui->TaskNumValue->text()).toStdString());
    (*osdMap)[std::string("task_number")] = value;

    value.mutable_head_pos()->set_x(120);
    value.mutable_head_pos()->set_y(270);
    value.mutable_body_pos()->set_x(75);
    value.mutable_body_pos()->set_y(435);
    value.mutable_tail_pos()->set_x(120);
    value.mutable_tail_pos()->set_y(270);
    head = m_OSDTitleHead.at(ENM_OSD_TESTORG - 1) + ":";
    if(!p_value)
        value.set_text((head + "深圳市施罗德工业集团").toStdString());
    else
        value.set_text((head + ui->TestCompanyValue->text()).toStdString());
    (*osdMap)[std::string("inspect_org")] = value;

    value.mutable_head_pos()->set_x(640);
    value.mutable_head_pos()->set_y(150);
    value.mutable_body_pos()->set_x(410);
    value.mutable_body_pos()->set_y(30);
    value.mutable_tail_pos()->set_x(640);
    value.mutable_tail_pos()->set_y(150);
    head = m_OSDTitleHead.at(ENM_OSD_STARTNO - 1) + ":";
    if(!p_value)
        value.set_text((head + "Y010").toStdString());
    else
        value.set_text((head + ui->StartNoValue->text()).toStdString());
    (*osdMap)[std::string("start_manhole_code")] = value;

    value.mutable_head_pos()->set_x(640);
    value.mutable_head_pos()->set_y(180);
    value.mutable_body_pos()->set_x(410);
    value.mutable_body_pos()->set_y(55);
    value.mutable_tail_pos()->set_x(640);
    value.mutable_tail_pos()->set_y(180);
    head = m_OSDTitleHead.at(ENM_OSD_ENDNO - 1) + ":";
    if(!p_value)
        value.set_text((head + "Y060").toStdString());
    else
        value.set_text((head + ui->StopNoValue->text()).toStdString());
    (*osdMap)[std::string("end_manhole_code")] = value;

    value.mutable_head_pos()->set_x(640);
    value.mutable_head_pos()->set_y(210);
    value.mutable_body_pos()->set_x(410);
    value.mutable_body_pos()->set_y(410);
    value.mutable_tail_pos()->set_x(640);
    value.mutable_tail_pos()->set_y(210);
    head = m_OSDTitleHead.at(ENM_OSD_DEPTH - 1) + ":";
    if(!p_value)
        value.set_text((head + "0").toStdString());
    else
        value.set_text((head + ui->WellDeepValue->text()).toStdString());
    (*osdMap)[std::string("manhole_start_depth")] = value;

    value.mutable_head_pos()->set_x(120);
    value.mutable_head_pos()->set_y(240);
    value.mutable_body_pos()->set_x(75);
    value.mutable_body_pos()->set_y(410);
    value.mutable_tail_pos()->set_x(120);
    value.mutable_tail_pos()->set_y(240);
    head = m_OSDTitleHead.at(ENM_OSD_TESTER - 1) + ":";
    if(!p_value)
        value.set_text((head + "大为").toStdString());
    else
         value.set_text((head + ui->TestingStaffValue->text()).toStdString());
    (*osdMap)[std::string("inspector")] = value;

    value.mutable_head_pos()->set_x(120);
    value.mutable_head_pos()->set_y(330);
    value.mutable_body_pos()->set_x(410);
    value.mutable_body_pos()->set_y(80);
    value.mutable_tail_pos()->set_x(120);
    value.mutable_tail_pos()->set_y(330);
    head = m_OSDTitleHead.at(ENM_OSD_TESTDIRECTION - 1) + ":";
    if(!p_value)
        value.set_text((head + "顺流").toStdString());
    else
        value.set_text((head + ui->TestingDirectionValue->currentText()).toStdString());
    (*osdMap)[std::string("inspect_direction")] = value;

    value.mutable_head_pos()->set_x(120);
    value.mutable_head_pos()->set_y(210);
    value.mutable_body_pos()->set_x(75);
    value.mutable_body_pos()->set_y(80);
    value.mutable_tail_pos()->set_x(120);
    value.mutable_tail_pos()->set_y(210);
    head = m_OSDTitleHead.at(ENM_OSD_TESTDAE - 1) + ":";
    if(!p_value)
        value.set_text((head + "0").toStdString());
    else
        value.set_text((head + ui->TestDateValue->text()).toStdString());
    (*osdMap)[std::string("inspect_date")] = value;

    value.mutable_head_pos()->set_x(640);
    value.mutable_head_pos()->set_y(300);
    value.mutable_body_pos()->set_x(800);
    value.mutable_body_pos()->set_y(55);
    value.mutable_tail_pos()->set_x(value.head_pos().x());
    value.mutable_tail_pos()->set_y(value.head_pos().y());
    head = m_OSDTitleHead.at(ENM_OSD_PIPETYPE - 1) + ":";
    if(!p_value)
        value.set_text((head + "雨水").toStdString());
    else
        value.set_text((head + ui->PipeTypeValue->currentText()).toStdString());
    (*osdMap)[std::string("pipe_type")] = value;

    value.mutable_head_pos()->set_x(640);
    value.mutable_head_pos()->set_y(330);
    value.mutable_body_pos()->set_x(800);
    value.mutable_body_pos()->set_y(80);
    value.mutable_tail_pos()->set_x(value.head_pos().x());
    value.mutable_tail_pos()->set_y(value.head_pos().y());
    head = m_OSDTitleHead.at(ENM_OSD_PIPEMATRIAL - 1) + ":";
    if(!p_value)
        value.set_text((head + "混凝土管").toStdString());
    else
        value.set_text((head + ui->PipeMaterialValue->currentText()).toStdString());
    (*osdMap)[std::string("pipe_matrial")] = value;

    value.mutable_head_pos()->set_x(640);
    value.mutable_head_pos()->set_y(270);
    value.mutable_body_pos()->set_x(410);
    value.mutable_body_pos()->set_y(460);
    value.mutable_tail_pos()->set_x(value.head_pos().x());
    value.mutable_tail_pos()->set_y(value.head_pos().y());
    head = m_OSDTitleHead.at(ENM_OSD_PIPELENGTH - 1) + ":";
    if(!p_value)
        value.set_text((head + "0").toStdString());
    else
        value.set_text((head + ui->PipeLengthValue->text()).toStdString());
    (*osdMap)[std::string("pipe_length")] = value;

    value.mutable_head_pos()->set_x(640);
    value.mutable_head_pos()->set_y(240);
    value.mutable_body_pos()->set_x(410);
    value.mutable_body_pos()->set_y(435);
    value.mutable_tail_pos()->set_x(value.head_pos().x());
    value.mutable_tail_pos()->set_y(value.head_pos().y());
    head = m_OSDTitleHead.at(ENM_OSD_PIPEDIAMETER - 1) + ":";
    if(!p_value)
        value.set_text((head + "0").toStdString());
    else
        value.set_text((head + ui->PipeDiameterValue->text()).toStdString());
    (*osdMap)[std::string("pipe_diameter")] = value;

    value.set_enable(0);
    value.mutable_head_pos()->set_x(50);
    value.mutable_head_pos()->set_y(500);
    value.mutable_body_pos()->set_x(800);
    value.mutable_body_pos()->set_y(245);
    value.mutable_tail_pos()->set_x(value.head_pos().x());
    value.mutable_tail_pos()->set_y(value.head_pos().y());
    head = m_OSDTitleHead.at(ENM_OSD_LONGITUDE - 1) + ":";
    if(!p_value)
        value.set_text(head.toStdString());
    else
        value.set_text((head + ui->LongitudeValue->text()).toStdString());
    (*osdMap)[std::string("longitude")] = value;

    value.mutable_head_pos()->set_x(50);
    value.mutable_head_pos()->set_y(530);
    value.mutable_body_pos()->set_x(800);
    value.mutable_body_pos()->set_y(270);
    value.mutable_tail_pos()->set_x(value.head_pos().x());
    value.mutable_tail_pos()->set_y(value.head_pos().y());
    head = m_OSDTitleHead.at(ENM_OSD_LATITUDE - 1) + ":";
    if(!p_value)
        value.set_text(head.toStdString());
    else
        value.set_text((head + ui->LatitudeValue->text()).toStdString());
    (*osdMap)[std::string("latitude")] = value;

    value.mutable_head_pos()->set_x(50);
    value.mutable_head_pos()->set_y(560);
    value.mutable_body_pos()->set_x(800);
    value.mutable_body_pos()->set_y(295);
    value.mutable_tail_pos()->set_x(value.head_pos().x());
    value.mutable_tail_pos()->set_y(value.head_pos().y());
    head = m_OSDTitleHead.at(ENM_OSD_ALTITUDE - 1) + ":";
    if(!p_value)
        value.set_text(head.toStdString());
    else
        value.set_text((head + ui->AltitudeValue->text()).toStdString());
    (*osdMap)[std::string("altitude")] = value;

    value.set_enable(0x07);
    value.mutable_head_pos()->set_x(320);
    value.mutable_head_pos()->set_y(360);
    value.mutable_body_pos()->set_x(75);
    value.mutable_body_pos()->set_y(485);
    value.mutable_tail_pos()->set_x(value.head_pos().x());
    value.mutable_tail_pos()->set_y(value.head_pos().y());
    head = m_OSDTitleHead.at(ENM_OSD_REMAKE - 1) + ":";
    if(!p_value)
        value.set_text(head.toStdString());
    else
        value.set_text((head + ui->RemarkValue->text()).toStdString());
    (*osdMap)[std::string("remark")] = value;

    value.set_type(Srod::PipeVideo::OSD_FIELD_TIME);
    value.set_enable(0x07);
    value.mutable_head_pos()->set_x(410);
    value.mutable_head_pos()->set_y(100);
    value.mutable_body_pos()->set_x(800);
    value.mutable_body_pos()->set_y(30);
    value.mutable_tail_pos()->set_x(value.head_pos().x());
    value.mutable_tail_pos()->set_y(value.head_pos().y());
    value.set_text("");
    (*osdMap)[std::string("time")] = value;

    value.set_type(Srod::PipeVideo::OSD_FIELD_TEXT);
    value.set_enable(0x02);
    value.mutable_head_pos()->set_x(0);
    value.mutable_head_pos()->set_y(0);
    value.mutable_body_pos()->set_x(800);
    value.mutable_body_pos()->set_y(410);
    value.mutable_tail_pos()->set_x(0);
    value.mutable_tail_pos()->set_y(0);
    head = m_OSDTitleHead.at(ENM_OSD_DISTANCE - 1) + ":";
    value.set_text(head.toStdString());
    (*osdMap)[std::string("distance")] = value;

    value.mutable_head_pos()->set_x(0);
    value.mutable_head_pos()->set_y(0);
    value.mutable_body_pos()->set_x(800);
    value.mutable_body_pos()->set_y(435);
    value.mutable_tail_pos()->set_x(0);
    value.mutable_tail_pos()->set_y(0);
    head = m_OSDTitleHead.at(ENM_OSD_SPEED - 1) + ":";
    value.set_text(head.toStdString());
    (*osdMap)[std::string("speed")] = value;

    value.mutable_head_pos()->set_x(0);
    value.mutable_head_pos()->set_y(0);
    value.mutable_body_pos()->set_x(800);
    value.mutable_body_pos()->set_y(460);
    value.mutable_tail_pos()->set_x(0);
    value.mutable_tail_pos()->set_y(0);
    head = m_OSDTitleHead.at(ENM_OSD_ZOOM - 1) + ":";
    value.set_text(head.toStdString());
    (*osdMap)[std::string("zoom")] = value;

    value.mutable_head_pos()->set_x(0);
    value.mutable_head_pos()->set_y(0);
    value.mutable_body_pos()->set_x(800);
    value.mutable_body_pos()->set_y(485);
    value.mutable_tail_pos()->set_x(0);
    value.mutable_tail_pos()->set_y(0);
    head = m_OSDTitleHead.at(ENM_OSD_SLOPE - 1) + ":";
    value.set_text(head.toStdString());
    (*osdMap)[std::string("slope")] = value;

    value.set_enable(0x05);
    value.mutable_head_pos()->set_x(410);
    value.mutable_head_pos()->set_y(50);
    value.mutable_body_pos()->set_x(0);
    value.mutable_body_pos()->set_y(0);
    value.mutable_tail_pos()->set_x(value.head_pos().x());
    value.mutable_tail_pos()->set_y(value.head_pos().y());
    value.set_text("");
    (*osdMap)[std::string("title")] = value;

    newOSD->set_head_effective(5);
    newOSD->set_body_effective(0);
    newOSD->set_tail_effective(5);
}
