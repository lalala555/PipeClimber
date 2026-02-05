
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "QVBoxLayout"
#include <QDebug>
#include <QBitmap>
#include <QMouseEvent>
#include "setting/settingdialog.h"
#include "SrodPipeVideoApi.h"
#include "SrodCallBackType.pb.h"
#include <QDateTime>
#include "PBSerializer.h"
#include "SrodMediaApi.h"
#include "SrodIpcApi.h"
#include "SrodPlayerApi.h"
#include "mediaManger/photoeditor.h"
#include "windows.h"
#include <QResource>
#include "powerdialog.h"
#include "QNoDebug"
#include "setting/probationdialog.h"
#include "UsbCameraSdk.h"
#include <QTextEdit>
#include <joystick/joysticksettingdialog.h>
#include "checkitemdialog.h"

//默认除雾时间 60秒
#define DEFOG_TIME 60
void sleep()
{
    QTime time;
    time.start();
    while(time.elapsed() < 50)             //等待时间流逝50ms
        QCoreApplication::processEvents();   //处理事件
}

bool g_WindowInitOK = false;
int CALLBACK PipeVideoCallback(void* pUser, int handle, int type, int error, void* pInParam, int inLength, void* pOutParam, int* outLength)
{
    if(pUser == nullptr)
        return 0;
    MainWindow* mainwindow = (MainWindow*)pUser;
    switch (type)
    {
    case Srod::CallBackType::CB_CABLE_CAR_STATUS:
    {
        if(!g_WindowInitOK)
            break;
        Srod::Device::CableCarStatus status;
        PBSerializer<Srod::Device::CableCarStatus>::ParseFromArray(status, pInParam, inLength);
        emit mainwindow->SigCableCarState(status);
        break;
    }
    case Srod::CallBackType::CB_CABLE_CAR_CTRL:
    {
        break;
    }
    case Srod::CallBackType::CB_CABLE_CAR_ATTRIBUTE:
    {
        Srod::Device::CableCarAttributeParam Attr;
        PBSerializer<Srod::Device::CableCarAttributeParam>::ParseFromArray(Attr, pInParam, inLength);
        emit mainwindow->SigCableCarAttr(Attr);
        break;
    }
    case Srod::CallBackType::CB_CAR_STATUS:
    {
        if(!g_WindowInitOK)
            break;
        Srod::Device::CarStatus status;
        PBSerializer<Srod::Device::CarStatus>::ParseFromArray(status, pInParam, inLength);
        emit mainwindow->SigCarStatus(status);
        break;
    }
    case Srod::CallBackType::CB_CAR_CTRL:
    {

        break;
    }
    case Srod::CallBackType::CB_CAR_ATTRIBUTE:
    {
        Srod::Device::CarAttributeParam Attr;
        PBSerializer<Srod::Device::CarAttributeParam>::ParseFromArray(Attr, pInParam, inLength);
        emit mainwindow->SigCarAttr(Attr);
        break;
    }
    case Srod::CallBackType::CB_PTZ_STATUS:
    {
        if(!g_WindowInitOK)
            break;
        Srod::Device::PtzStatus status;
        PBSerializer<Srod::Device::PtzStatus>::ParseFromArray(status, pInParam, inLength);
        emit mainwindow->SigPtzStatus(status);
        break;
    }
    case Srod::CallBackType::CB_PTZ_CTRL:
    {
        break;
    }
    case Srod::CallBackType::CB_PTZ_ATTRIBUTE:
    {
        Srod::Device::PtzAttributeParam status;
        PBSerializer<Srod::Device::PtzAttributeParam>::ParseFromArray(status, pInParam, inLength);
        emit mainwindow->SigPtzAttr(status);
        break;
    }
    case 1024:
    {
        int aa = 0;
        emit mainwindow->SigCarBack();
    }
    default:
        return -1;
    }
    return 0;
}

void CALLBACK CablecarCallback(int p_state, int error, void* pUser)
{
    if(pUser == nullptr)
        return;
    MainWindow* mainwindow = (MainWindow*)pUser;
    emit mainwindow->SigCablecarConnect(p_state, error);
    return;
}

void CALLBACK CarCallback(int p_state, int error, void* pUser)
{
    if(pUser == nullptr)
        return;
    MainWindow* mainwindow = (MainWindow*)pUser;
    emit mainwindow->SigCarConnect(p_state, error);
    return;
}

void CALLBACK PtzCallback(int p_state, int error, void* pUser)
{
    if(pUser == nullptr)
        return;
    MainWindow* mainwindow = (MainWindow*)pUser;
    emit mainwindow->SigPtzConnect(p_state, error);
    return;
}


MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_LoginDialog(nullptr)
    , m_UiTheme(UiTheme::ENM_THEME_LIGHT)
    , m_nMainLightGear(1)
    , m_nAssistLightGear(1)
    , m_nBackLightGear(1)
    , m_nCarGear(5)
    , m_nTurnGear(5)
    , m_nPtzGear(5)
    , m_nPitchGear(5)
    , m_nPitchAngle(0)
    , m_nRollAngle(0)
    , m_RollWidget(nullptr)
    , m_PitchWidget(nullptr)
    , m_CableCarThread(nullptr)
    , m_CarThread(nullptr)
    , m_PtzThread(nullptr)
    , m_FrontCameraThread(nullptr)
    , m_RearCameraThread(nullptr)
    , m_CableCar(nullptr)
    , m_Car(nullptr)
    , m_Ptz(nullptr)
    , m_FrontCamera(nullptr)
    , m_RearCamera(nullptr)
    , m_fDistance(0)
    , m_fDistanceClear(0)
    , m_fLastDistance(0)
    , m_fDistanceSet(0)
    , m_fSpeed(0)
    , m_DefogTimer(false)
    , m_DefogTime(DEFOG_TIME)
    , m_nAutoTakeupGear(-1)
    , m_nRecordStatus(Srod::PipeVideo::RECORD_IDLE)
    , m_SkipMainLightSync(false)
    , m_SkipAssistLightSync(false)
    , m_SkipBackLightSync(false)
    , m_SkipPtzGearSync(false)
    , m_SkipAutoTakeupSync(false)
    , m_CarAction(0)
    , m_PtzAction(0)
    , m_JoystickThread(nullptr)
    , m_Joystick(nullptr)
    , m_JoystickTimer(false)
    , m_CJoystick(nullptr)
    , m_DeviceType("Digital")
    , m_WincanVXObj(nullptr)
    , m_PtzSlider(nullptr)
    , m_FocusSkip(3)
    , m_isCalibration(false)
    , m_CurrentUnit(0)
    , m_WarningDialog(nullptr)
    , m_AllTimerCnt(0)
    , m_WincanVXTimer(false)
    , m_CarPressTopState(0)
    , m_CarPressLowState(0)
    , m_PtzPressState(0)
    , m_Translator(nullptr)
    ,m_recordwidget(nullptr)
    ,m_MediaObj(nullptr)
    ,m_angle(0)
    ,m_meter(0)
    ,m_LockTime(0)
    ,isFirst(false)
    ,m_PtzType("")
    ,m_PtzAngleV(0)
    ,m_PtzAngleH(0)
    ,m_printMeter(0)
    ,isF_CurrentVideo(true)
    ,m_RemarkWidget(nullptr)
    ,m_BtnText(nullptr)
    ,MousePressTimer(nullptr)
    ,m_CheckItemTimer(nullptr)
    ,m_CarPitchAngleState(0)
    ,m_CarRollAngleState(0)
    ,m_CableCarConnectState(false)
    ,m_CarConnectState(false)
    ,m_PtzConnectState(false)
    ,m_PtzPressure(0.0)
    ,m_CarTopPressure(0.0)
    ,m_CarDownPressure(0.0)
    ,m_CarBattery(0)
    ,m_CableCarMeterState(0)
    ,m_CheckItemDialog(nullptr)

{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    m_process = new QProcess(this);
    //this->setAttribute(Qt::WA_DeleteOnClose);
    qRegisterMetaType<CmdType>("CmdType");
    qRegisterMetaType<stCableCarCmd>("stCableCarCmd");
    qRegisterMetaType<Srod::Device::CableCarStatus>("Srod::Device::CableCarStatus");
    qRegisterMetaType<Srod::Device::CableCarAttributeParam>("Srod::Device::CableCarAttributeParam");
    qRegisterMetaType<stCarCmd>("stCarCmd");
    qRegisterMetaType<Srod::Device::CarStatus>("Srod::Device::CarStatus");
    qRegisterMetaType<Srod::Device::CarAttributeParam>("Srod::Device::CarAttributeParam");
    qRegisterMetaType<stPtzCmd>("stPtzCmd");
    qRegisterMetaType<Srod::Device::PtzStatus>("Srod::Device::PtzStatus");
    qRegisterMetaType<Srod::Device::PtzAttributeParam>("Srod::Device::PtzAttributeParam");

    qRegisterMetaType<Srod::Device::CalibratingParam>("Srod::Device::CalibratingParam");
    qRegisterMetaType<Srod::Device::JoystickStatus>("Srod::Device::JoystickStatus");


    SetThreadExecutionState(ES_CONTINUOUS | ES_SYSTEM_REQUIRED | ES_DISPLAY_REQUIRED);

    memset(m_CableCarVal, 0, 64);
    memset(m_CarVal, 0, 64);
    memset(m_PtzVal, 0, 64);
    m_MeterCalibCnt = 5;
    m_PtzCalibCnt = 5;
    m_CarPressureCalibCnt = 5;
    m_CarPressureDCalibCnt = 5;
    m_CarAngleHCalibCnt = 5;
    m_CarAngleVCalibCnt = 5;
    m_CarHeightCalibCnt = 5;
    InitPipeVideo();
    char strCfg[PVCONFIG_MAXLENGTH] = { 0 };
    int len = PVCONFIG_MAXLENGTH;
    //加载系统配置
    SROD_PV_LoadConfig(strCfg, &len);
    PBSerializer<Srod::PipeVideo::PVConfig>::ParseFromArray(m_SystemCfg, strCfg, len);

    m_PtzType = QString::fromStdString(m_SystemCfg.ptz_type());


    ui->video1->resize(1548,870);
    m_width = 1920;
    m_height = 1080;
    ui->video1->move(186,58);
//    m_width = 1600;
//    m_height = 1200;
//    ui->video1->resize(1160,870);
//    ui->video1->move(380,58);
    QString themePath;
    switch(m_SystemCfg.theme())
    {
    case Srod::PipeVideo::THEME_LIGHT:
        themePath = "./themelight.rcc";
        break;
    case Srod::PipeVideo::THEME_DARK:
        themePath = "./themedark.rcc";
        break;
    default:
        themePath = "./themelight.rcc";
        break;
    }

    QResource::unregisterResource("./themelight.rcc");
    QResource::unregisterResource("./themedark.rcc");
    QResource::registerResource(themePath);
    LoadStyleSheet(this, ":/uistyle/homepage/homepage.qss");

    m_Translator = new QTranslator(this);
    if(m_SystemCfg.language() == "en")
    {
        m_Translator->load("./language/PipeVideoUI_en.qm");
        ui->VideoLabel->setStyleSheet("border-image: url(:/ImageResources/homepage/home-video-bg-en.png);");
    }
    else
        m_Translator->load("./language/PipeVideoUI_zh_CN.qm");
    qApp->installTranslator(m_Translator);
    ui->retranslateUi(this);
    Login(&m_SystemCfg);


    m_DeviceType = m_SystemCfg.device_type().c_str();
    GetCurrentUnit(m_SystemCfg.meter_unit(), m_SystemCfg.speed_unit());

    m_SettingObj = new SettingDialog(m_SystemCfg);
    //保存当前字幕并设置
    m_SettingObj->SaveOSDConfig();
    connect(m_SettingObj, &SettingDialog::SigCalibrationCtrl, this, &MainWindow::SlotCalibrationCtrl);
    connect(m_SettingObj, &SettingDialog::SigStartCalibration, this, &MainWindow::SlotStartCalibration);
    connect(m_SettingObj, &SettingDialog::SigSaveCalibration, this, &MainWindow::SlotSaveCalibration);
    connect(m_SettingObj, &SettingDialog::SigJoystick, this, &MainWindow::SlotJoystick);
    connect(m_SettingObj, &SettingDialog::SigLanguageChange, this, &MainWindow::SlotLanguageChange);
    connect(m_SettingObj, &SettingDialog::SigThemeChange, this, &MainWindow::SlotThemeChange);
    //新增
    // connect(m_SettingObj, &SettingDialog::SignalsLockOn, this, &MainWindow::SlotLockOn);
    connect(m_SettingObj,SIGNAL(SigSaveCode(QString,QString)),this,SLOT(SlotSaveCode(QString,QString)));

    connect(m_SettingObj,SIGNAL(SigSaveCali(int)),this,SLOT(GetCarCalibOld(int)));
    connect(m_SettingObj, &SettingDialog::SigDisconnectJoy,this,&MainWindow::SlotDisConnectJoy);
    connect(m_SettingObj, &SettingDialog::SigUpdateHandle,this,&MainWindow::SlotUpdateHandle);
    connect(m_SettingObj, &SettingDialog::SigCmd,this,&MainWindow::SlotEleCmd);
    connect(m_SettingObj, &SettingDialog::SigQueryCmd,this,&MainWindow::SlotQueryCmd);

    //  connect(m_SettingObj,SIGNAL(SigDisconnectJoy(bool)),this,SLOT(SlotDisconnectJoy(bool)));

    //connect(m_SettingObj, &SettingDialog::SigJoystickCmd, this, &MainWindow::SlotJoystickCmd);
    InitUI();
    m_AllTimer.setInterval(500);
    connect(&m_AllTimer, &QTimer::timeout, this, &MainWindow::SlotAllTimer);
    m_AllTimer.start();

    m_DeviceTimer = false;
    InitDevice();
    InitLiveVideo();
    m_LoginDialog->ClearLogin();
    delete m_LoginDialog;
    m_LoginDialog = nullptr;
    //   timer->start();
    //解锁收线车
    //    srand((unsigned)time(NULL)); //用于保证是随机数。
    //    int number =  rand()%255; //用rand产生随机数并设定范围}
    //    QString hex1=QString::number(number,16);
    //    QString sa = QString("0x%1").arg(hex1);
    // uint8_t aaaa = hex1.toLocal8Bit();
    // uint8_t rnd1 = hex1.to;
    //  QString qnum= QString::number(number,16).right(4);//裁剪字符串前面多余的f

    // uint8_t rnd1 = qnum.toUpper().toStdString().;
    //    srand((unsigned)time(NULL)); //用于保证是随机数。
    //    int number1 =  rand()%255; //用rand产生随机数并设定范围
    //    int number2 =  rand()%255;
    ////在这里计算随机数
    //   uint8_t dd = char(number1);
    //线车，小车永久上锁
    uint8_t RND1 = 0x01;
    uint8_t RND2 = 0x02;
    uint8_t num1 =(char)0x05;
    uint8_t num2 =(char)0x0A;   //先默认255分钟后锁机
    uint8_t final1 = ((num1 + RND1) & 0xFF) ^ RND2;
    uint8_t final2 = ((num2 + RND1) & 0xFF) ^ RND2;
    //    uint8_t num1 =(char)0x50;
    //    uint8_t num2 =(char)0xA0;   //先默认255分钟后锁机
    //    uint8_t final1 = ((num1 + RND1) & 0xFF) ^ RND2;
    //    uint8_t final2 = ((num2 + RND1) & 0xFF) ^ RND2;
    m_CableCarVal[0] = RND1;
    m_CableCarVal[1] = RND2;
    m_CableCarVal[2] = final1;
    m_CableCarVal[3] = final2;

    //    uint8_t num3 =(char)0x50;
    //    uint8_t num4 =(char)0xA0;   //先默认255分钟后锁机
    //    uint8_t final3 = ((num3 + RND1) & 0xFF) ^ RND2;
    //    uint8_t final4 = ((num4 + RND1) & 0xFF) ^ RND2;
    m_CarVal[0] = RND1;
    m_CarVal[1] = RND2;
    m_CarVal[2] = final1;
    m_CarVal[3] = final2;
    BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_LOCK_ON, 4);
    BuildCarCtrl(Srod::Device::CAR_CTRL_LOCK_ON, 4);

    m_ret =  VerifyTime(&m_SystemCfg);
    m_VerityTimer.setInterval(1000);
    connect(&m_VerityTimer, &QTimer::timeout, this, &MainWindow::SlotVerityTimer);
    m_VerityTimer.start();

    if(m_SystemCfg.device_model() == "SD100A")
    {
        ui->MainLightGearLabel->setText(QString::number(m_nMainLightGear));
        m_PtzVal[0] = (char)m_nMainLightGear;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_MAIN_LAMP, 1);
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_SUB_LAMP, 1);
    }
    //   if(m_SystemCfg.device_type() == "Analog")
    //  {
    ui->AssistLightSlider->setValue(0);
    //  }
    // StartHandle();
    // SigPauseRear(true);

    m_CheckItemDialog = new CheckItemDialog(this);
    connect(this,&MainWindow::SigUpdateCheckItem,m_CheckItemDialog,&CheckItemDialog::SlotUpdateCheckItem);
    connect(m_CheckItemDialog,&CheckItemDialog::SigUpdateMainPic,this,&MainWindow::SlotUpdateMainPic);
}


MainWindow::~MainWindow()
{
    UninitUI();
    if (m_SettingObj != nullptr)
    {
        m_SettingObj->CloseDialog();
        delete m_SettingObj;
        m_SettingObj = nullptr;
    }
    if(m_MediaObj != nullptr)
    {
        delete m_MediaObj;
        m_MediaObj = nullptr;
    }
    if(m_ret != 2)
    {
        //退出
        char strCfg[PVCONFIG_MAXLENGTH] = { 0 };
        int len = PVCONFIG_MAXLENGTH;

        //获取系统时间
        QDateTime time =QDateTime::currentDateTime();
        QString timeT = QString::number(time.toTime_t());   //将当前时间转为时间戳
        m_SystemCfg.set_system_time(timeT.toStdString());
        PBSerializer<Srod::PipeVideo::PVConfig>::SerializeToArray(m_SystemCfg, strCfg, &len);
        SROD_PV_SaveConfig(strCfg, len);
    }
    delete ui;
}

//bool MainWindow::eventFilter(QObject* object, QEvent* event)
//{
//        switch(event->type())
//        {
//            case QEvent::HoverEnter:
//            {
//                break;
//            }
//            case QEvent::HoverLeave:
//            {
//                break;
//            }
//        }
//    return QWidget::eventFilter(object, event);
//}
int MainWindow::VerifyTime(Srod::PipeVideo::PVConfig *p_cfg)
{
    char strCfg[PVCONFIG_MAXLENGTH] = { 0 };
    int len = PVCONFIG_MAXLENGTH;
    //获取系统时间
    QDateTime time =QDateTime::currentDateTime();
    QString timeT = QString::number(time.toTime_t());   //将当前时间转为时间戳
    //判断本次登录是否在上次登录时间之后
    QString beforetime(p_cfg->system_time().c_str());
    WarningDialog log;
    // m_WarningDialog = new WarningDialog(this);
    if(timeT.toInt() < beforetime.toInt())
    {
        log.SetTitle(tr("提示"));
        log.SetBody(tr("请联网校正系统时间"));
        int rec = log.exec();
        if(rec == QDialog::Accepted || rec == QDialog::Rejected)
        {
            log.close();
            return 2;
        }
    }
    //时间戳转化为时间
    QDateTime nowTime = QDateTime::fromTime_t(timeT.toLongLong());
    QString lastend = "";
    //配置文件的时间
    QString end(p_cfg->end_time().c_str());
    //c盘下的时间
    QString path = "c:\\Program Files (x86)\\Srod\\code.txt";

    bool exist = QFile::exists(path);
    if(exist)
    {
        QString line = "";
        QFile file(path);
        file.open(QIODevice::ReadWrite);

        //使用QTextStream一行一行读取文件
        QTextStream in(&file);
        while (!in.atEnd())
        {
            line  = in.readLine();      //整行读取
        }
        file.close();
        //判断两个时间戳是否相等
        if(line == end)
        {
            lastend = end;
        }
        else if(line.size() == 10)
        {
            lastend = line;
        }
        else
        {
            lastend = end;
        }
    }
    else
    {
        lastend = end;
    }
    if(end == "")
        lastend = end;

    QDateTime endTime = QDateTime::fromTime_t(lastend.toLongLong());
    int days = nowTime.daysTo(endTime);
    if(days <= 7 && days >0)
    {
        log.SetTitle(tr("提示"));
        log.SetBody(QString(tr("当前设备有效期剩余%1天，请及时联系销售人员续费").arg(days)));
        log.exec();
    }
    p_cfg->set_system_time(timeT.toStdString());
    p_cfg->set_end_time(lastend.toStdString());
    PBSerializer<Srod::PipeVideo::PVConfig>::SerializeToArray(m_SystemCfg, strCfg, &len);
    SROD_PV_SaveConfig(strCfg, len);
    return 0;
}

void MainWindow::Login(Srod::PipeVideo::PVConfig* p_cfg)
{
    m_LoginDialog = new LoginDialog(p_cfg);
    int nRet = m_LoginDialog->exec();
    if (nRet == QDialog::Rejected)
    {
        delete m_LoginDialog;
        m_LoginDialog = nullptr;
        exit(0);
    }
}

void MainWindow::InitUI()
{
    ui->PtzUpBtn->setMask(QPixmap(":/ImageResources/homepage/home-footleft-yuanicon1-1.1.png").mask());
    ui->PtzDownBtn->setMask(QPixmap(":/ImageResources/homepage/home-footleft-yuanicon2-1.1.png").mask());
    ui->PtzLeftBtn->setMask(QPixmap(":/ImageResources/homepage/home-footleft-yuanicon4-1.1.png").mask());
    ui->PtzRightBtn->setMask(QPixmap(":/ImageResources/homepage/home-footleft-yuanicon3-1.1.png").mask());
    ui->ZoomSubBtn->setMask(QPixmap(":/ImageResources/homepage/home-footleft-yuanicon5-1.1.png").mask());
    ui->ZoomPlusBtn->setMask(QPixmap(":/ImageResources/homepage/home-footleft-yuanicon6-1.1.png").mask());
    ui->CarForwardBtn->setMask(QPixmap(":/ImageResources/homepage/home-footright-up1.1.png").mask());
    ui->CarBackBtn->setMask(QPixmap(":/ImageResources/homepage/home-footright-down1.1.png").mask());
    ui->CarLeftBtn->setMask(QPixmap(":/ImageResources/homepage/home-footright-left1.1.png").mask());
    ui->CarRightBtn->setMask(QPixmap(":/ImageResources/homepage/home-footright-right1.1.png").mask());
    ui->CarStopBtn->setMask(QPixmap(":/ImageResources/homepage/home-footright-stop1.1.png").mask());
    ui->PtzResetBtn->setMask(QPixmap(":/ImageResources/homepage/home-footleft-yuanicon0-1.1.png").mask());

    m_RollWidget = new PainterWidget(PainterType::PAINTER_TYPE_ROLL, ui->RightWidget);
    m_RollWidget->setGeometry(55, 170, 80, 80);
    m_PitchWidget = new PainterWidget(PainterType::PAINTER_TYPE_PITCH, ui->RightWidget);
    m_PitchWidget->setGeometry(55, 300, 80, 80);

    ui->FocusWidget->setVisible(false);
    ui->DefogWidget->setVisible(false);
    //ui->TakeupWidget->setVisible(false);
    ui->TakeupAutoWidget->setVisible(false);
    //  ui->RecordBtn->setEnabled(false);
    m_WarningDialog = new WarningDialog(this);
    m_recordwidget = new recordwidget(this);
    LoadStyleSheet(m_recordwidget, ":/uistyle/homepage/recordwidget.qss");
    m_recordwidget->hide();

    ui->lineEdit->hide();
    //新增备注对话框儿
    m_RemarkWidget = new RemarkWidget();
    connect(m_RemarkWidget,&RemarkWidget::UpdateRemark,m_SettingObj, &SettingDialog::SlotUpdateRemark);
    m_RemarkWidget->hide();
    //初始化新增备注按钮
    m_BtnText = new QPushButton();
    m_BtnText->setWindowFlags(Qt::FramelessWindowHint | Qt::Tool);;
    m_BtnText->setAttribute(Qt::WA_TranslucentBackground);
//    // 确保SDL渲染在底层，QT窗口在上层
    m_BtnText->setAttribute(Qt::WA_AlwaysStackOnTop); // 对于透明QT窗口
    m_BtnText->setStyleSheet("QPushButton{border-image: url(:/ImageResources/homepage/intxt.png);};QPushButton::pressed{border-image: url(:/ImageResources/homepage/intxt_d.png);};background:transparent;");
    m_BtnText->resize(64,64);
    m_BtnText->move(200,200);
    connect(m_BtnText,&QPushButton::clicked,this,&MainWindow::on_m_BtnText_clicked);

    bool bWincanVX = false;
    if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
    {
        m_PtzSlider = ui->PtzGearSlider;
        ui->PitchGearSlider->setVisible(false);
        ui->PitchGearIconLabel->setVisible(false);
        ui->TakeupAutoBtn->setEnabled(false);
        ui->TakeupSlider->setVisible(false);
        ui->TakeupGearAdd->setVisible(false);
        ui->TakeupGearSub->setVisible(false);
        ui->AngleLabel->setVisible(false);
        ui->MoveLabel->setVisible(false);
        bWincanVX = true;
        ui->MainLightSlider->setValue(45);

    }
    else
    {
        m_PtzSlider = ui->PitchGearSlider;
        ui->PtzGearSlider->setVisible(false);
        ui->PtzGearIconLabel->setVisible(false);
    }
    ui->WincanBtn->setVisible(bWincanVX);

    ui->TakeupAutoGearAdd->setAutoRepeat(true);
    ui->TakeupAutoGearAdd->setAutoRepeatDelay(800);
    ui->TakeupAutoGearAdd->setAutoRepeatInterval(80);
    ui->TakeupAutoGearSub->setAutoRepeat(true);
    ui->TakeupAutoGearSub->setAutoRepeatDelay(800);
    ui->TakeupAutoGearSub->setAutoRepeatInterval(80);
    ui->TakeupSlider->setValue(50);
    ui->MoveLabel->clear();

    QDoubleValidator *floatVal = new QDoubleValidator(0, 999, 2, this);
    floatVal->setNotation(QDoubleValidator::StandardNotation);
    ui->DistanceLEdit->setValidator(floatVal);
    ui->DistanceLEdit->setMaxLength(6);
    ui->SetDistanceWidget->setVisible(false);
    //屏蔽
    if(m_PtzType == "SD1050F")
    {
        ui->LiftUpBtn->hide();
        ui->LiftDownBtn->hide();
        ui->AssistLightText->hide();
        ui->AssistLightAddBtn->hide();
        ui->AssistLightSlider->hide();
        ui->AssistLightSubBtn->hide();
        ui->AssistLightGearLabel->hide();
        ui->AssistLightIconLabel->hide();

        ui->BackLightText->hide();
        ui->BackLightAddBtn->hide();
        ui->BackLightSlider->hide();
        ui->BackLightGearLabel->hide();
        ui->BackLightIconLabel->hide();
        ui->BackLightSubBtn->hide();
        ui->ZoomSubBtn->setEnabled(false);
        ui->ZoomPlusBtn->setEnabled(false);
        ui->LaserBtn->setEnabled(false);
        ui->DefogBtn->setEnabled(false);
        ui->CameraSwitchBtn->setEnabled(false);
    }
    if(m_SystemCfg.device_model() == "SD100A")
    {
        ui->Turn90Btn->setEnabled(false);
        ui->Turn360Btn->setEnabled(false);
        ui->BackLightText->hide();
        ui->BackLightAddBtn->hide();
        ui->BackLightSlider->hide();
        ui->BackLightGearLabel->hide();
        ui->BackLightIconLabel->hide();
        ui->BackLightSubBtn->hide();
        ui->LiftUpBtn->hide();
        ui->LiftDownBtn->hide();
        ui->AssistLightText->hide();
        ui->AssistLightAddBtn->hide();
        ui->AssistLightSlider->hide();
        ui->AssistLightSubBtn->hide();
        ui->AssistLightGearLabel->hide();
        ui->AssistLightIconLabel->hide();
        ui->ZoomSubBtn->setEnabled(false);
        ui->ZoomPlusBtn->setEnabled(false);
        ui->CameraSwitchBtn->setEnabled(false);
        ui->LaserBtn->setEnabled(false);
        ui->DefogBtn->setEnabled(false);
        ui->FocusAutoBtn->setEnabled(false);
        ui->FocusAutoBtn->setCheckable(false);
        ui->PtzGearAddBtn->setEnabled(false);
        ui->PtzGearSubBtn->setEnabled(false);
        ui->PtzAngleIcon->hide();
        ui->PtzRollAngleText->hide();
        ui->PtzRollAngleValue->hide();
        ui->PtzPitchAngleText->hide();
        ui->PtzPitchAngleValue->hide();
        ui->PitchGearSlider->setEnabled(false);
    }
    if(m_SystemCfg.device_model() == "SD100B")
    {
        ui->BackLightText->hide();
        ui->BackLightAddBtn->hide();
        ui->BackLightSlider->hide();
        ui->BackLightGearLabel->hide();
        ui->BackLightIconLabel->hide();
        ui->BackLightSubBtn->hide();
        ui->LiftUpBtn->hide();
        ui->LiftDownBtn->hide();
        ui->AssistLightText->hide();
        ui->AssistLightAddBtn->hide();
        ui->AssistLightSlider->hide();
        ui->AssistLightSubBtn->hide();
        ui->AssistLightGearLabel->hide();
        ui->AssistLightIconLabel->hide();
        ui->ZoomSubBtn->setEnabled(false);
        ui->ZoomPlusBtn->setEnabled(false);
        ui->CameraSwitchBtn->setEnabled(false);
        //搭配400米收线车不能使用自动收线功能
        //        ui->TakeupAutoBtn->setEnabled(false);
        //        ui->LaserBtn->setEnabled(false);
        //        ui->DefogBtn->setEnabled(false);
        //        ui->PowerBtn->setEnabled(false);
    }
    if(m_SystemCfg.device_model() == "S300E")
    {
        ui->BackLightAddBtn->setEnabled(false);
        ui->BackLightSubBtn->setEnabled(false);
    }
}

void MainWindow::UninitUI()
{
    if (m_RollWidget != nullptr)
    {
        m_RollWidget->close();
        delete m_RollWidget;
        m_RollWidget = nullptr;
    }
    if (m_PitchWidget != nullptr)
    {
        m_PitchWidget->close();
        delete m_PitchWidget;
        m_PitchWidget = nullptr;
    }
}

void MainWindow::SetGear(QList<QLabel*>* p_List, int n)
{
    for (int i = 0; i < p_List->count(); i++)
    {
        if (i < n)
            p_List->at(i)->setStyleSheet(LABEL_GEAR_FOCUS);
        else
            p_List->at(i)->setStyleSheet(LABEL_GEAR_UNFOCUSED);
    }
    ui->MainLightGearLabel->setText(QString::number(n));
    m_nMainLightGear = n;
}

void MainWindow::SetGear(QWidget* p_Widget, int p_nGear)
{
    QObjectList objList = p_Widget->children();
    int i = 0;
    foreach (QObject* temp, objList)
    {
        if (!QString("QLabel").contains(temp->metaObject()->className()))
            continue;
        if (i < p_nGear)
            qobject_cast<QLabel*>(temp)->setStyleSheet(LABEL_GEAR_FOCUS);
        else
            qobject_cast<QLabel*>(temp)->setStyleSheet(LABEL_GEAR_UNFOCUSED);
        i++;
    }
}

void MainWindow::InitPipeVideo()
{
    SROD_PV_Init();
    SROD_PV_StartService(PipeVideoCallback, this);
}

void MainWindow::UninitPipeVideo()
{
    SROD_PV_StopService();
    SROD_PV_UnInit();
}

void MainWindow::InitDevice()
{
    connect(this, &MainWindow::SigCableCarState, this, &MainWindow::CableCarState, Qt::QueuedConnection);
    connect(this, &MainWindow::SigCableCarAttr, this, &MainWindow::CableCarAttr, Qt::QueuedConnection);
    connect(this, &MainWindow::SigCarStatus, this, &MainWindow::CarStatus, Qt::QueuedConnection);
    connect(this, &MainWindow::SigCarAttr, this, &MainWindow::CarAttr, Qt::QueuedConnection);
    connect(this, &MainWindow::SigPtzStatus, this, &MainWindow::PtzStatus, Qt::QueuedConnection);
    connect(this, &MainWindow::SigPtzAttr, this, &MainWindow::PtzAttr, Qt::QueuedConnection);
    connect(this, &MainWindow::SigCablecarConnect, this, &MainWindow::CablecarConnect, Qt::QueuedConnection);
    connect(this, &MainWindow::SigCarConnect, this, &MainWindow::CarConnect, Qt::QueuedConnection);
    connect(this, &MainWindow::SigPtzConnect, this, &MainWindow::PtzConnect, Qt::QueuedConnection);
    connect(this, &MainWindow::SigCarBack,this,&MainWindow::SlotCarBack,Qt::QueuedConnection);
    m_CableCarThread = new QThread(this);
    m_CarThread = new QThread(this);
    m_PtzThread = new QThread(this);
    m_JoystickThread = new QThread(this);
    m_CableCar = new CableCarThread;
    m_Car = new CarThread;
    m_Ptz = new PtzThread;
    m_Joystick = new Joystick((Srod::Device::JOYSTICK_TYPE)m_SystemCfg.joystick_type());
    m_CableCar->moveToThread(m_CableCarThread);
    m_Car->moveToThread(m_CarThread);
    m_Ptz->moveToThread(m_PtzThread);
    m_Joystick->moveToThread(m_JoystickThread);
    connect(this, &MainWindow::SigCableCarCmd, m_CableCar, &CableCarThread::SlotCableCarCmd);
    connect(m_CableCarThread, &QThread::finished, m_CableCar, &CableCarThread::deleteLater);
    connect(m_CableCarThread, &QThread::finished, m_CableCarThread, &QThread::deleteLater);

    connect(this, &MainWindow::SigCarCmd, m_Car, &CarThread::SlotCarCmd);
    connect(m_CarThread, &QThread::finished, m_Car, &CarThread::deleteLater);
    connect(m_CarThread, &QThread::finished, m_CarThread, &QThread::deleteLater);

    connect(this, &MainWindow::SigPtzCmd, m_Ptz, &PtzThread::SlotPtzCmd);
    //增加usb设备
    connect(this, &MainWindow::SigUsbPtzCmd, m_Ptz, &PtzThread::SlotUsbPtzCmd,Qt::QueuedConnection);
    connect(m_PtzThread, &QThread::finished, m_Ptz, &PtzThread::deleteLater);
    connect(m_PtzThread, &QThread::finished, m_PtzThread, &QThread::deleteLater);


    connect(this, &MainWindow::SigInitJoystick, m_Joystick, &Joystick::SlotInitJoystick);
    connect(this, &MainWindow::SigUninitJoystick, m_Joystick, &Joystick::SlotUninitJoystick);
    connect(this, &MainWindow::SigStartJoystick, m_Joystick, &Joystick::SlotStartJoystick);
    connect(this, &MainWindow::SigStopJoystick, m_Joystick, &Joystick::SlotStopJoystick);
    connect(this, &MainWindow::SigJoystickStatus, m_Joystick, &Joystick::SlotJoystickStatus);
    connect(this, &MainWindow::SigtJoystickChannel, m_Joystick, &Joystick::SlotJoystickChannel);
    connect(m_Joystick, &Joystick::SigJoystickCmd, this, &MainWindow::SlotJoystickCmd);
    connect(m_Joystick, &Joystick::SigInitJoystickRet, this, &MainWindow::SlotJoystickInit);
    connect(m_Joystick, &Joystick::SigChangeJoystickRet, this, &MainWindow::SlotChangeJoystickRet);
    connect(m_JoystickThread, &QThread::finished, m_Joystick, &Joystick::deleteLater);
    connect(m_JoystickThread, &QThread::finished, m_JoystickThread, &QThread::deleteLater);

    if(m_SettingObj->CheckCom(m_SystemCfg.joystick_com().c_str(), m_SystemCfg.joystick_baudrate()) && m_SystemCfg.joystick_type() == 3)
    {
        m_Joystick->SetSerial(m_SystemCfg.joystick_com().c_str(), m_SystemCfg.joystick_baudrate());
        m_JoystickThread->start();
        emit SigInitJoystick();
    }
    m_nCarGear = 5;
    m_nTurnGear = 4;
    ui->BackLightSlider->setValue(0);
    m_DeviceRet = SROD_PV_OpenDevice();

    if (m_DeviceRet != Srod::Error::SROD_ERR_SUCCESS)
    {
        m_DeviceTimer = true;
        // return;
    }
//    //定制版本50头也有辅光
//    //需要删掉的，针对定制
//       if(m_PtzType == "SD1050F")
//       {
//           //查询辅光灯
//           stCarCmd cmd;
//           cmd.p_CmdType = CmdType::ENM_CMDTYPE_QUERY;
//           cmd.p_CarAttr = Srod::Device::CAR_ATTR_ASSIST_LIGHT;
//           emit SigCarCmd(cmd, nullptr, 0);
//       }
//      else
//   // 两者都有
//       {
//           //查询聚焦状态
//           long sdf = srod_init_sdk();
//           std::string cmd =  srod_usb_getfocustype (sdf);
//           emit SigUsbPtzCmd(0,cmd,18);

//     }
    ui->WarningText1->clear();
    ui->WarningText2->clear();
    ui->WarningText3->clear();
    SROD_PV_SetDeviceCallback(0, CablecarCallback, this);
    SROD_PV_SetDeviceCallback(1, CarCallback, this);
    SROD_PV_SetDeviceCallback(2, PtzCallback, this);
    SROD_PV_GetDeviceAttribute(0);
    m_CableCarThread->start();
    m_CarThread->start();
    m_PtzThread->start();
    ui->TakeupBtn->setChecked(true);
    on_TakeupBtn_clicked(true);
    ui->CarSwitch->setChecked(true);
    on_CarSwitch_clicked(true);
    ui->RollSwitch->setChecked(true);
    on_RollSwitch_clicked(true);
    GetDeviceVer();
    //usb摄像头自动聚焦
   if(m_PtzType == "SD1050F")
   {
       UsbCtrlType type;
       type = ctrl_switchfocus;
       //1.先初始化sdk
       m_sdf = srod_init_sdk();
       //2.初始化网络
       int ret = srod_connection_open(m_sdf,"192.168.16.251",9999);
       if(ret == 0)
       {
         ret = srod_usb_ctrlnew(m_sdf,1,type);
       }
        ui->FocusAutoBtn->setChecked(true);
   }

    if(m_DeviceType == "Analog"|| m_DeviceType == "Analog_Old")
    {
        ui->FocusAutoBtn->setChecked(true);
        on_FocusAutoBtn_clicked(true);
    }
}

void MainWindow::UninitDevice()
{
    disconnect(this, &MainWindow::SigCableCarState, this, &MainWindow::CableCarState);
    disconnect(this, &MainWindow::SigCableCarAttr, this, &MainWindow::CableCarAttr);
    disconnect(this, &MainWindow::SigCarStatus, this, &MainWindow::CarStatus);
    disconnect(this, &MainWindow::SigCarAttr, this, &MainWindow::CarAttr);
    disconnect(this, &MainWindow::SigPtzStatus, this, &MainWindow::PtzStatus);
    disconnect(this, &MainWindow::SigPtzAttr, this, &MainWindow::PtzAttr);
    disconnect(this, &MainWindow::SigCablecarConnect, this, &MainWindow::CablecarConnect);
    disconnect(this, &MainWindow::SigCarConnect, this, &MainWindow::CarConnect);
    disconnect(this, &MainWindow::SigPtzConnect, this, &MainWindow::PtzConnect);
    disconnect(this, &MainWindow::SigCableCarCmd, m_CableCar, &CableCarThread::SlotCableCarCmd);
//    disconnect(m_CableCarThread, &QThread::finished, m_CableCar, &CableCarThread::deleteLater);
//    disconnect(this, &MainWindow::SigCarCmd, m_Car, &CarThread::SlotCarCmd);
//    disconnect(m_CarThread, &QThread::finished, m_Car, &CarThread::deleteLater);
//    disconnect(this, &MainWindow::SigPtzCmd, m_Ptz, &PtzThread::SlotPtzCmd);
//    disconnect(m_PtzThread, &QThread::finished, m_Ptz, &PtzThread::deleteLater);
    SROD_PV_CloseDevice();
    if(m_PtzType == "SD1050F")
    {
        srod_connection_close(m_sdf);
        srod_uninit_sdk(m_sdf);
    }

    if (m_CableCarThread != nullptr)
    {
        m_CableCarThread->quit();
        m_CableCarThread->wait();
    }
    if (m_CarThread != nullptr)
    {
        m_CarThread->quit();
        m_CarThread->wait();
    }
    if (m_PtzThread != nullptr)
    {
        m_PtzThread->quit();
        m_PtzThread->wait();
    }

    m_JoystickTimer = false;
    
    disconnect(this, &MainWindow::SigInitJoystick, m_Joystick, &Joystick::SlotInitJoystick);
    disconnect(this, &MainWindow::SigUninitJoystick, m_Joystick, &Joystick::SlotUninitJoystick);
    disconnect(this, &MainWindow::SigStartJoystick, m_Joystick, &Joystick::SlotStartJoystick);
    disconnect(this, &MainWindow::SigStopJoystick, m_Joystick, &Joystick::SlotStopJoystick);
    disconnect(m_Joystick, &Joystick::SigJoystickCmd, this, &MainWindow::SlotJoystickCmd);
    disconnect(m_Joystick, &Joystick::SigInitJoystickRet, this, &MainWindow::SlotJoystickInit);
    disconnect(m_Joystick, &Joystick::SigChangeJoystickRet, this, &MainWindow::SlotChangeJoystickRet);
    if(m_Joystick != nullptr)
    {
        m_Joystick->SlotUninitJoystick();
    }
    if (m_JoystickThread != nullptr)
    {
        m_JoystickThread->quit();
        m_JoystickThread->wait();
    }
}

void MainWindow::InitLiveVideo()
{
    m_FrontCameraThread = new QThread;
    m_FrontCamera = new CameraThread(FRONT_CAMERA, (long long)ui->video1->winId(),
                                     m_SystemCfg.front_camera_ip(),
                                     m_SystemCfg.front_camera_username(),
                                     m_SystemCfg.front_camera_password(), m_SettingObj);

    m_FrontCamera->SetDeviceType(m_DeviceType);
    m_FrontCamera->moveToThread(m_FrontCameraThread);
    connect(this, &MainWindow::SigInitLive, m_FrontCamera, &CameraThread::SlotInitVideo);
    connect(this, &MainWindow::SigStopFrontLive, m_FrontCamera, &CameraThread::SlotStopVideo);
    connect(this, &MainWindow::SigSnapshotF, m_FrontCamera, &CameraThread::SlotSnapshot);
    connect(this, &MainWindow::SigStartRecord, m_FrontCamera, &CameraThread::SlotStartRecord);
    connect(this, &MainWindow::SigPauseRecord, m_FrontCamera, &CameraThread::SlotPauseRecord);
    connect(this, &MainWindow::SigStopRecord, m_FrontCamera, &CameraThread::SlotStopRecord);
    connect(this, &MainWindow::SigRun, m_FrontCamera, &CameraThread::SlotRun);

    connect(m_SettingObj, &SettingDialog::SigUpdateOSD, m_FrontCamera, &CameraThread::SlotUpdateOSD);
    connect(m_FrontCamera, &CameraThread::SigRecordStatus, this, &MainWindow::SlotRecordStatus);
    connect(m_FrontCamera, &CameraThread::SigSnapshotStatus, this, &MainWindow::SlotSnapshotStatus);
    connect(m_FrontCamera, &CameraThread::SigToPlayer, this, &MainWindow::SlotGetPlayer);
    connect(this, &MainWindow::SigDistanceData, m_FrontCamera, &CameraThread::SlotDistanceData);
    connect(this, &MainWindow::SigPoduData, m_FrontCamera, &CameraThread::SlotPoduData);
    connect(this, &MainWindow::SigZoomData, m_FrontCamera, &CameraThread::SlotZoomData);
    connect(this, &MainWindow::SigSlopeData, m_FrontCamera, &CameraThread::SlotSlopeData);
    connect(m_FrontCamera, &CameraThread::SigVideoOpenOK, this, &MainWindow::SlotCameraStatus);
    connect(m_FrontCameraThread, &QThread::finished, m_FrontCamera, &QObject::deleteLater);

    ui->video1->setVisible(true);
    ui->video2->setVisible(false);
    m_FrontCameraThread->start();
    if(m_PtzType == "SD1090F")
    {
        //1050机头屏蔽后视
        if(m_DeviceType == "Digital")
        {
            m_RearCameraThread = new QThread;
            m_RearCamera = new CameraThread(REAR_CAMERA, (long long)ui->video2->winId(),
                                            m_SystemCfg.back_camera_ip(),
                                            m_SystemCfg.back_camera_username(),
                                            m_SystemCfg.back_camera_password(), m_SettingObj);
            m_RearCamera->SetDeviceType(m_DeviceType);
            m_RearCamera->moveToThread(m_RearCameraThread);
            connect(this, &MainWindow::SigInitLive, m_RearCamera, &CameraThread::SlotInitVideo);
            connect(this, &MainWindow::SigPauseRear, m_RearCamera, &CameraThread::SlotPauseRear,Qt::DirectConnection);
            connect(this, &MainWindow::SigStopRearLive, m_RearCamera, &CameraThread::SlotStopVideo);
            connect(this, &MainWindow::SigSnapshotR, m_RearCamera, &CameraThread::SlotSnapshot);
            //  connect(this, &MainWindow::SigStartRecordR, m_RearCamera, &CameraThread::SlotStartRecord);
            // connect(this, &MainWindow::SigPauseRecordR, m_RearCamera, &CameraThread::SlotPauseRecord);
            //  connect(this, &MainWindow::SigStopRecordR, m_RearCamera, &CameraThread::SlotStopRecord);
            connect(m_RearCamera, &CameraThread::SigRecordStatus, this, &MainWindow::SlotRecordStatus);
            connect(m_RearCamera, &CameraThread::SigSnapshotStatus, this, &MainWindow::SlotSnapshotStatus);
            connect(m_RearCamera, &CameraThread::SigVideoOpenOK, this, &MainWindow::SlotCameraStatus);
            connect(m_RearCameraThread, &QThread::finished, m_RearCamera, &QObject::deleteLater);
            m_RearCameraThread->start();
        }
    }
    emit SigInitLive();
}

void MainWindow::UninitLiveVideo()
{
    disconnect(this, &MainWindow::SigSnapshotF, m_FrontCamera, &CameraThread::SlotSnapshot);

    disconnect(this, &MainWindow::SigStartRecord, m_FrontCamera, &CameraThread::SlotStartRecord);
    disconnect(this, &MainWindow::SigPauseRecord, m_FrontCamera, &CameraThread::SlotPauseRecord);
    disconnect(this, &MainWindow::SigStopRecord, m_FrontCamera, &CameraThread::SlotStopRecord);


    disconnect(m_FrontCamera, &CameraThread::SigRecordStatus, this, &MainWindow::SlotRecordStatus);
    disconnect(m_SettingObj, &SettingDialog::SigUpdateOSD, m_FrontCamera, &CameraThread::SlotUpdateOSD);
    disconnect(m_FrontCamera, &CameraThread::SigSnapshotStatus, this, &MainWindow::SlotSnapshotStatus);
    m_FrontCamera->UninitLiveVideo();
    if(m_PtzType == "SD1090F")
    {
        if(m_RearCamera != nullptr)
        {
            disconnect(this, &MainWindow::SigSnapshotR, m_RearCamera, &CameraThread::SlotSnapshot);
            //  disconnect(this, &MainWindow::SigStartRecordR, m_RearCamera, &CameraThread::SlotStartRecord);
            disconnect(this, &MainWindow::SigPauseRecordR, m_RearCamera, &CameraThread::SlotPauseRecord);
            disconnect(this, &MainWindow::SigStopRecordR, m_RearCamera, &CameraThread::SlotStopRecord);
            m_RearCamera->UninitLiveVideo();
        }
    }
    if (m_FrontCameraThread != nullptr)
    {
        m_FrontCameraThread->quit();
        m_FrontCameraThread->wait();
        delete m_FrontCameraThread;
        m_FrontCameraThread = nullptr;
    }
    if(m_PtzType == "SD1090F")
    {
        if (m_RearCameraThread != nullptr)
        {
            m_RearCameraThread->quit();
            m_RearCameraThread->wait();
            delete m_RearCameraThread;
            m_RearCameraThread = nullptr;
        }
    }
}

void MainWindow::CarHeightCtrl()
{
    float StopLValue = 0.0;
    float StopHValue  = 0.0;
    m_SettingObj->GetStopHeight(StopLValue,StopHValue);
    //number来控制只停止一次
    static int number = 1;
    //如果停止值的最高和最低都是0，表示没有做停止值
    if(StopLValue == 0 && StopHValue == 0)
    {
        return;
    }
    //当前高度小于停止值的最小值，停止下降
    if(m_nCarHeight < StopLValue)
    {
        m_StopDown = true;
        m_StopUp = false;
        //未进去过且不是在设置界面，
        if(number == 1 && !m_setHeight)
        {
            on_LiftDownBtn_released();
            number++;
        }
    }
    if(m_nCarHeight > StopHValue)
    {
        m_StopUp = true;
        m_StopDown = false;
        if(number == 1 && !m_setHeight)
        {
            on_LiftUpBtn_released();
            number++;
        }
    }
    if(m_nCarHeight > StopLValue && m_nCarHeight < StopHValue)
    {
        number = 1;
        m_StopDown =false;
        m_StopUp = false;
    }
}

void MainWindow::BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL p_CmdType, int p_Len)
{
    stCableCarCmd cmd;
    cmd.p_CmdType = CmdType::ENM_CMDTYPE_CTRL;
    cmd.p_CableCarCtrl = p_CmdType;
    emit SigCableCarCmd(cmd, m_CableCarVal, p_Len);
}

void MainWindow::BuildCarCtrl(Srod::Device::CAR_CTRL p_CmdType, int p_Len)
{
    stCarCmd cmd;
    cmd.p_CmdType = CmdType::ENM_CMDTYPE_CTRL;
    cmd.p_CarCtrl = p_CmdType;
    emit SigCarCmd(cmd, m_CarVal, p_Len);
}

void MainWindow::BuildPtzCtrl(Srod::Device::PTZ_CTRL p_CmdType, int p_Len)
{
    stPtzCmd cmd;
    cmd.p_CmdType = CmdType::ENM_CMDTYPE_CTRL;
    cmd.p_PtzCtrl = p_CmdType;
    emit SigPtzCmd(cmd, m_PtzVal, p_Len);
}

void MainWindow::SetCalibrationData(Srod::Device::CalibratingParam* p_out, Srod::Device::CalibratingParam p_in)
{
    p_out->set_alarm_low(p_in.alarm_low());
    p_out->set_limit_low(p_in.limit_low());
    p_out->set_alarm_high(p_in.alarm_high());
    p_out->set_limit_high(p_in.limit_high());
    p_out->set_measure_low(p_in.measure_low());
    p_out->set_measure_high(p_in.measure_high());
    p_out->set_calibrating_low(p_in.calibrating_low());
    p_out->set_calibrating_high(p_in.calibrating_high());
}

int MainWindow::GetLightSliderValue(int p_gear)
{
    if(p_gear <= 1)
        return p_gear;
    return 11 * p_gear - 10;
}

void MainWindow::CarActionShow(int p_type)
{
    QString carState(tr("停止"));
    if(p_type == 1)
        carState = tr("前进");
    else if(p_type == 2)
        carState = tr("后退");
    else if(p_type == 3)
        carState = tr("左转");
    else if(p_type == 4)
        carState = tr("右转");
    ui->MoveLabel->setText(carState);
    if (carState == tr("停止"))
    {
        m_PtzVal[0] = (char)0x04;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_AUTO, 1);
        ui->FocusAutoBtn->setChecked(true);
    }
    else
    {
        m_PtzVal[0] = (char)0x05;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_MANUAL, 1);
        ui->FocusAutoBtn->setChecked(false);
    }
}

void MainWindow::PtzActionShow(bool p_clear, int p_type)
{
    if(p_clear)
    {
        QString ptzState = "";
        if(p_type == 0x01)
            ptzState = tr("机头复位");
        else if(p_type == 0x02)
            ptzState = tr("环扫");
        else if(p_type == 0x04)
            ptzState = tr("机头右旋");
        else if(p_type == 0x08)
            ptzState = tr("机头左旋");
        else if(p_type == 0x10)
            ptzState = tr("机头俯视");
        else if(p_type == 0x20)
            ptzState = tr("机头仰视");
        else if(p_type == 0x40)
            ptzState = tr("90度");
        //else if(p_type == 0x80)
        //    ptzState = tr("90度");
        else if(p_type == 0x05)
            ptzState = tr("缩小");
        else if(p_type == 0x07)
            ptzState = tr("放大");
        ui->AngleLabel->setText(ptzState);
    }
    else
        ui->AngleLabel->clear();
}

void MainWindow::CableCarState(Srod::Device::CableCarStatus p_State)
{
    if (m_SettingObj == nullptr || m_MeterCalibCnt > 0)
    {
        SROD_PV_GetDeviceAttribute(1);
        m_MeterCalibCnt--;
        return;
    }
    float meterBase = 1.0;
    float speedBase = 1.0;
    QString meterUnit, speedUnit;
    //剩余上锁时间
    m_LockTime = p_State.cable_lock_status();
    //    qint32 ddd = p_State.cable_lock_status();
    //    if(ddd  == 65535)
    //   ui->lineEdit->setText("yishangshuo");
    //    else
    //        ui->lineEdit->setText(QString::number(ddd));
    //qDebug() << " ********* meter " << p_State.meter() << "a " << m_SettingObj->m_CalibrationA[ENM_CALIBRATION_METER] << "b " << m_SettingObj->m_CalibrationB[ENM_CALIBRATION_METER];
    float printMeter = 0;
    m_fDistance =  p_State.meter() * m_SettingObj->m_CalibrationA[ENM_CALIBRATION_METER] + m_SettingObj->m_CalibrationB[ENM_CALIBRATION_METER];
    if(qAbs(m_SettingObj->m_CalibrationB[ENM_CALIBRATION_METER]) > 0.001)
        printMeter = m_fDistance - m_fDistanceClear + m_fDistanceSet;
    else
        printMeter = m_fDistance+ m_fDistanceSet;
    //判断记米的
     if(printMeter > m_CableCarCalib.attribute().meter_calibrating().limit_high())
        m_CableCarMeterState = 2;
    else if(printMeter < m_CableCarCalib.attribute().meter_calibrating().limit_low())
        m_CableCarMeterState = -2;
    else if(printMeter < m_CableCarCalib.attribute().meter_calibrating().alarm_low())
        m_CableCarMeterState = -1;
    else if(printMeter > m_CableCarCalib.attribute().meter_calibrating().alarm_high())
        m_CableCarMeterState = 1;
    else
        m_CableCarMeterState = 0;
    m_printMeter = printMeter;
    m_fSpeed = (m_fDistance - m_fLastDistance) * 2;
    m_fLastDistance = m_fDistance;
    if (m_CurrentUnit == 0) // m/s
    {
        meterBase = 1.0;
        speedBase = 1.0;
        meterUnit = "m";
        speedUnit = "m/s";
    }
    else if (m_CurrentUnit == 1) // ft/s
    {
        meterBase = 3.28;
        speedBase = 3.28;
        meterUnit = "ft";
        speedUnit = "ft/s";
    }
    else if (m_CurrentUnit == 2) // m/min
    {
        meterBase = 1.0;
        speedBase = 60.0;
        meterUnit = "m";
        speedUnit = "m/min";
    }
    else if (m_CurrentUnit == 3) // ft/min
    {
        meterBase = 3.28;
        speedBase = 196.8;
        meterUnit = "ft";
        speedUnit = "ft/min";
    }
    ui->DistanceValue->setText(QString::number(printMeter * meterBase, 'f', 2));
    //  ui->DistanceValue->setText(QString::number( p_State.meter(), 'f', 2));

    ui->SpeedValue->setText(QString::number(m_fSpeed * speedBase, 'f', 2));
    ui->DistanceUnit->setText(meterUnit);
    ui->SpeedUnit->setText(speedUnit);
    //在录像时记录点的距离和前后倾角
    if(m_nRecordStatus == Srod::PipeVideo::RECORD_ING)
    {
        if(isFirst == true)
        {
            SigPoduData(0,0);
            isFirst = false;
            m_meter = 0;
        }
        if(startRecordPos == true)
        {
            int currentFLRAngle = ui->RobotFLRAngleValue->text().toInt();
            double currentmeter = ui->DistanceValue->text().toDouble();
            double unitvalue = currentmeter - m_meter;
            if(currentFLRAngle != m_angle && unitvalue > 0.1)
            {
                m_angle = currentFLRAngle;
                m_meter = currentmeter;
                QString strValue = QString::number(currentmeter, 'f', 2);
                double newnumber = strValue.toDouble();
                SigPoduData(newnumber,currentFLRAngle);
            }
        }
    }
    emit SigDistanceData(ui->DistanceValue->text(), ui->SpeedValue->text(), meterUnit, speedUnit);
    if (m_isCalibration && m_SettingObj != nullptr)
    {
        switch (m_CalibrationType)
        {
        case  ENM_CALIBRATION_METER:
            m_SettingObj->SetCalibrationValue(p_State.meter());
            break;
        }
    }
    int takeupState = 0;
    if(ui->TakeupAutoBtn->isChecked())
        takeupState = 1;
    if(p_State.auto_takeback() != takeupState)
    {
        if(m_SkipAutoTakeupSync)
            m_SkipAutoTakeupSync = false;
        else
        {
            char cmd = takeupState;
            m_CableCarVal[0] = cmd;
            m_CableCarVal[1] = (char)0;
            BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_AUTO_TAKEBACK, 2);
            m_CarVal[0] = cmd;
            BuildCarCtrl(Srod::Device::CAR_CTRL_TAKEBACK_SYN_WITH_CAR, 1);
            m_SkipAutoTakeupSync = true;
        }
    }
    ui->WarningText3->clear();
    m_Mutex.lock();
    m_JoystickStatus.set_car_distance(printMeter);
    m_JoystickStatus.set_car_speed(m_fSpeed);
    m_Mutex.unlock();
}

void MainWindow::CableCarAttr(Srod::Device::CableCarAttributeParam p_Attr)
{
    if (p_Attr.op() == Srod::Device::OP_SET)
        return;
    if (p_Attr.type() == Srod::Device::CABLE_CAR_ATTR_METER_CALIBRATING)
    {
        m_CableCarCalib = p_Attr;
        auto temp = p_Attr.attribute().meter_calibrating();
        m_SettingObj->SetCalibration(p_Attr);
        m_MeterCalibCnt = 0;
    }
    else if (p_Attr.type() == Srod::Device::CABLE_CAR_ATTR_SOFT_VERSION)
    {
        QString ver = p_Attr.attribute().soft_version().c_str();
        m_SettingObj->SetCablecarVer(ver);
    }
    else if (p_Attr.type() == Srod::Device::CABLE_CAR_ATTR_ELE)
    {
        m_CableCarCalib = p_Attr;
        auto temp = p_Attr.attribute().ele_data();
        int aa =  temp.isopen();
        int bb = temp.pvalue();
        m_SettingObj->SetEle(aa,bb);
    }
    else if (p_Attr.type() == Srod::Device::CABLE_CAR_ATTR_PULL)
    {
        m_CableCarCalib = p_Attr;
        auto temp = p_Attr.attribute().pull_data();
        QList<int> aa;
        aa.append(temp.onepull());
        aa.append(temp.twopull());
        aa.append(temp.threepull());
        aa.append(temp.fourpull());
        aa.append(temp.fivepull());
        aa.append(temp.sixpull());
        aa.append(temp.sevenpull());
        aa.append(temp.eightpull());
        aa.append(temp.ninepull());
        m_SettingObj->SetPull(aa);

    }
}

void MainWindow::CarStatus(Srod::Device::CarStatus p_State)
{
    if (m_SettingObj == nullptr)
        return;
    if(m_DeviceType == "Digital" && m_CarAction != p_State.move())
    {
        CarActionShow(p_State.move());
        m_CarAction = p_State.move();
    }
    if(m_CarAction == 1 && m_SettingObj->RolloverLimit(m_nRollAngle))
        on_CarStopBtn_clicked();

    m_nPitchAngle = 0;
    if(m_CarAngleVCalibCnt > 0)
    {
        if(m_SystemCfg.device_model() == "SD100A")
        {
            GetCarCalibOld(ENM_CALIBRATION_PITCH);
            m_CarAngleVCalibCnt = 0;
        }
        else
        {
            GetCarCalib(ENM_CALIBRATION_PITCH);
            m_CarAngleVCalibCnt--;
        }
    }
    m_nPitchAngle = p_State.pitch() * m_SettingObj->m_CalibrationA[ENM_CALIBRATION_PITCH] + m_SettingObj->m_CalibrationB[ENM_CALIBRATION_PITCH];
    //判断前后倾角是否超过报警值
    if(m_SettingObj->PitchOverWarnValue(m_nPitchAngle))
    {
        ui->RobotFLRAngleValue->setStyleSheet("color:#FF0000");
    }
    else
    {
        if(m_SystemCfg.theme() ==Srod::PipeVideo::THEME_LIGHT )
        {
            ui->RobotFLRAngleValue->setStyleSheet("color:#666666");
        }
        else
        {
            ui->RobotFLRAngleValue->setStyleSheet("color:#FFFFFF");
        }
    }
    //判断前后倾角自检状态
    if(m_nPitchAngle > m_CarCalib.PitchAngle.attribute().pitch_calibrating().limit_high())
        m_CarPitchAngleState = 2;
    else if(m_nPitchAngle < m_CarCalib.PitchAngle.attribute().pitch_calibrating().limit_low())
        m_CarPitchAngleState = -2;
    else if(m_nPitchAngle < m_CarCalib.PitchAngle.attribute().pitch_calibrating().alarm_low())
        m_CarPitchAngleState = -1;
    else if(m_nPitchAngle > m_CarCalib.PitchAngle.attribute().pitch_calibrating().alarm_high())
        m_CarPitchAngleState = 1;
    else
        m_CarPitchAngleState = 0;
    ui->RobotFLRAngleValue->setText(QString::number(m_nPitchAngle));
    m_PitchWidget->SetAngle(m_nPitchAngle);

    m_nRollAngle = 0;
    if(m_CarAngleHCalibCnt > 0)
    {
        if(m_SystemCfg.device_model() == "SD100A")
        {
            GetCarCalibOld(ENM_CALIBRATION_ROLL);
            m_CarAngleHCalibCnt = 0;
        }
        else
        {
            GetCarCalib(ENM_CALIBRATION_ROLL);
            m_CarAngleHCalibCnt--;
        }
    }
    m_nRollAngle = p_State.roll() * m_SettingObj->m_CalibrationA[ENM_CALIBRATION_ROLL] + m_SettingObj->m_CalibrationB[ENM_CALIBRATION_ROLL];
    //判断左右倾角是否超过报警值
    if(m_SettingObj->RollOverWarnValue(m_nRollAngle))
    {
        ui->RobotLRAngleValue->setStyleSheet("color:#FF0000");
    }
    else
    {
        if(m_SystemCfg.theme() ==Srod::PipeVideo::THEME_LIGHT )
        {
            ui->RobotLRAngleValue->setStyleSheet("color:#666666");
        }
        else
        {
            ui->RobotLRAngleValue->setStyleSheet("color:#FFFFFF");
        }
    }
    //判断左右倾角自检状态

    if(m_nRollAngle > m_CarCalib.RollAngle.attribute().roll_calibrating().limit_high())
        m_CarRollAngleState = 2;
    else if(m_nRollAngle < m_CarCalib.RollAngle.attribute().roll_calibrating().limit_low())
        m_CarRollAngleState = -2;
    else if(m_nRollAngle < m_CarCalib.RollAngle.attribute().roll_calibrating().alarm_low())
        m_CarRollAngleState = -1;
    else if(m_nRollAngle > m_CarCalib.RollAngle.attribute().roll_calibrating().alarm_high())
        m_CarRollAngleState = 1;
    else
        m_CarRollAngleState = 0;
    ui->RobotLRAngleValue->setText(QString::number(m_nRollAngle));
    m_RollWidget->SetAngle(m_nRollAngle);

    m_nCarHeight = 0;
    if(m_CarHeightCalibCnt > 0)
    {
        if(m_SystemCfg.device_model() == "SD100A")
        {
            GetCarCalibOld(ENM_CALIBRATION_HEIGHT);
            m_CarHeightCalibCnt = 0;
        }
        else
        {
            GetCarCalib(ENM_CALIBRATION_HEIGHT);
            m_CarHeightCalibCnt--;
        }
    }
    else
        m_nCarHeight = p_State.lifter_height() * m_SettingObj->m_CalibrationA[ENM_CALIBRATION_HEIGHT] + m_SettingObj->m_CalibrationB[ENM_CALIBRATION_HEIGHT];

    //小车电源
    if(m_SystemCfg.device_model() == "SD100B")
    {
        int batteryvalue = p_State.battery();
        m_CarBattery = batteryvalue;
        QString style("border-image: url(:/ImageResources/homepage/home-topicon-bat5.png);");

        if(batteryvalue < 15)
        {
            style.replace("bat5", "bat0");
        }
        else if(batteryvalue >= 15 && batteryvalue < 34)
        {
            style.replace("bat5", "bat1");
        }
        else if(batteryvalue >= 34 && batteryvalue < 53)
        {
            style.replace("bat5", "bat2");
        }
        else if(batteryvalue >= 53 && batteryvalue < 72)
        {
            style.replace("bat5", "bat3");
        }
        else if(batteryvalue >= 72 && batteryvalue < 91)
        {
            style.replace("bat5", "bat4");
        }
        else if(batteryvalue >= 91)
        {
            //style.replace("bat5", "bat0");
        }
        ui->CarPowerIcon->setStyleSheet(style);
        ui->CarPowerValue->setText(QString::number(batteryvalue) + "%");
    }
    else
    {
        ui->CarPowerIcon->hide();
        ui->CarPowerValue->hide();
        ui->CarPower->hide();
    }
    //上升下降停止判断
    CarHeightCtrl();

    //判断平台高度是否超过报警值
    if(m_SettingObj->CarHeightOverWarnValue(m_nCarHeight))
    {
        ui->RobotHighValue->setStyleSheet("color:#FF0000");
    }
    else
    {
        if(m_SystemCfg.theme() ==Srod::PipeVideo::THEME_LIGHT )
        {
            ui->RobotHighValue->setStyleSheet("color:#666666");
        }
        else
        {
            ui->RobotHighValue->setStyleSheet("color:#FFFFFF");
        }
    }


    //    if(m_DeviceType == "Analog" && m_nCarHeight > m_CarCalib.Height.mutable_attribute()->lifter_height_calibrating().limit_high())
    //        m_nCarHeight = m_CarCalib.Height.mutable_attribute()->lifter_height_calibrating().limit_high();
    ui->RobotHighValue->setText(QString::number(m_nCarHeight));
    int press = 0;
    if(m_CarPressureCalibCnt > 0)
    {
        if(m_SystemCfg.device_model() == "SD100A")
        {
            GetCarCalibOld(ENM_CALIBRATION_TOP);
            m_CarPressureCalibCnt = 0;
        }
        else
        {
            GetCarCalib(ENM_CALIBRATION_TOP);
            m_CarPressureCalibCnt--;
        }
    }
    else
    {
        press = p_State.pressure() * m_SettingObj->m_CalibrationA[ENM_CALIBRATION_TOP] + m_SettingObj->m_CalibrationB[ENM_CALIBRATION_TOP];
        m_CarTopPressure = press;
         if(press > m_CarCalib.TopPressure.attribute().pressure_calibrating().limit_high())
            m_CarPressTopState = 2;
        else if(press < m_CarCalib.TopPressure.attribute().pressure_calibrating().limit_low())
            m_CarPressTopState = -2;
        else if(press < m_CarCalib.TopPressure.attribute().pressure_calibrating().alarm_low())
            m_CarPressTopState = -1;
        else if(press > m_CarCalib.TopPressure.attribute().pressure_calibrating().alarm_high())
            m_CarPressTopState = 1; 
        else
            m_CarPressTopState = 0;
    }
    if(m_DeviceType == "Digital")
    {
        int cabinPress = 0;
        if( m_CarPressureDCalibCnt > 0)
        {
            GetCarCalib(ENM_CALIBRATION_DOWN);
            m_CarPressureDCalibCnt--;
        }
        else
        {
            cabinPress = p_State.cabin_pressure() * m_SettingObj->m_CalibrationA[ENM_CALIBRATION_DOWN] + m_SettingObj->m_CalibrationB[ENM_CALIBRATION_DOWN];
            m_CarDownPressure = cabinPress;
            if(cabinPress > m_CarCalib.DownPressure.attribute().cabin_pressure_calibrating().limit_high())
                m_CarPressLowState = 2;
            else if(cabinPress < m_CarCalib.DownPressure.attribute().cabin_pressure_calibrating().limit_low())
                m_CarPressLowState = -2;
            else if(cabinPress < m_CarCalib.DownPressure.attribute().cabin_pressure_calibrating().alarm_low())
                m_CarPressLowState = -1;
            else if(cabinPress > m_CarCalib.DownPressure.attribute().cabin_pressure_calibrating().alarm_high())
                m_CarPressLowState = 1;
            else
                m_CarPressLowState = 0;
        }
    }

    if (m_isCalibration)
    {
        switch (m_CalibrationType)
        {
        case ENM_CALIBRATION_TOP:
            m_SettingObj->SetCalibrationValue(p_State.pressure());
            break;
        case ENM_CALIBRATION_DOWN:
            m_SettingObj->SetCalibrationValue(p_State.cabin_pressure());
            break;
        case ENM_CALIBRATION_LIFT:
            m_SettingObj->SetCalibrationValue(p_State.lifter_pressure());
            break;
        case ENM_CALIBRATION_PITCH:
            m_SettingObj->SetCalibrationValue(p_State.pitch());
            break;
        case ENM_CALIBRATION_ROLL:
            m_SettingObj->SetCalibrationValue(p_State.roll());
            break;
        case ENM_CALIBRATION_HEIGHT:
            m_SettingObj->SetCalibrationValue(p_State.lifter_height());
            break;
        }
    }

    //zzp 嵌入式轮询后光挡位为0
    //    qDebug(" ************* back light %d \n", p_State.back_lamp());
    //    if(m_nBackLightGear != p_State.back_lamp())
    //    {
    //        if(m_SkipBackLightSync)
    //            m_SkipBackLightSync = false;
    //        else
    //            ui->BackLightSlider->setValue(GetLightSliderValue(p_State.auto_takeback()));
    //    }
    emit SigSlopeData(ui->RobotFLRAngleValue->text());
    ui->WarningText2->clear();

    m_Mutex.lock();
    m_JoystickStatus.set_car_angleh(m_nRollAngle);
    m_JoystickStatus.set_car_anglev(m_nPitchAngle);
    m_JoystickStatus.set_car_pressure(press);
    m_JoystickStatus.set_car_height(m_nCarHeight);
    m_JoystickStatus.set_backlight(m_nBackLightGear);
    m_JoystickStatus.set_car_gear(m_nCarGear);
    m_JoystickStatus.set_turn_gear(m_nTurnGear);
    m_Mutex.unlock();
}

void MainWindow::CarAttr(Srod::Device::CarAttributeParam p_Attr)
{
    if (p_Attr.op() == Srod::Device::OP_SET)
        return;
    if (p_Attr.type() == Srod::Device::CAR_ATTR_PRESSURE_CALIBRATING)
    {
        m_CarCalib.TopPressure = p_Attr;
        m_CarPressureCalibCnt = 0;
        m_SettingObj->SetCalibration(m_CarCalib, ENM_CALIBRATION_TOP);
    }
    else if (p_Attr.type() == Srod::Device::CAR_ATTR_CABIN_PRESSURE_CALIBRATING)
    {
        m_CarCalib.DownPressure = p_Attr;
        m_CarPressureDCalibCnt = 0;
        m_SettingObj->SetCalibration(m_CarCalib, ENM_CALIBRATION_DOWN);
    }
    //    else if (p_Attr.type() == Srod::Device::CAR_ATTR_LIFTER_PRESSURE_CALIBRATING)
    //    {
    //        m_CarCalib.LiftPressure = p_Attr;

    //        m_SettingObj->SetCalibration(m_CarCalib, ENM_CALIBRATION_LIFT);
    //    }
    else if (p_Attr.type() == Srod::Device::CAR_ATTR_PITCH_CALIBRATING)
    {
        m_CarCalib.PitchAngle = p_Attr;
        m_CarAngleVCalibCnt = 0;
        m_SettingObj->SetCalibration(m_CarCalib, ENM_CALIBRATION_PITCH);
    }
    else if (p_Attr.type() == Srod::Device::CAR_ATTR_ROLL_CALIBRATING)
    {
        m_CarCalib.RollAngle = p_Attr;
        m_CarAngleHCalibCnt = 0;
        m_SettingObj->SetCalibration(m_CarCalib, ENM_CALIBRATION_ROLL);
    }
    else if (p_Attr.type() == Srod::Device::CAR_ATTR_LIFTER_HEIGHT_CALIBRATING)
    {
        m_CarCalib.Height = p_Attr;
        m_CarHeightCalibCnt = 0;
        m_SettingObj->SetCalibration(m_CarCalib, ENM_CALIBRATION_HEIGHT);
    }
    else if (p_Attr.type() == Srod::Device::CAR_ATTR_SOFT_VERSION_TOP)
    {
        QString ver = p_Attr.attribute().soft_version_top().c_str();
        m_SettingObj->SetCarTopVer(ver);
    }
    else if (p_Attr.type() == Srod::Device::CAR_ATTR_SOFT_VERSION_LOW)
    {
        QString ver = p_Attr.attribute().soft_version_low().c_str();
        m_SettingObj->SetCarLowVer(ver);
    }
    else if (p_Attr.type() == Srod::Device::CAR_ATTR_ASSIST_LIGHT)
    {
        if(m_nAssistLightGear != p_Attr.attribute().assist_light())
        {
            if(m_SkipAssistLightSync)
                m_SkipAssistLightSync = false;
            else
                ui->AssistLightSlider->setValue(GetLightSliderValue(p_Attr.attribute().assist_light()));
        }
    }
}

void MainWindow::PtzStatus(Srod::Device::PtzStatus p_State)
{
    if (m_PtzCalibCnt > 0)
    {
        SROD_PV_GetDeviceAttribute(3);
        m_PtzCalibCnt--;
    }
    else
    {
        int press = p_State.pressure() * m_SettingObj->m_CalibrationA[ENM_CALIBRATION_PTZ] + m_SettingObj->m_CalibrationB[ENM_CALIBRATION_PTZ];
        m_PtzPressure = press;
         if(press > m_PtzCalib.attribute().pressure_calibrating().limit_high())
            m_PtzPressState = 2;
        else if(press < m_PtzCalib.attribute().pressure_calibrating().limit_low())
            m_PtzPressState = -2;
        else if(press < m_PtzCalib.attribute().pressure_calibrating().alarm_low())
            m_PtzPressState = -1;
        else if(press > m_PtzCalib.attribute().pressure_calibrating().alarm_high())
            m_PtzPressState = 1;

        else
            m_PtzPressState = 0;
    }

    if(m_DeviceType == "Digital" && m_PtzAction != p_State.move())
    {
        PtzActionShow(true, p_State.move());
        m_PtzAction = p_State.move();
    }
    m_PtzAngleH = p_State.h_angle();
    m_PtzAngleV = p_State.v_angle();
    ui->PtzRollAngleValue->setText(QString::number(m_PtzAngleH));
    ui->PtzPitchAngleValue->setText(QString::number(m_PtzAngleV));
    if(m_PtzType == "SD1090F")
    {
        if(m_DeviceType == "Digital")
        {
            bool focus;
            if(p_State.focus() == 2)
                focus = true;
            else
                focus = false;
            if(focus != ui->FocusAutoBtn->isChecked())
            {
                if(m_FocusSkip > 0)
                    m_FocusSkip--;
                else
                    ui->FocusAutoBtn->setChecked(focus);
            }
        }
    }
    if (m_isCalibration && m_SettingObj != nullptr)
    {
        switch (m_CalibrationType)
        {
        case ENM_CALIBRATION_PTZ:
            m_SettingObj->SetCalibrationValue(p_State.pressure());
            break;
        }
    }
    if(m_nMainLightGear != p_State.main_lamp())
    {
        if(m_SkipMainLightSync)
            m_SkipMainLightSync = false;
        else
            ui->MainLightSlider->setValue(GetLightSliderValue(p_State.main_lamp()));
    }
    //   if(m_nAssistLightGear != p_State.sub_lamp())
    //   {
    //       if(m_SkipAssistLightSync)
    //           m_SkipAssistLightSync = false;
    //       else
    //           ui->AssistLightSlider->setValue(GetLightSliderValue(p_State.sub_lamp()));
    //   }
    if(m_nPtzGear != p_State.h_speed())
    {
        if(m_SkipPtzGearSync)
            m_SkipPtzGearSync = false;
        else
        {
            if(m_bRollGear)
                m_PtzSlider->setValue(p_State.h_speed());
            else
                m_nPtzGear = p_State.h_speed();
        }
    }
    if(m_nPitchGear != p_State.v_speed())
    {
        if(m_SkipPtzGearSync)
            m_SkipPtzGearSync = false;
        else
        {
            if(!m_bRollGear)
                m_PtzSlider->setValue(p_State.v_speed());
            else
                m_nPitchGear = p_State.v_speed();
        }
    }
    float  zoom = p_State.zoom() / 10;
    emit SigZoomData(QString::number(zoom, 'f', 1));
    ui->WarningText1->clear();
    m_Mutex.lock();
    m_JoystickStatus.set_mainlight(m_nMainLightGear);
    m_JoystickStatus.set_sublight(m_nAssistLightGear);
    int state = 0;
    if(ui->LaserBtn->isChecked())
        state = 1;
    m_JoystickStatus.set_laser(state);
    state = 0;
    if(ui->DefogCheck->isChecked())
        state = 1;
    m_JoystickStatus.set_defog(state);
    state = 0;
    if(ui->RecordBtn->isChecked())
        state = 1;
    m_JoystickStatus.set_record(state);
    m_Mutex.unlock();
}

void MainWindow::PtzAttr(Srod::Device::PtzAttributeParam p_Attr)
{
    if (p_Attr.op() == Srod::Device::OP_SET)
        return;
    if (p_Attr.type() == Srod::Device::PTZ_ATTR_PRESSURE_CALIBRATING)
    {
        m_PtzCalib = p_Attr;
        m_SettingObj->SetCalibration(p_Attr);
        m_PtzCalibCnt = 0;
    }
    else if (p_Attr.type() == Srod::Device::PTZ_ATTR_SOFT_VERSION)
    {
        QString ver = p_Attr.attribute().soft_version().c_str();
        m_SettingObj->SetPtzVer(ver);

        if(ver.contains("500W"))
        {
            m_width = 2560;
            m_height = 1920;
            ui->video1->resize(1160,870);
            ui->video1->move(380,58);
        }
        else
        {
            //  ui->video1->resize(1548,870);
            //ui->video1->move(-194,0);
            m_width = 1920;
            m_height = 1080;
            ui->video1->resize(1548,870);
            ui->video1->move(186,58);
        }

        if(ver.contains("1060"))
        {
            m_width = 1600;
            m_height = 1200;
            ui->video1->resize(1160,870);
            ui->video1->move(380,58);
        }
    }
}

void MainWindow::CablecarConnect(int p_state, int p_error)
{
    if(p_state != 0)
    {
        ui->WarningText3->setText(tr("收线车连接中...; "));
        m_CableCarConnectState = false;
    }
    else
    {
        ui->WarningText3->clear();
        m_CableCarConnectState = true;
        static int num = 0;
        if(num == 0)
        {
            //开始自检定时器的更新
            m_CheckItemTimer.setInterval(1000);
            connect(&m_CheckItemTimer, &QTimer::timeout, this, &MainWindow::SlotCheckItem);
            m_CheckItemTimer.start();
            num++;
        }
    }
}

void MainWindow::CarConnect(int p_state, int p_error)
{
    if(p_state != 0)
    {
        ui->WarningText2->setText(tr("小车连接中...; "));
        m_CarConnectState = false;
    }
    else
    {
        ui->WarningText2->clear();
        m_CarConnectState = true;
    }
}

void MainWindow::PtzConnect(int p_state, int p_error)
{
    if(p_state != 0)
    {
        ui->WarningText1->setText(tr("云台连接中...; "));
        m_PtzConnectState = false;
    }
    else
    {
        ui->WarningText1->clear();
        m_PtzConnectState = true;
    }
}

void MainWindow::SlotAllTimer()
{
    //wincan 500ms
    if(m_WincanVXTimer)
        SlotWincanVXTimeout();

    //     1000ms
    if(m_AllTimerCnt % 2 != 0)
    {
        if(m_DefogTimer)
        {
            if (m_DefogTime > 0)
            {
                m_DefogTime--;
                ui->DefogTime->setText(QString("00:") +QString::number(m_DefogTime).sprintf("%02d",m_DefogTime));// QString::number('f',m_DefogTime,2));
            }
            else
            {
                ui->DefogCheck->setCheckState(Qt::Unchecked);
                m_DefogTimer = false;
            }
        }
        if(m_JoystickTimer)
            emit SigJoystickStatus(m_JoystickStatus);
        QString pressWarin;
        if(m_CarPressTopState == -1)
            pressWarin += tr("上舱气压过低");
        else if(m_CarPressTopState == 1)
            pressWarin += tr("上舱气压过高");
        if(m_CarPressLowState == -1)
            pressWarin += tr(" 下舱气压过低");
        else if(m_CarPressLowState == 1)
            pressWarin += tr(" 下舱气压过高");
        if(m_PtzPressState == -1)
            pressWarin += tr(" 机头气压过低");
        else if(m_PtzPressState == 1)
            pressWarin += tr(" 机头气压过高");
        ui->PressWarning->setText(pressWarin);
    }

    //1500ms
    if(m_AllTimerCnt == 2)
    {
        if(m_PtzType == "SD1090F")
        {
            //查询辅光灯
            stCarCmd cmd;
            cmd.p_CmdType = CmdType::ENM_CMDTYPE_QUERY;
            cmd.p_CarAttr = Srod::Device::CAR_ATTR_ASSIST_LIGHT;
            emit SigCarCmd(cmd, nullptr, 0);
        }
    }

    //     2000ms
    if(m_AllTimerCnt == 3)
    {
        if(m_DeviceTimer)
            SlotDeviceTimeout();

        SlotSystemTimerout();
    }
    m_AllTimerCnt++;
    if(m_AllTimerCnt >= 5)
        m_AllTimerCnt = 0;
}
static int m_id = 1;
void MainWindow::SlotCheckItem()
{
    m_id = 1;
    m_CheckItemList.clear();
  //首先判断连接状态
    //收线车
    if(!m_CableCarConnectState)
    {
        struct CheckItem item;
        item.id = m_id;
        item.Level = 3;
        item.type = CableCarNo;
        item.titletext = tr("线车获取失败");
        m_id++;
        m_CheckItemList.append(item);
    }

    //小车
    if(!m_CarConnectState)
    {
        struct CheckItem item;
        item.id = m_id;
        item.Level = 3;
        item.type = CarNo;
        item.titletext = tr("小车获取失败");
        m_id++;
        m_CheckItemList.append(item);
    }
    if(!m_PtzConnectState)
    {
        struct CheckItem item;
        item.id = m_id;
        item.Level = 3;
        item.type = PtzNo;
        item.titletext = tr("机头获取失败");
        m_id++;
        m_CheckItemList.append(item);
    }
    //机头部分
    if(m_PtzConnectState)
    {
        struct CheckItem item;
        item.id = m_id;

       // item.type = PtzNo;
      //  item.titletext = tr("机头获取失败");
        m_id++;
       //机头气压
        if(m_PtzPressState == 0)
        {
            item.Level = 1;
            item.titletext = tr("机头自检正常");
        }
        else if(m_PtzPressState == -2)
        {
           item.Level = 3;
           item.type = PtzPressLow;
           item.titletext = tr("机头气压低") + "(" + QString::number(m_PtzPressure) + "psi" + ")";
           item.describe = tr("推荐气压为10-15psi, 建议泄压避免设备损坏");
        }
        else if(m_PtzPressState == -1)
        {
            item.Level = 2;
            item.type = PtzPressLow;
            item.titletext = tr("机头气压低") + "(" + QString::number(m_PtzPressure) + "psi" + ")";
            item.describe = tr("推荐气压为10-15psi, 建议泄压");
        }
        else if(m_PtzPressState == 1)
        {
            item.Level = 2;
            item.type = PtzPressHigh;
            item.titletext = tr("机头气压高") + "(" + QString::number(m_PtzPressure) + "psi" + ")";
            item.describe = tr("推荐气压为10-15psi, 建议打气");
        }
        else if(m_PtzPressState == 2)
        {
            item.Level = 3;
            item.type = PtzPressHigh;
            item.titletext = tr("机头气压高") + "(" + QString::number(m_PtzPressure) + "psi" + ")";
            item.describe = tr("推荐气压为10-15psi, 建议打气避免防水失效");
        }
       // if(item.Level != 1)
           m_CheckItemList.append(item);
    }
    //车体部分
     if(m_CarConnectState)
     {
         bool isNormal = true;
         struct CheckItem item;
         item.id = m_id;
         m_id++;
         //车体气压
         if(m_CarPressTopState == 0)
         {
             item.Level = 1;
         }
         else if(m_CarPressTopState == -2)
         {
            item.Level = 3;
            item.type = CarPressLow;
            item.titletext = tr("车体气压低") + "(" + QString::number(m_CarTopPressure) + "psi" + ")";
            item.describe = tr("推荐气压为10-15psi, 建议泄压避免设备损坏");
         }
         else if(m_CarPressTopState == -1)
         {
             item.Level = 2;
             item.type = CarPressLow;
             item.titletext = tr("车体气压低") + "(" + QString::number(m_CarTopPressure) + "psi" + ")";
             item.describe = tr("推荐气压为10-15psi, 建议泄压");
         }
         else if(m_CarPressTopState == 1)
         {
             item.Level = 2;
             item.type = CarPressHigh;
             item.titletext = tr("车体气压高") + "(" + QString::number(m_CarTopPressure) + "psi" + ")";
             item.describe = tr("推荐气压为10-15psi, 建议打气");
         }
         else if(m_CarPressTopState == 2)
         {
             item.Level = 3;
             item.type = CarPressHigh;
             item.titletext = tr("车体气压高") + "(" + QString::number(m_CarTopPressure) + "psi" + ")";
             item.describe = tr("推荐气压为10-15psi, 建议打气避免防水失效");
         }
         if(item.Level != 1)
         {
            m_CheckItemList.append(item);
            isNormal = false;
         }

         item.id = m_id;
         m_id++;
         //前后倾角
         int pitchLowAngle = 0;
         int pitchHighAngle = 0;
         int rollLowAngle = 0;
         int rollHighAngle = 0;
         //获取前后倾角的报警极限值
         m_SettingObj->GetAlarmValue(pitchLowAngle,pitchHighAngle,4);
         m_SettingObj->GetAlarmValue(rollLowAngle,rollHighAngle,5);
         if(m_CarPitchAngleState == 0)
         {
             item.Level = 1;
         }

         else if(m_CarPitchAngleState == -1)
         {
             item.Level = 2;
             item.type = Angle1Low;
             item.titletext = tr("车体俯仰角度过大") + "(" + QString::number(m_nPitchAngle) + "°" + ")";
             item.describe = QString(tr("设计工作角度[%1°,%2°]，请调整姿态").arg(pitchLowAngle).arg(pitchHighAngle));
         }
         else if(m_CarPitchAngleState == -2)
         {
             item.Level = 3;
             item.type = Angle1Low;
             item.titletext = tr("车体俯仰角度过大") + "(" + QString::number(m_nPitchAngle) + "°" + ")";
             item.describe = QString(tr("设计工作角度[%1°,%2°]，请立即调整姿态避免倾覆").arg(pitchLowAngle).arg(pitchHighAngle));
         }
         else if(m_CarPitchAngleState == 1)
         {
             item.Level = 2;
             item.type = Angle1High;
             item.titletext = tr("车体俯仰角度过大") + "(" + QString::number(m_nPitchAngle) + "°" + ")";
             item.describe = QString(tr("设计工作角度[%1°,%2°]，请调整姿态").arg(pitchLowAngle).arg(pitchHighAngle));
         }
         else if(m_CarPitchAngleState == 2)
         {
             item.Level = 3;
             item.type = Angle1High;
             item.titletext = tr("车体俯仰角度过大") + "(" + QString::number(m_nPitchAngle) + "°" + ")";
             item.describe = QString(tr("设计工作角度[%1°,%2°]，请立即调整姿态避免倾覆").arg(pitchLowAngle).arg(pitchHighAngle));
         }
         if(item.Level != 1)
         {
            m_CheckItemList.append(item);
            isNormal = false;
         }

         //左右倾角
         if(m_CarRollAngleState == 0)
         {
             item.Level = 1;
         }

         else if(m_CarRollAngleState == -1)
         {
             item.Level = 2;
             item.type = Angle1Low;
             item.titletext = tr("车体俯仰角度过大") + "(" + QString::number(m_nRollAngle) + "°" + ")";
             item.describe = QString(tr("设计工作角度[%1°,%2°]，请调整姿态").arg(rollLowAngle).arg(rollHighAngle));
         }
         else if(m_CarRollAngleState == -2)
         {
             item.Level = 3;
             item.type = Angle1Low;
             item.titletext = tr("车体俯仰角度过大") + "(" + QString::number(m_nRollAngle) + "°" + ")";
             item.describe = QString(tr("设计工作角度[%1°,%2°]，请立即调整姿态避免倾覆").arg(rollLowAngle).arg(rollHighAngle));
         }
         else if(m_CarRollAngleState == 1)
         {
             item.Level = 2;
             item.type = Angle1High;
             item.titletext = tr("车体俯仰角度过大") + "(" + QString::number(m_nRollAngle) + "°" + ")";
             item.describe = QString(tr("设计工作角度[%1°,%2°]，请调整姿态").arg(rollLowAngle).arg(rollHighAngle));
         }
         else if(m_CarRollAngleState == 2)
         {
             item.Level = 3;
             item.type = Angle1High;
             item.titletext = tr("车体俯仰角度过大") + "(" + QString::number(m_nRollAngle) + "°" + ")";
             item.describe = QString(tr("设计工作角度[%1°,%2°]，请立即调整姿态避免倾覆").arg(rollLowAngle).arg(rollHighAngle));
         }
         if(item.Level != 1)
         {
            m_CheckItemList.append(item);
            isNormal = false;
         }

          if(m_SystemCfg.device_model() == "SD100B")
          {
              //车体电池
              if(m_CarBattery < 20 && m_CarBattery >= 10)
              {
                  struct CheckItem item;
                  item.id = m_id;
                  m_id++;
                  item.Level = 2;
                  item.type = CarBatteryLow;
                  item.titletext = tr("车体电量低") + "(" + QString::number(m_CarBattery) + "%" + ")";
                  item.describe = tr("建议保存作业，返航更换电池");
                  m_CheckItemList.append(item);
                  isNormal = false;
              }
              else if(m_CarBattery < 10)
              {
                  struct CheckItem item;
                  item.id = m_id;
                  m_id++;
                  item.Level = 3;
                  item.type = CarBatteryLow;
                  item.titletext = tr("车体电量低") + "(" + QString::number(m_CarBattery) + "%" + ")";
                  item.describe = tr("请保存作业，立即返航更换电池");
                  m_CheckItemList.append(item);
                  isNormal = false;
              }

          }
          if(isNormal)
          {
               item.Level = 1;
               item.titletext = tr("车体自检正常");
               item.describe = "";
               m_CheckItemList.append(item);
          }

     }
     //线车部分
      if(m_CableCarConnectState)
      {
          bool  isNormal = true;
          struct CheckItem item;
          item.id = m_id;
          m_id++;
          int meterAlarmLowValue = 0;
          int meterAlarmHighValue = 0;
          int meterLimitLowValue = 0;
          int meterLimitHighValue = 0;
          m_SettingObj->GetAlarmValue(meterAlarmLowValue,meterAlarmHighValue,0);
          m_SettingObj->GetLimitValue(meterLimitLowValue,meterLimitHighValue,0);
        if(m_CableCarMeterState == 0)
        {
            item.Level = 1;
        }
        else if(m_CableCarMeterState == -2)
        {
           item.Level = 3;
           item.type = MeterLow;
           item.titletext = tr("线车记米低于限定值") + "(" + QString::number(m_printMeter) + "m" + ")"+ tr("暂停收线");
           item.describe = QString(tr("收放线限定范围 [%1, %2] m，已暂停收线").arg(meterLimitLowValue).arg(meterLimitHighValue));
        }
        else if(m_CableCarMeterState == -1)
        {
            item.Level = 2;
            item.type = MeterLow;
            item.titletext = tr("线车记米低于报警值") + "(" + QString::number(m_printMeter) + "m" + ")";
            item.describe = QString(tr("低于警报提示阈值[%1, %2] m，请小心收线").arg(meterAlarmLowValue).arg(meterAlarmHighValue));
        }
        else if(m_CableCarMeterState == 1)
        {
            item.Level = 2;
            item.type = MeterHigh;
            item.titletext = tr("线车记米超过报警值") + "(" + QString::number(m_printMeter) + "m" + ")";
            item.describe = QString(tr("超过警报提示阈值[%1, %2] m，请小心放线").arg(meterAlarmLowValue).arg(meterAlarmHighValue));
        }
        else if(m_CableCarMeterState == 2)
        {
            item.Level = 3;
            item.type = MeterHigh;
            item.titletext = tr("线车记米超过限定值") + "(" + QString::number(m_printMeter) + "m" + ")"+ tr("暂停放线");
            item.describe = QString(tr("收放线限定范围 [%1, %2] m，已暂停放线").arg(meterLimitLowValue).arg(meterLimitHighValue));
        }
        if(item.Level != 1)
        {
           m_CheckItemList.append(item);
           isNormal = false;
        }
        if(isNormal)
        {
            item.Level = 1;
            item.titletext = tr("线车自检正常");
            item.describe = "";
            m_CheckItemList.append(item);
        }
      }
      //存储部分

      emit SigUpdateCheckItem(m_CheckItemList);


}

void MainWindow::SlotUpdateMainPic(bool isNormal)
{
    if(isNormal)
        ui->CheckBtn->setStyleSheet( "border-image: url(:/ImageResources/media/okicon.png);background:transparent");
    else
        ui->CheckBtn->setStyleSheet( "border-image: url(:/ImageResources/media/erroricon.png);background:transparent");
}

void MainWindow::SlotGetPlayer(long long id)
{
    m_SettingObj->m_MainPlayerID = id;
}

void MainWindow::SlotVerityTimer()
{
    //获取系统时间
    QDateTime time =QDateTime::currentDateTime();

    //时间戳转化为时间
    QString end(m_SystemCfg.end_time().c_str());
    QDateTime endTime = QDateTime::fromTime_t(end.toLongLong());

    //间隔的秒
    qint64  secs= time.secsTo(endTime);
    //到时间了，展示锁机页面
    if(secs <= 0)
    {
        bool dark = false;
        if(m_SystemCfg.theme() == Srod::PipeVideo::THEME_DARK)
            dark = true;
        ProbationDialog dia(m_SystemCfg.code().c_str(),end,dark);
        connect(&dia,SIGNAL(SignalsSaveCode(QString,QString)),m_SettingObj,SLOT(SlotSaveCode(QString,QString)));
        //退出软件
        if(dia.exec() == QDialog::Rejected)
        {
            //             m_AllTimer.stop();
            //             UninitLiveVideo();
            //             UninitDevice();
            //             UninitPipeVideo();
            //             disconnect(m_SettingObj, &SettingDialog::SigCalibrationCtrl, this, &MainWindow::SlotCalibrationCtrl);
            //             disconnect(m_SettingObj, &SettingDialog::SigStartCalibration, this, &MainWindow::SlotStartCalibration);
            //             if (m_SettingObj != nullptr)
            //             {
            //                 m_SettingObj->CloseDialog();
            //                 m_SettingObj->close();
            //                 delete m_SettingObj;
            //                 m_SettingObj = nullptr;
            //             }
            //             emit SigMediaQuit();
            //             if(m_MediaObj != nullptr)
            //             {
            //                 m_MediaObj->close();
            //                 delete m_MediaObj;
            //                 m_MediaObj = nullptr;
            //             }

            //             m_WincanVXTimer = false;
            //             if(m_WincanVXObj != nullptr)
            //             {
            //                 delete m_WincanVXObj;
            //             }
            //close();
            QApplication::quit();
        }

    }
    if(secs >=60)
    {
        m_VerityTimer.setInterval(5900);
        uint8_t RND1 = 0x01;
        uint8_t RND2 = 0x02;
        uint8_t num1 =(char)0x00;
        uint8_t num2 =(char)0x60;   //先默认1分钟后锁机
        uint8_t final1 = ((num1 + RND1) & 0xFF) ^ RND2;
        uint8_t final2 = ((num2 + RND1) & 0xFF) ^ RND2;
        m_CableCarVal[0] = RND1;
        m_CableCarVal[1] = RND2;
        m_CableCarVal[2] = final1;
        m_CableCarVal[3] = final2;
        m_CarVal[0] = RND1;
        m_CarVal[1] = RND2;
        m_CarVal[2] = final1;
        m_CarVal[3] = final2;
        // BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_LOCK_ON, 4);
        BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_LOCK_ON_TIME, 4);
        BuildCarCtrl(Srod::Device::CAR_CTRL_LOCK_ON_TIME, 4);
    }
}

void MainWindow::ShowAfter()
{
    g_WindowInitOK = true;
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if(ui->VideoLabel->geometry().contains(event->pos()) && (event->buttons() == Qt::LeftButton) && !m_BtnText->geometry().contains(event->pos()) )
    {
        if(m_BtnText != nullptr)
        {
            if(!m_isShowBtn)
            {
                m_BtnText->show();
                m_isShowBtn = true;
            }
            else
            {
                m_isShowBtn = false;
                m_BtnText->hide();
            }
     }
    }
}

void MainWindow::SlotCalibrationCtrl(int p_type)
{

    switch (p_type)
    {
    case ENM_CALIBRATION_CMD_UP:
        m_setHeight = true;
        on_LiftUpBtn_pressed();
        break;
    case ENM_CALIBRATION_CMD_DOWN:
        m_setHeight = true;
        on_LiftDownBtn_pressed();
        break;
    case ENM_CALIBRATION_CMD_STOP:
        m_setHeight = false;
        on_LiftUpBtn_released();
        on_LiftDownBtn_released();
        break;
    case ENM_CALIBRATION_CMD_ZERO:
    {
        char* buf = new char[1024];
        memset(buf, 0, 1024);
        int len = 1024;
        stCarCmd cmd;
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_SET;
        cmd.p_CarAttr = Srod::Device::CAR_ATTR_SET_LIFT_ZREO;
        Srod::Device::CarAttributeParam carAttr;
        carAttr.set_op(Srod::Device::OP_SET);
        carAttr.set_type(Srod::Device::CAR_ATTR_SET_LIFT_ZREO);
        len = carAttr.ByteSizeLong();
        carAttr.SerializeToArray(buf, 1024);
        SigCarCmd(cmd, buf, len);
        break;
    }
    case ENM_CALIBRATION_CMD_CENTER:
    {
        stPtzCmd cmd;
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_CTRL;
        cmd.p_PtzCtrl = Srod::Device::PTZ_CTRL_SET_CENTER;
        SigPtzCmd(cmd, nullptr, 0);
        break;
    }
    }

}

void MainWindow::SlotStartCalibration(int p_type, bool p_start)
{
    if (m_SettingObj == nullptr)
        return;
    m_CalibrationType = p_type;
    m_isCalibration = p_start;
}

void MainWindow::SlotSaveCalibration(int p_type, Srod::Device::CalibratingParam p_data)
{
    char* buf = new char[1024];
    memset(buf, 0, 1024);
    int len = 1024;
    switch (p_type)
    {
    case ENM_CALIBRATION_METER:
    {
        SetCalibrationData(m_CableCarCalib.mutable_attribute()->mutable_meter_calibrating(), p_data);
        stCableCarCmd cmd;
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_SET;
        cmd.p_CableCarAttr = Srod::Device::CABLE_CAR_ATTR_METER_CALIBRATING;
        m_CableCarCalib.set_op(Srod::Device::OP_SET);
        m_CableCarCalib.set_type(Srod::Device::CABLE_CAR_ATTR_METER_CALIBRATING);
        len = m_CableCarCalib.ByteSizeLong();
        m_CableCarCalib.SerializeToArray(buf, 1024);
        SigCableCarCmd(cmd, buf, len);
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_QUERY;
        cmd.p_CableCarAttr = Srod::Device::CABLE_CAR_ATTR_METER_CALIBRATING;
        SigCableCarCmd(cmd, nullptr, 0);
        m_fDistanceClear = 0;
        break;
    }
    case ENM_CALIBRATION_TOP:
    {
        SetCalibrationData(m_CarCalib.TopPressure.mutable_attribute()->mutable_pressure_calibrating(), p_data);
        stCarCmd cmd;
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_SET;
        cmd.p_CarAttr = Srod::Device::CAR_ATTR_PRESSURE_CALIBRATING;
        m_CarCalib.TopPressure.set_op(Srod::Device::OP_SET);
        m_CarCalib.TopPressure.set_type(Srod::Device::CAR_ATTR_PRESSURE_CALIBRATING);
        len = m_CarCalib.TopPressure.ByteSizeLong();
        m_CarCalib.TopPressure.SerializeToArray(buf, 1024);
        SigCarCmd(cmd, buf, len);
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_QUERY;
        cmd.p_CarAttr = Srod::Device::CAR_ATTR_PRESSURE_CALIBRATING;
        SigCarCmd(cmd, nullptr, 0);
        break;
    }
    case ENM_CALIBRATION_DOWN:
    {
        SetCalibrationData(m_CarCalib.DownPressure.mutable_attribute()->mutable_cabin_pressure_calibrating(), p_data);
        stCarCmd cmd;
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_SET;
        cmd.p_CarAttr = Srod::Device::CAR_ATTR_CABIN_PRESSURE_CALIBRATING;
        m_CarCalib.DownPressure.set_op(Srod::Device::OP_SET);
        m_CarCalib.DownPressure.set_type(Srod::Device::CAR_ATTR_CABIN_PRESSURE_CALIBRATING);
        len = m_CarCalib.DownPressure.ByteSizeLong();
        m_CarCalib.DownPressure.SerializeToArray(buf, 1024);
        SigCarCmd(cmd, buf, len);
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_QUERY;
        cmd.p_CarAttr = Srod::Device::CAR_ATTR_CABIN_PRESSURE_CALIBRATING;
        SigCarCmd(cmd, nullptr, 0);
        break;
    }
    case ENM_CALIBRATION_LIFT:
    {
        SetCalibrationData(m_CarCalib.LiftPressure.mutable_attribute()->mutable_lifter_pressure_calibrating(), p_data);
        stCarCmd cmd;
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_SET;
        cmd.p_CarAttr = Srod::Device::CAR_ATTR_LIFTER_PRESSURE_CALIBRATING;
        m_CarCalib.LiftPressure.set_op(Srod::Device::OP_SET);
        m_CarCalib.LiftPressure.set_type(Srod::Device::CAR_ATTR_LIFTER_PRESSURE_CALIBRATING);
        len = m_CarCalib.LiftPressure.ByteSizeLong();
        m_CarCalib.LiftPressure.SerializeToArray(buf, 1024);
        SigCarCmd(cmd, buf, len);
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_QUERY;
        cmd.p_CarAttr = Srod::Device::CAR_ATTR_LIFTER_PRESSURE_CALIBRATING;
        SigCarCmd(cmd, nullptr, 0);
        break;
    }
    case ENM_CALIBRATION_PITCH:
    {
        SetCalibrationData(m_CarCalib.PitchAngle.mutable_attribute()->mutable_pitch_calibrating(), p_data);
        stCarCmd cmd;
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_SET;
        cmd.p_CarAttr = Srod::Device::CAR_ATTR_PITCH_CALIBRATING;
        m_CarCalib.PitchAngle.set_op(Srod::Device::OP_SET);
        m_CarCalib.PitchAngle.set_type(Srod::Device::CAR_ATTR_PITCH_CALIBRATING);
        len = m_CarCalib.PitchAngle.ByteSizeLong();
        m_CarCalib.PitchAngle.SerializeToArray(buf, 1024);
        SigCarCmd(cmd, buf, len);
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_QUERY;
        cmd.p_CarAttr = Srod::Device::CAR_ATTR_PITCH_CALIBRATING;
        SigCarCmd(cmd, nullptr, 0);
        break;
    }
    case ENM_CALIBRATION_ROLL:
    {
        SetCalibrationData(m_CarCalib.RollAngle.mutable_attribute()->mutable_roll_calibrating(), p_data);
        stCarCmd cmd;
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_SET;
        cmd.p_CarAttr = Srod::Device::CAR_ATTR_ROLL_CALIBRATING;
        m_CarCalib.RollAngle.set_op(Srod::Device::OP_SET);
        m_CarCalib.RollAngle.set_type(Srod::Device::CAR_ATTR_ROLL_CALIBRATING);
        len = m_CarCalib.RollAngle.ByteSizeLong();
        m_CarCalib.RollAngle.SerializeToArray(buf, 1024);
        SigCarCmd(cmd, buf, len);
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_QUERY;
        cmd.p_CarAttr = Srod::Device::CAR_ATTR_ROLL_CALIBRATING;
        SigCarCmd(cmd, nullptr, 0);
        break;
    }
    case ENM_CALIBRATION_HEIGHT:
    {
        SetCalibrationData(m_CarCalib.Height.mutable_attribute()->mutable_lifter_height_calibrating(), p_data);
        stCarCmd cmd;
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_SET;
        cmd.p_CarAttr = Srod::Device::CAR_ATTR_LIFTER_HEIGHT_CALIBRATING;
        m_CarCalib.Height.set_op(Srod::Device::OP_SET);
        m_CarCalib.Height.set_type(Srod::Device::CAR_ATTR_LIFTER_HEIGHT_CALIBRATING);
        len = m_CarCalib.Height.ByteSizeLong();
        m_CarCalib.Height.SerializeToArray(buf, 1024);
        SigCarCmd(cmd, buf, len);
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_QUERY;
        cmd.p_CarAttr = Srod::Device::CAR_ATTR_LIFTER_HEIGHT_CALIBRATING;
        SigCarCmd(cmd, nullptr, 0);
        break;
    }
    case ENM_CALIBRATION_PTZ:
    {
        SetCalibrationData(m_PtzCalib.mutable_attribute()->mutable_pressure_calibrating(), p_data);
        stPtzCmd cmd;
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_SET;
        cmd.p_PtzAttr = Srod::Device::PTZ_ATTR_PRESSURE_CALIBRATING;
        m_PtzCalib.set_op(Srod::Device::OP_SET);
        m_PtzCalib.set_type(Srod::Device::PTZ_ATTR_PRESSURE_CALIBRATING);
        len = m_PtzCalib.ByteSizeLong();
        m_PtzCalib.SerializeToArray(buf, 1024);
        SigPtzCmd(cmd, buf, len);
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_QUERY;
        cmd.p_PtzAttr = Srod::Device::PTZ_ATTR_PRESSURE_CALIBRATING;
        SigPtzCmd(cmd, nullptr, 0);
        break;
    }
    }
}

void MainWindow::SlotRecordStatus(int p_status, int p_error)
{
    if (p_error != 0)
    {
        m_WarningDialog->SetTitle(tr("录像"));
        m_WarningDialog->SetBody(tr("录像异常!"));
        m_WarningDialog->exec();
        m_recordwidget->hide();
        ui->RecordBtn->setStyleSheet("#RecordBtn{border-image: url(:/ImageResources/homepage/home-record1.png);}");
        ui->RecordBtn->setText(tr("\n\n录像   "));
        ui->RecordBtn->setChecked(false);
        m_nRecordStatus = Srod::PipeVideo::RECORD_IDLE;
        return;
    }
    m_recordwidget->hide();
    m_nRecordStatus = p_status;
    if (m_nRecordStatus == Srod::PipeVideo::RECORD_ING && p_error == Srod::Error::SROD_ERR_SUCCESS)
    {
        //录像状态成功，开启录像计时
        if(!m_recordwidget)
        {
            m_recordwidget = new recordwidget(this);
        }
        m_recordwidget->move(253,95);
        m_recordwidget->startRecord();
        m_recordwidget->show();
        ui->RecordBtn->setStyleSheet("#RecordBtn{border-image: url(:/ImageResources/homepage/home-record2.png);}");
        ui->RecordBtn->setChecked(true);
        ui->RecordBtn->setText(tr("\n\n停止录像   "));
        startRecordPos = true;
        isFirst = true;
    }
    else if (m_nRecordStatus == Srod::PipeVideo::RECORD_IDLE && p_error == Srod::Error::SROD_ERR_SUCCESS)
    {
        //录像停止
        if(!m_recordwidget)
        {
            m_recordwidget = new recordwidget(this);
        }
        m_recordwidget->stopRecord();
        m_recordwidget->hide();
        ui->RecordBtn->setStyleSheet("#RecordBtn{border-image: url(:/ImageResources/homepage/home-record1.png);}");
        ui->RecordBtn->setText(tr("\n\n录像   "));
        ui->RecordBtn->setChecked(false);
        startRecordPos = false;
    }
}

void MainWindow::SlotDeviceTimeout()
{
    int Cablecar, car, ptz;
    Cablecar = car = ptz = 0;
    if ((m_DeviceRet & 0x01) > 0)
        Cablecar = SROD_PV_OpenDevice(1);
    if ((m_DeviceRet & 0x02) > 0)
        car = SROD_PV_OpenDevice(2);
    if ((m_DeviceRet & 0x04) > 0)
        ptz = SROD_PV_OpenDevice(3);
    m_DeviceRet = 0;
    if ((Cablecar & 0x01) != 0)
    {
        m_DeviceRet |= 0x01;
        ui->WarningText3->setText(tr("收线车连接中...; "));
    }
    else
    {
        ui->WarningText3->clear();
        GetDeviceVer(1);
        SROD_PV_GetDeviceAttribute(1);
        if (!m_CableCarThread->isRunning())
        {
            m_CableCarThread->start();
            SROD_PV_SetDeviceCallback(0, CablecarCallback, this);
            ui->TakeupBtn->setChecked(true);
            on_TakeupBtn_clicked(true);
        }
    }
    if ((car & 0x02) != 0)
    {
        m_DeviceRet |= 0x02;
        ui->WarningText2->setText(tr("小车连接中...; "));
    }
    else
    {
        ui->WarningText2->clear();
        GetDeviceVer(2);
        SROD_PV_GetDeviceAttribute(2);
        if (!m_CarThread->isRunning())
        {
            m_CarThread->start();
            SROD_PV_SetDeviceCallback(1, CarCallback, this);
            ui->CarSwitch->setChecked(true);
            on_CarSwitch_clicked(true);
        }
    }
    if ((ptz & 0x04) != 0)
    {
        m_DeviceRet |= 0x04;
        ui->WarningText1->setText(tr("云台连接中...; "));
    }
    else
    {
        ui->WarningText1->clear();
        GetDeviceVer(3);
        SROD_PV_GetDeviceAttribute(3);
        if (!m_PtzThread->isRunning())
        {
            m_PtzThread->start();
            SROD_PV_SetDeviceCallback(2, PtzCallback, this);
            ui->RollSwitch->setChecked(true);
            on_RollSwitch_clicked(true);
        }
    }
    if (m_DeviceRet == Srod::Error::SROD_ERR_SUCCESS)
    {
        m_DeviceTimer = false;
//        if(m_VerityTimer.)
//        m_VerityTimer.setInterval(1000);
//        connect(&m_VerityTimer, &QTimer::timeout, this, &MainWindow::SlotVerityTimer);
//        m_VerityTimer.start();
    }
}

void MainWindow::SlotSnapshotStatus(int p_ret)
{
    QString text;
    if (p_ret == 0)
        text = tr("截图成功");
    else
        text = tr("截图失败");
    m_WarningDialog->SetTitle(tr("截图"));
    m_WarningDialog->SetBody(text);
    m_WarningDialog->exec();
}

void MainWindow::GetDeviceVer(int p_type)
{
    if(p_type == 1 || p_type == 0)
    {
        stCableCarCmd cmd;
        cmd.p_CmdType = CmdType::ENM_CMDTYPE_QUERY;
        cmd.p_CableCarAttr = Srod::Device::CABLE_CAR_ATTR_SOFT_VERSION;
        emit SigCableCarCmd(cmd, nullptr, 0);
    }
    if(p_type == 2 || p_type == 0)
    {
        stCarCmd cmd1;
        cmd1.p_CmdType = CmdType::ENM_CMDTYPE_QUERY;
        cmd1.p_CarAttr = Srod::Device::CAR_ATTR_SOFT_VERSION_TOP;
        emit SigCarCmd(cmd1, nullptr, 0);

        stCarCmd cmd11;
        cmd11.p_CmdType = CmdType::ENM_CMDTYPE_QUERY;
        cmd11.p_CarAttr = Srod::Device::CAR_ATTR_SOFT_VERSION_LOW;
        emit SigCarCmd(cmd11, nullptr, 0);
    }
    if(p_type == 3 || p_type == 0)
    {
        stPtzCmd cmd2;
        cmd2.p_CmdType = CmdType::ENM_CMDTYPE_QUERY;
        cmd2.p_PtzAttr = Srod::Device::PTZ_ATTR_SOFT_VERSION;
        emit SigPtzCmd(cmd2, nullptr, 0);
    }

}

void MainWindow::GetCurrentUnit(std::string p_distance, std::string p_speed)
{
    if(p_distance == "meter" && p_speed == "second")
        m_CurrentUnit = 0;
    else if(p_distance == "foot" && p_speed == "second")
        m_CurrentUnit = 1;
    else if(p_distance == "meter" && p_speed == "minute")
        m_CurrentUnit = 2;
    else if(p_distance == "foot" && p_speed == "minute")
        m_CurrentUnit = 3;
}

void MainWindow::GetCarCalib(int p_type)
{
    int length = 1024;
    char buf[1024] = { 0 };
    int size = 0;
    Srod::Device::CarAttributeParam carParam;
    carParam.set_op(Srod::Device::OP_GET);
    Srod::Device::CAR_ATTRIBUTE type;
    if(p_type == ENM_CALIBRATION_TOP)
        type = Srod::Device::CAR_ATTR_PRESSURE_CALIBRATING;
    else if(p_type == ENM_CALIBRATION_PITCH)
        type = Srod::Device::CAR_ATTR_PITCH_CALIBRATING;
    else if(p_type == ENM_CALIBRATION_ROLL)
        type = Srod::Device::CAR_ATTR_ROLL_CALIBRATING;
    else if(p_type == ENM_CALIBRATION_HEIGHT)
        type = Srod::Device::CAR_ATTR_LIFTER_HEIGHT_CALIBRATING;
    else if(p_type == ENM_CALIBRATION_DOWN)
        type = Srod::Device::CAR_ATTR_CABIN_PRESSURE_CALIBRATING;
    else
        return;
    carParam.set_type(type);
    size = carParam.ByteSizeLong();
    carParam.SerializeToArray(buf, length);
    SROD_PV_CarAttribute(buf, size, nullptr, 0);
}

bool MainWindow::CheckRecordState()
{
    if (m_nRecordStatus == Srod::PipeVideo::RECORD_ING)
    {
        m_WarningDialog->SetTitle(tr("提示"));
        m_WarningDialog->SetBody(tr("此功能无法在录像过程中使用"));
        m_WarningDialog->exec();
        return true;
    }
    return false;
}

void MainWindow::StartHandle()
{
    /** 启动手柄控制 **/

    if(m_CJoystick==nullptr)
        m_CJoystick = new CJoystick(1, 0);

    connect(m_CJoystick, SIGNAL(sig_connected()), this, SLOT(joystick_connected_slot()));
    connect(m_CJoystick, SIGNAL(sig_disconnected()), this, SLOT(joystick_disconnected_slot()));


    connect(m_CJoystick, SIGNAL(sig_key(QString,int,int,int)), this, SLOT(joystick_key_slot(QString,int,int,int)));
    // bool enabled = globalCfg->joystickEnabled();
    //  if(enabled)
    //  {
    //   int nJoystickType = globalCfg->joystickselectConboBox();
    //   GlobalSettingDialog dia;

    QString settings = m_SystemCfg.joyhandle().c_str();;

    //无线游戏手柄
    QList<int> id;
    JoystickSettingDialog *dialog = new JoystickSettingDialog(settings);

    // 获取手柄映射表，用于后续手柄信号返回处理。
    customKeys = dialog->createMapKeys();

    // 获取手柄VID、PID，并启动
    id = dialog->vidAndPid();
    delete dialog;
    if(m_CJoystick!=nullptr && id.size() == 2)
    {
        m_CJoystick->start(id.at(0), id.at(1));
    }

}

int MainWindow::GetCarCalibOld(int p_type)
{
    char strCfg[64] = {0};
    bool ret1 =  SROD_PV_GetCalib(p_type,strCfg, 64);
    Srod::Device::CalibratingParam param;
    int  ret = PBSerializer<Srod::Device::CalibratingParam>::ParseFromArray(param, strCfg, 64);

    m_SettingObj->SetCalibrationOld(param,p_type);
    return ret;
}

void MainWindow::SlotDisConnectJoy(bool flag)
{
    if(flag)
    {
        if(m_Joystick != nullptr)
        {
            m_Joystick->SlotUninitJoystick();
        }
        //        if (m_JoystickThread != nullptr)
        //        {
        //            m_JoystickThread->quit();
        //            m_JoystickThread->wait();
        //        }
    }
}

void MainWindow::SlotRevTestExe()
{
    // 通信数据追加
    QByteArray data = m_process->readAllStandardOutput();

    int pos = QString::fromLocal8Bit(data).lastIndexOf("_");
    int  value = QString::fromLocal8Bit(data).right(QString::fromLocal8Bit(data).size() - pos -1).toInt();
    // on_FocusAutoBtn_clicked(false);
    switch(value)
    {
    case 55 :
        //机头上扬
        m_PtzVal[0] = (char)0x20;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_UP, 1);
        ui->lineEdit->setText("机头上扬");
        m_lastStep = 55;
        break;
    case 54:
        //机头俯仰
        m_PtzVal[0] = (char)0x10;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_DOWN, 1);
        ui->lineEdit->setText("机头俯仰");
        m_lastStep = 54;
        break;
    case 49 :
        //机头左旋
        m_PtzVal[0] = (char)0x08;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_LEFT, 1);
        ui->lineEdit->setText("机头左旋");
        m_lastStep = 49;
        break;
    case 58:
        //机头右旋
        m_PtzVal[0] = (char)0x04;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_RIGHT, 1);
        ui->lineEdit->setText("机头右旋");
        m_lastStep = 58;
        sleep();
        ui->FocusAutoBtn->setChecked(false);
        m_PtzVal[0] = (char)0x05;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_MANUAL, 1);
        m_FocusSkip = 1;

        break;
    case 57 :
        //机头聚焦+
        //  m_PtzVal[0] = (char)0x05;
        //  BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_MANUAL, 1);

        m_PtzVal[0] = (char)0x06;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_FAR, 1);
        ui->lineEdit->setText("机头聚焦+");
        m_lastStep = 57;
        break;
    case 60:
        //机头聚焦-
        //   m_PtzVal[0] = (char)0x05;
        //   BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_MANUAL, 1);

        m_PtzVal[0] = (char)0x07;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_NEAR, 1);
        ui->lineEdit->setText("机头聚焦-");
        m_lastStep = 60;
        break;
    case 51 :
        //自动聚焦
        m_PtzVal[0] = (char)0x04;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_AUTO, 1);
        ui->lineEdit->setText("自动聚焦");
        m_lastStep = 51;
        break;
    case 53:
        //激光测宽
        m_PtzVal[0] = (char)0x01;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_LASER_ON, 1);
        ui->lineEdit->setText("激光测宽");
        m_lastStep = 53;
        break;
    case 56 :
        //一键90
        m_PtzVal[0] = (char)0;
        m_PtzVal[1] = (char)90;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_SET_VANGLE, 2);
        ui->lineEdit->setText("一键90");
        m_lastStep = 56;
        break;
    case 48:
        //环扫
        m_PtzVal[0] = (char)0x02;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_ROTATE360, 1);
        ui->lineEdit->setText("环扫");
        m_lastStep = 48;
        break;
    case 50 :
        //机头变倍+
        m_PtzVal[0] = (char)0x01;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_ZOOM_IN, 1);
        ui->lineEdit->setText("机头变倍+");
        m_lastStep = 50;
        break;
    case 59:
        //机头变倍-
        m_PtzVal[0] = (char)0x02;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_ZOOM_OUT, 1);
        ui->lineEdit->setText("机头变倍-");
        m_lastStep = 59;
        break;
    case 52:
        //机头复位
        m_PtzVal[0] = (char)0x01;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_RESET, 1);
        ui->lineEdit->setText("机头复位");
        m_lastStep = 52;
        break;
    case 200:
        m_PtzVal[0] = 0;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_STOP, 1);
        break;
    case 201:
        m_PtzVal[0] = (char)0x03;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_STOP, 1);
        break;
    case 202:
        m_PtzVal[0] = 0;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_LASER_OFF, 1);
        break;
    case 203:
        m_PtzVal[0] = (char)0x05;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_MANUAL, 1);
        break;
    case 204:
        m_PtzVal[0] = (char)0x00;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_ZOOM_STOP, 1);
        break;
    case 205:
        m_CarVal[0] = 0;
        BuildCarCtrl(Srod::Device::CAR_CTRL_ILFTER_STOP, 1);
        break;
    case 206:
        if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
            m_CarAction = 0;
        m_CarVal[0] = 0;
        m_CarVal[1] = 0;
        BuildCarCtrl(Srod::Device::CAR_CTRL_MOVE_STOP, 2);
        m_CableCarVal[0] = (char)0;
        m_CableCarVal[1] = (char)0;
        BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_MOVE_STOP, 2);
        break;
    case 207:
        on_RecordBtn_clicked(false);
        break;
    case 89 :
        //主光+
        on_MainLightAddBtn_clicked();
        ui->lineEdit->setText("主光+");
        break;
    case 91:
        //主光-
        on_MainLightSubBtn_clicked();
        ui->lineEdit->setText("主光-");
        break;
    case 92 :
        //辅光+
        on_AssistLightAddBtn_clicked();
        ui->lineEdit->setText("辅光+");
        break;
    case 88:
        //辅光-
        on_AssistLightSubBtn_clicked();
        ui->lineEdit->setText("辅光-");
        break;
    case 87 :
        //主光+
        //  on_MainLightAddBtn_clicked();
        //  ui->lineEdit->setText("主光+");
        break;
    case 94:
        //主光-
        // on_MainLightSubBtn_clicked();
        break;
    case 72 :
        //辅光+
        on_BackLightAddBtn_clicked();
        ui->lineEdit->setText("后光+");
        break;
    case 90:
        //辅光-
        on_BackLightSubBtn_clicked();
        ui->lineEdit->setText("后光-");
        break;
    case 95 :
        //升
        m_CarVal[0] = (char)0x02;
        BuildCarCtrl(Srod::Device::CAR_CTRL_ILFTER_UP, 1);
        ui->lineEdit->setText("升");
        break;
    case 96:
        //降
        m_CarVal[0] = (char)0x01;
        BuildCarCtrl(Srod::Device::CAR_CTRL_ILFTER_DOWN, 1);
        ui->lineEdit->setText("降");
        break;
    case 100 :
        //左转
        on_CarLeftBtn_pressed();
        ui->lineEdit->setText("左转");
        break;
    case 101:
        //右转
        on_CarRightBtn_pressed();     
        ui->lineEdit->setText("右转");
        break;
    case  98 :
        //左转
        on_CarForwardBtn_pressed();
        ui->lineEdit->setText("前进");
        break;
    case  97:
        //右转
        on_CarBackBtn_pressed();
        ui->lineEdit->setText("后退");
        break;
    case 104 :
    {
        QString path = m_SystemCfg.data_dir().c_str();
        QDir rootdir(path+"/"+m_SettingObj->GetNameRule());
        if (!rootdir.exists())
        {
            bool ismkdir = QDir().mkdir(path+"/"+m_SettingObj->GetNameRule());
        }
        path += "\\";
        QString fileName =  m_SettingObj->GetNameRule() + QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
        QString imageName = m_SettingObj->GetNameRule() + QDateTime::currentDateTime().toString("yyyyMMddhhmmss")
                + "." + m_SystemCfg.image_format().c_str();

        path = rootdir.path() +"/"+ fileName;
        //直接截图此时新建文件夹，把照片放在新建文件夹里面
        QDir rootdir1(path);
        if (!rootdir1.exists())
        {
            bool ismkdir1 = QDir().mkdir(path);
        }
        path = path + "/" + imageName;
        ui->lineEdit->setText("截图");
        if(isF_CurrentVideo)
        {
            emit SigSnapshotF(path, false);
        }
        else
        {
            emit SigSnapshotR(path, false);
        }
        break;
    }
    case  102 :
        //录像
        on_RecordBtn_clicked(true);
        ui->lineEdit->setText("录像");
        break;
    case 10086:
        //结束进程
        if(m_process)
        {
            m_process->kill();
            // 等待进程退出
            m_process->waitForFinished();
        }
         on_PtzResetBtn_clicked();
         on_CarStopBtn_clicked();
        break;
    default:
        break;
    }
}

void MainWindow::joystick_connected_slot()
{

}

void MainWindow::joystick_disconnected_slot()
{

}

void MainWindow::joystick_key_slot(QString key, int val1, int val2, int val3)
{
    Q_UNUSED(val3);
    static bool isfront = true;
    // 基本框架
    QString value = customKeys.value(key, "----");
    if(value == QString("----")){
        return;
    }
    if(value == tr("复位回中"))
    {
        //  if(pleaseChange2FrontChannelThenContinue()){
        //   return;
        //  }
        emit ui->PtzResetBtn->clicked();
        //        if(val1 == 1){
        //            if(ui->PtzResetBtn->isEnabled()){
        //                emit ui->PtzResetBtn->pressed();
        //            }
        //        }
        return;
    }
    else if(value == tr("变焦-大"))
    {
        // if(pleaseChange2FrontChannelThenContinue()){
        //  return;
        //  }
        if(val1 == 0){
            if(ui->ZoomPlusBtn->isEnabled()){
                emit ui->ZoomPlusBtn->released();
            }
        }else if(val1 == 1){
            if(ui->ZoomPlusBtn->isEnabled()){
                emit ui->ZoomPlusBtn->pressed();
            }
        }
        return;
    }
    else if(value == tr("变焦-小"))
    {
        //    if(pleaseChange2FrontChannelThenContinue()){
        //      return;
        //   }
        if(val1 == 0){
            if(ui->ZoomSubBtn->isEnabled()){
                emit ui->ZoomSubBtn->released();
            }
        }else if(val1 == 1){
            if(ui->ZoomSubBtn->isEnabled()){
                emit ui->ZoomSubBtn->pressed();
            }
        }
        return;
    }
    else if(value == tr("自动/手动 聚焦"))
    {
        //  if(pleaseChange2FrontChannelThenContinue())
        //  {
        //      return;
        //   }
        if(val1 == 1)
        {
            if(ui->FocusAutoBtn->isEnabled())
            {
                if(ui->FocusAutoBtn->isChecked())
                    on_FocusAutoBtn_clicked(false);
                else
                    on_FocusAutoBtn_clicked(true);
            }
        }
        return;
    }
    else if(value == tr("聚焦-远"))
    {
        //  if(pleaseChange2FrontChannelThenContinue()){
        //   return;
        //   }
        if(val1 == 0){
            if(ui->FocusAddBtn->isEnabled()){
                emit ui->FocusAddBtn->released();
            }
        }else if(val1 == 1){
            if(ui->FocusAddBtn->isEnabled()){
                emit ui->FocusAddBtn->pressed();
            }
        }
        return;
    }
    else if(value == tr("聚焦-近"))
    {
        // if(pleaseChange2FrontChannelThenContinue()){
        //   return;
        //  }
        if(val1 == 0){
            if(ui->FocusSubBtn->isEnabled()){
                emit ui->FocusSubBtn->released();
            }
        }else if(val1 == 1){
            if(ui->FocusSubBtn->isEnabled()){
                emit ui->FocusSubBtn->pressed();
            }
        }
        return;
    }
    else if(value == tr("前/后视 切换"))
    {
        if(val1 == 1)
        {
            if(isfront)
            {
                on_CameraSwitchBtn_clicked(true);
                isfront = !isfront;
            }
            else
            {
                on_CameraSwitchBtn_clicked(false);
                isfront = !isfront;
            }
        }
        return;
    }
    else if(value == tr("除雾"))
    {
        if(val1 == 1){
            if(ui->DefogBtn->isChecked()){
                if(ui->DefogBtn->isEnabled()){
                    emit ui->DefogBtn->clicked(true);
                }
            }else if(ui->DefogBtn->isChecked()){
                if(ui->DefogBtn->isEnabled()){
                    emit ui->DefogBtn->clicked(true);
                }
            }
        }
        return;
    }
    else if(value == tr("主光+/后光+"))
    {
        if(!ui->CameraSwitchBtn->isChecked())
        {
            if(val1 == 1)
                emit  ui->MainLightAddBtn->clicked();
        }
        else
        {
            if(val1 == 1)
                emit  ui->BackLightAddBtn->clicked();
        }
        return;
    }
    else if(value == tr("主光-/后光-"))
    {
        if(!ui->CameraSwitchBtn->isChecked())
        {
            if(val1 == 1)
                emit  ui->MainLightSubBtn->clicked();
        }
        else
        {
            if(val1 == 1)
                emit  ui->BackLightSubBtn->clicked();
        }
        return;
    }
    else if(value == tr("辅光+"))
    {
        if(val1 == 1)
            emit  ui->AssistLightAddBtn->clicked();
        return;
    }
    else if(value == tr("辅光-"))
    {
        if(val1 == 1)
            emit  ui->AssistLightSubBtn->clicked();
        return;
    }
    else if(value == tr("小车停止"))
    {
        if(val1 == 1)
        {
            if(ui->CarStopBtn->isEnabled())
            {
                emit ui->CarStopBtn->pressed();
            }
        }
        return;
    }
    else if(value == tr("小车平台-升"))
    {
        if(val1 == 0)
        {
            if(ui->LiftUpBtn->isEnabled())
            {
                emit ui->LiftUpBtn->released();
            }
        }
        else if(val1 == 1)
        {
            if(ui->LiftUpBtn->isEnabled())
            {
                emit ui->LiftUpBtn->pressed();
            }
        }
        return;
    }
    else if(value == tr("小车平台-降"))
    {
        if(val1 == 0)
        {
            if(ui->LiftDownBtn->isEnabled())
            {
                emit ui->LiftDownBtn->released();
            }
        }
        else if(val1 == 1)
        {
            if(ui->LiftDownBtn->isEnabled())
            {
                emit ui->LiftDownBtn->pressed();
            }
        }
        return;
    }
    else if(value == tr("收线"))
    {
        if(val1 == 0)
        {
            if(ui->PullBtn->isEnabled())
            {
                emit ui->PullBtn->released();
            }
        }
        else if(val1 == 1)
        {
            if(ui->PullBtn->isEnabled())
            {
                emit ui->PullBtn->pressed();
            }
        }
        return;
    }
    else if(value == tr("放线"))
    {
        if(val1 == 0){
            if(ui->ReleaseBtn->isEnabled())
            {
                //emit ui->cableOutButton->released();
                on_ReleaseBtn_pressed();
            }
        }
        else if(val1 == 1)
        {
            if(ui->ReleaseBtn->isEnabled())
            {
                //emit ui->cableOutButton->pressed();
                on_ReleaseBtn_released();
            }
        }
    }else if(value == tr("运动停止"))
    {
        emit ui->CarStopBtn->clicked();
        return;
    }
    else if(value == tr("机头操控"))
    {

        /*
         *             y
         *            │0
         *            │
         *            │
         *  ─────────128 ─────────> x
         * 0          │           255
         *            │
         *            │
         *            │255
         *            V                 */
        if(abs(val1-128) > abs(val2-128))
        {
            // x轴动作
            if(val1 > 145)
            {//轴向360度;
                emit ui->PtzRightBtn->pressed();
            }
            else if(val1 < 110)
            {
                emit ui->PtzLeftBtn->pressed();
            }else
            {
                emit ui->PtzRightBtn->released();
            }
        }
        else
        {
            // y轴动作
            if(val2 > 145)
            {//半球
                //emit ptzThread->sigPtzCtrlDown(ENM_PTZ_CMD_ID_DOWN);
                emit ui->PtzDownBtn->pressed();
            }
            else if(val2 < 110)
            {
                emit ui->PtzUpBtn->pressed();
            }
            else
            {
                emit ui->PtzUpBtn->released();
            }
        }
        return;
    }
    else if(value == tr("小车操控"))
    {
        /*
         *             y
         *            │0
         *            │
         *            │
         *  ─────────128 ─────────> x
         * 0          │           255
         *            │
         *            │
         *            │255
         *            V                 */
        // 右摇杆X轴表示转向，Y轴表示前后，两者不可能同时动作；故先判断X轴与Y轴的差值哪个大即动作哪个。
        if(abs(val1 - 128) > abs(val2 - 128))
        {
            // x轴动作
            if(val1 > 147)
            {//小车右转 144
                emit ui->CarRightBtn->pressed();
            }
            else if(val1 < 108)
            {//小车左转113
                emit ui->CarLeftBtn->pressed();
            }
            else
            {//小车停止-x轴
                emit ui->CarStopBtn->pressed();
            }
        }
        else
        {
            // y轴动作
            // V1.10版已优化-7点。
            if(val2 > 147)
            {//小车后退
                emit ui->CarBackBtn->pressed();
                return;
            }
            else if(val2 < 108)
            {//小车前进
                emit ui->CarForwardBtn->pressed();
                return;
            }
            else
            {
                emit ui->CarStopBtn->pressed();
            }
        }
        return;
    }
}

void MainWindow::SlotUpdateHandle(QString strstr)
{
    // 关闭并销毁手柄控制，将连接标志设为未连接。
    if(m_CJoystick != nullptr)
    {
        delete m_CJoystick;
        m_CJoystick = nullptr;
    }
    joystick_disconnected_slot();
    // 保存配置
    /** 启动手柄控制 **/

    if(m_CJoystick==nullptr)
        m_CJoystick = new CJoystick(1, 0);
    connect(m_CJoystick, SIGNAL(sig_connected()), this, SLOT(joystick_connected_slot()));
    connect(m_CJoystick, SIGNAL(sig_disconnected()), this, SLOT(joystick_disconnected_slot()));
    connect(m_CJoystick, SIGNAL(sig_key(QString,int,int,int)), this, SLOT(joystick_key_slot(QString,int,int,int)));

    //  QString settings = m_SystemCfg.joyhandle().c_str();;

    //无线游戏手柄
    QList<int> id;
    JoystickSettingDialog *dialog = new JoystickSettingDialog(strstr);

    // 获取手柄映射表，用于后续手柄信号返回处理。
    customKeys = dialog->createMapKeys();
    // 获取手柄VID、PID，并启动
    id = dialog->vidAndPid();
    delete dialog;
    if(m_CJoystick!=nullptr && id.size() == 2)
    {
        m_CJoystick->start(id.at(0), id.at(1));
    }

}

void MainWindow::SlotEleCmd(Srod::Device::CABLE_CAR_CTRL p_CmdType, char *p_Value, int p_Len)
{
    memcpy(m_CableCarVal,p_Value,64);
    BuildCableCarCtrl(p_CmdType,p_Len);
}

void MainWindow::SlotQueryCmd(int type)
{
    SROD_PV_GetDeviceAttribute(type);
}

void MainWindow::SlotCarBack()
{
    m_CarVal[0] = (char)0x02;
    m_CarVal[1] = (char)m_nCarGear;
    BuildCarCtrl(Srod::Device::CAR_CTRL_MOVE_BACKWARD, 2);
}

void MainWindow::SlotJoystick(int p_type, QString p_serial, int baud)
{
    if(m_Joystick == nullptr)
        return;
    if(p_type == 2)
    {

    }
    m_Joystick->SlotChangePort(p_type, p_serial, baud);
    if(m_SettingObj->CheckCom(p_serial, baud))
    {
        m_Joystick->SetSerial(p_serial, baud);
        m_JoystickThread->start();
        emit SigInitJoystick();
    }
    if(p_type == 1)
        m_JoystickTimer = true;
    else
        m_JoystickTimer = false;
}

void MainWindow::SlotJoystickCmd(int p_type, QByteArray p_data)
{
    switch (p_type)
    {
    case Srod::Device::JOYSTICK_CMD_CAR_MOVE:
    {
        if(p_data.at(0) == 0)
            on_CarStopBtn_clicked();
        else if(p_data.at(0) == 1)
            on_CarForwardBtn_pressed();
        else if(p_data.at(0) == 2)
            ui->CarBackBtn->pressed();
        else if(p_data.at(0) == 3)
            ui->CarLeftBtn->pressed();
        else if(p_data.at(0) == 4)
            ui->CarRightBtn->pressed();
        else if(p_data.at(0) == 5)
        {
            m_CarVal[0] = (char)5;
            m_CarVal[1] = m_nCarGear;
            BuildCarCtrl(Srod::Device::CAR_CTRL_MOVE_AUTO, 2);
        }
        else if(p_data.at(0) == 6)
        {
            m_CarVal[0] = char(6);
            m_CarVal[1] = m_nCarGear;
            BuildCarCtrl(Srod::Device::CAR_CTRL_MOVE_AUTO, 2);
        }
        break;
    }
    case Srod::Device::JOYSTICK_CMD_CAR_GEAR:
    {
        int gear = p_data.at(0) * 11;
        if(m_bCarGear)
            ui->CarGearSlider->setValue(gear);
        else
            m_nCarGear = p_data.at(0);
        break;
    }
    case Srod::Device::JOYSTICK_CMD_CAR_TURN:
    {
        int gear = p_data.at(0) * 11;
        if(!m_bCarGear)
            ui->CarGearSlider->setValue(gear);
        else
            m_nTurnGear = p_data.at(0);
        break;
    }
    case Srod::Device::JOYSTICK_CMD_CAR_LIFT:
    {
        if(p_data.at(0) == 0)
        {
            on_LiftUpBtn_released();
            on_LiftDownBtn_released();
        }
        else if(p_data.at(0) == 1)
            on_LiftDownBtn_pressed();
        else if(p_data.at(0) == 2)
            on_LiftUpBtn_pressed();
        break;
    }
    case Srod::Device::JOYSTICK_CMD_CAR_AUTOTAKEUP:
    {

        break;
    }
    case Srod::Device::JOYSTICK_CMD_CAR_BACKLIGHT:
    {
        if(p_data.at(0) == 0 || p_data.at(0) == 1)
            ui->BackLightSlider->setValue(p_data.at(0));
        else
            ui->BackLightSlider->setValue(p_data.at(0) * 11 - 10);
        break;
    }
    case Srod::Device::JOYSTICK_CMD_CAR_SUBLIGHT:
    {
        break;
    }
    case Srod::Device::JOYSTICK_CMD_CABLE_POWER:
    {
        if(p_data.at(0) == 0)
        {
            ui->PowerBtn->setChecked(true);
            on_PowerBtn_clicked(true);
        }
        else if(p_data.at(0) == 1)
        {
            ui->PowerBtn->setChecked(false);
            on_PowerBtn_clicked(false);
        }
        break;
    }
    case Srod::Device::JOYSTICK_CMD_CABLE_CLEAR_METER:
    {
        on_DistanceClearBtn_clicked();
        break;
    }
    case Srod::Device::JOYSTICK_CMD_CABLE_TAKEUP:
    {
        if(p_data.at(0) == 0)
        {
            ui->PullBtn->released();
            ui->ReleaseBtn->released();
        }
        else if(p_data.at(0) == 1)
            ui->ReleaseBtn->pressed();
        else if(p_data.at(0) == 2)
            ui->PullBtn->pressed();
        break;
    }
    case Srod::Device::JOYSTICK_CMD_CABLE_MOVE:
    {

        break;
    }
    case Srod::Device::JOYSTICK_CMD_CABLE_AUTOTAKEUP:
    {
        if(p_data.at(0) == 0)
        {
            ui->TakeupBtn->setChecked(true);
            on_TakeupBtn_clicked(true);
        }
        else if(p_data.at(0) == 0)
        {
            ui->TakeupAutoBtn->setChecked(true);
            on_TakeupAutoBtn_clicked(true);
        }
        break;
    }
    case Srod::Device::JOYSTICK_CMD_CABLE_AUTOTAKEUPGEAR:
    {
        ui->TakeupAutoSlider->setValue(p_data.at(0));
        break;
    }
    case Srod::Device::JOYSTICK_CMD_PTZ_MOVE:
    {
        if(p_data.at(0) == 0)
            emit ui->PtzUpBtn->released();
        else if(p_data.at(0) == 1)
            on_PtzResetBtn_clicked();
        else if(p_data.at(0) == 2)
            on_Turn360Btn_pressed();
        else if(p_data.at(0) == 4)
            emit ui->PtzRightBtn->pressed();
        else if(p_data.at(0) == 8)
            emit ui->PtzLeftBtn->pressed();
        else if(p_data.at(0) == 0x10)
            emit ui->PtzDownBtn->pressed();
        else if(p_data.at(0) == 0x20)
            emit ui->PtzUpBtn->pressed();
        else if(p_data.at(0) == (char)0x80)
        {
            on_Turn360Btn_released();
        }
        break;
    }
    case Srod::Device::JOYSTICK_CMD_PTZ_SETCENTER:
    {
        SlotCalibrationCtrl(ENM_CALIBRATION_PTZCENTER);
        break;
    }
    case Srod::Device::JOYSTICK_CMD_PTZ_SETVANGLE:
    {

        break;
    }
    case Srod::Device::JOYSTICK_CMD_PTZ_SETHANGLE:
    {

        break;
    }
    case Srod::Device::JOYSTICK_CMD_PTZ_SETVSPEED:
    {
        //ui->PtzGearSlider->setValue(p_data.at(0));
        break;
    }
    case Srod::Device::JOYSTICK_CMD_PTZ_SETHSPEED:
    {
        break;
    }
    case Srod::Device::JOYSTICK_CMD_PTZ_ZOOM:
    {
        if(m_DeviceType == "Digital" )
        {
            if(p_data.at(0) == 0)
            {
                emit ui->ZoomPlusBtn->released();
                emit ui->ZoomSubBtn->released();
            }
            else if(p_data.at(0) == 1)
                emit ui->ZoomPlusBtn->pressed();
            else if(p_data.at(0) == 2)
                emit ui->ZoomSubBtn->pressed();
        }
        else
        {
            static int flag = 0;
            static int flag1 = 0;
            if(p_data.at(0) == 0)
            {
                if(flag == 2)
                {
                    emit ui->ZoomPlusBtn->released();
                    emit ui->ZoomSubBtn->released();
                    flag = 0;
                    flag1 = 0;
                }
            }
            else if(p_data.at(0) == 1)
            {
                if(flag != 0)
                    break;
                if(flag == 0)
                {
                    emit ui->ZoomPlusBtn->pressed();
                    flag = 1;
                }
                QTime time;
                time.start();
                while(time.elapsed() < 500 && flag == 1)             //等待时间流逝50ms
                {
                    // flag = 2;
                    QCoreApplication::processEvents();   //处理事件
                }
                flag = 2;
            }
            else if(p_data.at(0) == 2)
            {
                if(flag1 !=0)
                    break;
                if(flag1 == 0)
                {
                    emit ui->ZoomSubBtn->pressed();
                    flag1 = 1;
                }
                QTime time;
                time.start();
                while(time.elapsed() < 500 && flag1 == 1)             //等待时间流逝50ms
                {
                    //  flag1 = 2;
                    QCoreApplication::processEvents();   //处理事件
                }
                flag = 2;
            }
        }
        break;
    }
    case Srod::Device::JOYSTICK_CMD_PTZ_FOUCS:
    {
        if(m_DeviceType == "Digital" )
        {
            if(p_data.at(0) == 3)
            {
                emit ui->FocusSubBtn->released();
                emit ui->FocusAddBtn->released();
            }
            else if(p_data.at(0) == 4)
            {
                ui->FocusAutoBtn->setChecked(true);
                on_FocusAutoBtn_clicked(true);
            }
            else if(p_data.at(0) == 5)
            {
                ui->FocusAutoBtn->setChecked(false);
                on_FocusAutoBtn_clicked(false);
            }
            else if(p_data.at(0) == 6)
            {
                emit ui->FocusAddBtn->pressed();
            }
            else if(p_data.at(0) == 7)
            {
                emit ui->FocusSubBtn->pressed();
            }
        }
        else
        {
            if(p_data.at(0) == 3)
            {
                static int flag = 0;
                if(flag == 0)
                {
                    emit ui->FocusSubBtn->released();
                    emit ui->FocusAddBtn->released();
                    flag = 1;
                }
                QTime time;
                time.start();
                while(time.elapsed() < 100 && flag == 1)             //等待时间流逝50ms
                {
                    QCoreApplication::processEvents();   //处理事件
                    flag = 0;
                    break;
                }
            }
            else if(p_data.at(0) == 4)
            {
                ui->FocusAutoBtn->setChecked(true);
                on_FocusAutoBtn_clicked(true);
            }
            else if(p_data.at(0) == 5)
            {
                ui->FocusAutoBtn->setChecked(false);
                on_FocusAutoBtn_clicked(false);
            }
            else if(p_data.at(0) == 6)
            {
                static int flag = 0;
                if(flag == 0)
                {
                    emit ui->FocusAddBtn->pressed();
                    flag = 1;
                }
                QTime time;
                time.start();
                while(time.elapsed() < 500 && flag == 1)             //等待时间流逝50ms
                {
                    QCoreApplication::processEvents();   //处理事件
                    flag = 0;
                    break;
                }
            }
            else if(p_data.at(0) == 7)
            {
                static int flag = 0;
                if(flag == 0)
                {
                    emit ui->FocusSubBtn->pressed();
                    flag = 1;
                }
                QTime time;
                time.start();
                while(time.elapsed() < 500 && flag == 1)             //等待时间流逝50ms
                {
                    QCoreApplication::processEvents();   //处理事件
                    flag = 0;
                    break;
                }
            }
        }
        break;
    }
    case Srod::Device::JOYSTICK_CMD_PTZ_DEFOG:
    {
        if(p_data.at(0) == 0)
        {
            ui->DefogBtn->setChecked(false);
            on_DefogBtn_clicked(false);
            ui->DefogCheck->setChecked(false);
        }
        else if(p_data.at(0) == 1)
        {
            ui->DefogBtn->setChecked(true);
            on_DefogBtn_clicked(true);
            ui->DefogCheck->setChecked(true);
        }
        break;
    }
    case Srod::Device::JOYSTICK_CMD_PTZ_LASER:
    {
        if(p_data.at(0) == 0)
        {
            ui->LaserBtn->setChecked(false);
            on_LaserBtn_clicked(false);
        }
        else if(p_data.at(0) == 1)
        {
            ui->LaserBtn->setChecked(true);
            on_LaserBtn_clicked(true);
        }
        break;
    }
    case Srod::Device::JOYSTICK_CMD_PTZ_MAINLIGHT:
    {
        int gear = (uint8_t)p_data.at(0);
        if(gear == 0)
            ui->MainLightSlider->setValue(gear);
        else if(gear >= 1 && gear <= 10)
            ui->MainLightSlider->setValue(gear * 11 - 10);
        else if(gear == 0xF0)
        {
            if(m_nMainLightGear < 10)
                m_nMainLightGear += 1;
            ui->MainLightSlider->setValue(m_nMainLightGear * 11 - 10);
        }
        else if(gear == 0xFF)
        {
            if(m_nMainLightGear > 0)
                m_nMainLightGear -= 1;
            ui->MainLightSlider->setValue(m_nMainLightGear * 11 - 10);
        }
        break;
    }
    case Srod::Device::JOYSTICK_CMD_PTZ_SUBLIGHT:
    {
        int gear = (uint8_t)p_data.at(0);
        if(gear == 0)
            ui->AssistLightSlider->setValue(gear);
        else if(gear >= 1 && gear <= 10)
            ui->AssistLightSlider->setValue(gear * 11 - 10);
        else if(gear == 0xF0)
        {
            if(m_nAssistLightGear < 10)
                m_nAssistLightGear += 1;
            ui->AssistLightSlider->setValue(m_nAssistLightGear * 11 - 10);
        }
        else if(gear == 0xFF)
        {
            if(m_nAssistLightGear > 0)
                m_nAssistLightGear -= 1;
            ui->AssistLightSlider->setValue(m_nAssistLightGear * 11 - 10);
        }
        break;
    }
    case Srod::Device::JOYSTICK_CMD_SYSTEM_LANGUAGE:
    {

        break;
    }
    case Srod::Device::JOYSTICK_CMD_SYSTEM_CAMEAR:
    {
        if(p_data.at(0) == 0)
            on_CameraSwitchBtn_clicked(false);
        else if(p_data.at(0) == 1)
            on_CameraSwitchBtn_clicked(true);
        break;
    }
    case Srod::Device::JOYSTICK_CMD_SYSTEM_RECORD:
    {
        if(p_data.at(0) == 0)
        {
            ui->RecordBtn->setChecked(false);
            on_RecordBtn_clicked(false);
        }
        else if(p_data.at(0) == 1)
        {
            ui->RecordBtn->setChecked(true);
            on_RecordBtn_clicked(true);
        }
        break;
    }
    case Srod::Device::JOYSTICK_CMD_SYSTEM_SNAPSHOT:
    {
        on_SnapshotBtn_clicked();
        break;
    }
    default:
        break;
    }
}

void MainWindow::SlotJoystickInit(int p_type, int p_ret)
{
    if(p_ret != 0)
        return;
    if(p_type == Srod::Device::JOYTICK_TYPE_7133C)
    {
        emit SigStartJoystick();
        m_JoystickTimer = true;
    }
    else if(p_type == Srod::Device::JOYTICK_TYPE_CTRLBOX)
    {
        emit SigStartJoystick();
    }
}

void MainWindow::SlotJoystickChannel(int p_channel)
{
    emit SigtJoystickChannel(p_channel);
}

void MainWindow::SlotChangeJoystickRet(int p_type, int p_ret)
{
    if(p_ret == 0 && p_type == Srod::Device::JOYTICK_TYPE_7133C)
    {
        m_JoystickTimer = true;
    }
}

void MainWindow::SlotSystemTimerout()
{
    char buf[64] = {0};
    int len = 64;
    SROD_PV_GetPowerStatus(buf, &len);
    Srod::PipeVideo::PowerStatus power;
    PBSerializer<Srod::PipeVideo::PowerStatus>::ParseFromArray(power, buf, len);
    QString style("border-image: url(:/ImageResources/homepage/home-topicon-bat5.png);");
    if(power.power_flag() >= 128)
    {
        ui->HostPowerValue->setText("----");
        ui->HostPowerIcon->setStyleSheet(style);
        return;
    }
    if(power.charge() == 1)
    {
        ui->HostPowerValue->setText(tr("充电中"));
        ui->HostPowerIcon->setStyleSheet(style);
    }
    else
    {
        int value = power.power_value();
        if(value < 15)
        {
            style.replace("bat5", "bat0");
        }
        else if(value >= 15 && value < 34)
        {
            style.replace("bat5", "bat1");
        }
        else if(value >= 34 && value < 53)
        {
            style.replace("bat5", "bat2");
        }
        else if(value >= 53 && value < 72)
        {
            style.replace("bat5", "bat3");
        }
        else if(value >= 72 && value < 91)
        {
            style.replace("bat5", "bat4");
        }
        else if(value >= 91)
        {
            //style.replace("bat5", "bat0");
        }
        ui->HostPowerIcon->setStyleSheet(style);
        ui->HostPowerValue->setText(QString::number(value) + "%");
    }
}

void MainWindow::SlotCameraStatus(int p_type, bool p_state)
{
    QWidget* obj = nullptr;
    if(p_type == FRONT_CAMERA)
        obj = ui->video1;
    else
        obj = ui->video2;
    if(p_state)
    {
        obj->setUpdatesEnabled(false);
        ui->RecordBtn->setEnabled(true);
    }
    else
    {
        obj->setUpdatesEnabled(true);
        obj->update();
    }
}

void MainWindow::SlotWincanVXCtrl(void *p_data, int p_len)
{
    Srod::Device::WincanCtrlParam param;
    PBSerializer<Srod::Device::WincanCtrlParam>::ParseFromArray(param, p_data, p_len);
    if(param.type() == Srod::Device::WINCAN_CMD_DISTANCE_CLEAR)
    {
        on_DistanceClearBtn_clicked();
    }
    else if(param.type() == Srod::Device::WINCAN_CMD_DISTANCE_SET)
    {
        ui->DistanceLEdit->setText(param.params(0).c_str());
        on_MeterSetBtn_clicked();
    }
    delete[] (char*)p_data;
}

void MainWindow::SlotWincanVXTimeout()
{
    char buf[128] = {0};
    Srod::Device::WincanVXstatus status;
    //status.set_distance((m_fDistance - m_fDistanceClear + m_fDistanceSet) * 3.28);
    status.set_distance(m_printMeter * 3.28);
    status.set_speed(m_fSpeed);
    status.set_angle1(m_nPitchAngle);
    status.set_angle2(m_nRollAngle);
    status.set_angle_camera(m_PtzAngleH);
    status.set_height(m_PtzAngleV);
    //status.set_height(m_nCarHeight);  将平台高度转为径向角度
    int len = status.ByteSizeLong();
    status.SerializeToArray(buf, 128);
    emit SigWincanVXStatus(buf, len);
}

void MainWindow::SlotWincanVXStart(bool p_start, QString p_serial, int p_baud)
{
    if(p_start)
    {
        if(p_serial != m_SystemCfg.wincan_port().c_str() || p_baud != m_SystemCfg.wincan_baudrate())
        {
            m_SystemCfg.set_wincan_port(p_serial.toStdString());
            m_SystemCfg.set_wincan_baudrate(p_baud);
            char strCfg[2048] = { 0 };
            int len = 2048;
            PBSerializer<Srod::PipeVideo::PVConfig>::SerializeToArray(m_SystemCfg, strCfg, &len);
            SROD_PV_SaveConfig(strCfg, len);
        }
        m_WincanVXTimer = true;
    }
    else
        m_WincanVXTimer = false;
}

void MainWindow::SlotLanguageChange(int p_type)
{
    QString qm;
    switch(p_type)
    {
    case 0: //zh CN
        qm = "./language/PipeVideoUI_zh_CN.qm";
        break;
    case 2: // en
        qm = "./language/PipeVideoUI_en.qm";
        break;
    case 1: //zh HK
    default:
        return;
    }
    qApp->removeTranslator(m_Translator);
    m_Translator->load(qm);
    qApp->installTranslator(m_Translator);
    ui->retranslateUi(this);
}

void MainWindow::SlotThemeChange(int p_type)
{
    QString themePath;
    switch(p_type)
    {
    case Srod::PipeVideo::THEME_LIGHT:
        themePath = "./themelight.rcc";
        break;
    case Srod::PipeVideo::THEME_DARK:
        themePath = "./themedark.rcc";
        break;
    default:
        themePath = "./themelight.rcc";
        break;
    }
    if(themePath =="./themelight.rcc")
    {
        QResource::unregisterResource("./themedark.rcc");
        QResource::registerResource("./themelight.rcc");
    }
    else
    {
        QResource::unregisterResource("./themelight.rcc");
        QResource::registerResource("./themedark.rcc");
    }
    LoadStyleSheet(this, ":/uistyle/homepage/homepage.qss");
    LoadStyleSheet(m_SettingObj,":/uistyle/setting/setting.qss");
    LoadStyleSheet(m_WarningDialog,":/uistyle/other/warning.qss");
    if(m_WincanVXObj != nullptr)
        LoadStyleSheet(m_WincanVXObj,":/uistyle/other/wincanVX.qss");
}

void MainWindow::SlotPowerState(bool p_state)
{
    if (!p_state)
    {
        m_CableCarVal[0] = 0;
        BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_POWER_OFF, 1);
    }
    else
    {
        m_CableCarVal[0] = (char)0x01;
        BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_POWER_ON, 1);
    }
}

void MainWindow::SlotConncet(bool p_state, QString p_cablecar, QString p_car)
{
    if(p_state)
    {
        bool needSave = false;
        if(p_cablecar != m_SystemCfg.cable_car_com().c_str() && p_cablecar.length() > 0)
        {
            m_SystemCfg.set_cable_car_com(p_cablecar.toStdString());
            needSave = true;
        }
        if(p_car != m_SystemCfg.car_com().c_str() && p_cablecar.length() > 0)
        {
            m_SystemCfg.set_car_com(p_car.toStdString());
            needSave = true;
        }
        if(needSave)
        {
            char strCfg[2048] = { 0 };
            int len = 2048;
            PBSerializer<Srod::PipeVideo::PVConfig>::SerializeToArray(m_SystemCfg, strCfg, &len);
            SROD_PV_SaveConfig(strCfg, len);
        }
        //SROD_PV_ChangeSerial(2, p_cablecar.toStdString().c_str(), p_cablecar.length(), p_car.toStdString().c_str(), p_car.length());
        SROD_PV_OpenDevice();
        SROD_PV_SetDeviceCallback(0, CablecarCallback, this);
        SROD_PV_SetDeviceCallback(1, CarCallback, this);
        SROD_PV_SetDeviceCallback(2, PtzCallback, this);
        SROD_PV_GetDeviceAttribute(0);
    }
    else
        SROD_PV_CloseDevice();
}

void MainWindow::SlotLockOn(char *cableVal)
{
    stCableCarCmd cmd;
    cmd.p_CmdType = CmdType::ENM_CMDTYPE_CTRL;
    cmd.p_CableCarCtrl = Srod::Device::CABLE_CAR_CTRL_LOCK_ON_TIME;
    emit SigCableCarCmd(cmd, cableVal, 4);
}

void MainWindow::SlotSaveCode(QString code, QString time)
{
    m_SystemCfg.set_code(code.toStdString());
    m_SystemCfg.set_end_time(time.toStdString());
}

void MainWindow::on_CloseBtn_clicked()
{
    if (ui->RecordBtn->isChecked())
    {
        m_WarningDialog->SetTitle(tr("退出程序"));
        m_WarningDialog->SetBody(tr("请先停止录像后再退出程序!"));
        m_WarningDialog->setBtnName("exit");
        if (m_WarningDialog->exec() == QDialog::Rejected)
            return;
        else
        {
            QApplication:: quit();
        }
        return;
    }
    WarningDialog warn(this);
    warn.SetTitle(tr("退出"));
    warn.SetBody(tr("确定退出程序吗?"));


    if (warn.exec() == QDialog::Rejected)
        return;
    // QApplication:: quit();
    m_AllTimer.stop();
    m_VerityTimer.stop();
    UninitLiveVideo();
    UninitDevice();
    UninitPipeVideo();
    disconnect(m_SettingObj, &SettingDialog::SigCalibrationCtrl, this, &MainWindow::SlotCalibrationCtrl);
    disconnect(m_SettingObj, &SettingDialog::SigStartCalibration, this, &MainWindow::SlotStartCalibration);

    m_WincanVXTimer = false;
    if(m_WincanVXObj != nullptr)
    {
        delete m_WincanVXObj;
        m_WincanVXObj = nullptr;
    }
    close();
}

void MainWindow::on_PowerBtn_clicked(bool checked)
{
    if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
    {
        if (checked)
        {
            PowerDialog powerObj(m_SystemCfg.cable_car_com().c_str(), m_SystemCfg.car_com().c_str(), this);
            connect(&powerObj, &PowerDialog::CarPower, this, &MainWindow::SlotPowerState);
            connect(&powerObj, &PowerDialog::SigConnect, this, &MainWindow::SlotConncet);
            powerObj.exec();
            ui->PowerBtn->setChecked(false);
        }
    }
    else
    {
        if (checked)
        {
            m_CableCarVal[0] = 0;
            BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_POWER_OFF, 1);
        }
        else
        {
            m_CableCarVal[0] = (char)0x01;
            BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_POWER_ON, 1);
        }
    }
}

void MainWindow::on_DistanceClearBtn_clicked()
{
    m_CableCarVal[0] = (char)0x00;
    BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_CLEAR_METER, 1);
    m_fDistanceClear =  m_fDistance;
    m_fDistanceSet = 0.0;
    ui->DistanceValue->setText("0.00");
    ui->DistanceLEdit->setText("0.00");
    QTimer * ptimer = new QTimer(this);
    ptimer->start(200);
    ptimer->setSingleShot(true);
    connect(ptimer,&QTimer::timeout,this,[=](){
        m_fDistanceClear =  m_fDistance;
        m_fDistanceSet = 0.0;
    }
    );

    ui->SetDistanceWidget->setVisible(false);

}

void MainWindow::on_MainLightSubBtn_clicked()
{
    int nGear = ui->MainLightSlider->value();
    if(nGear >= 12)
        ui->MainLightSlider->setValue(nGear - 11);
    else if(nGear == 0)
    {
        m_PtzVal[0] = (char)m_nMainLightGear;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_MAIN_LAMP, 1);
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_SUB_LAMP, 1);
    }
    else
        ui->MainLightSlider->setValue(0);
}

void MainWindow::on_MainLightAddBtn_clicked()
{
    int nGear = ui->MainLightSlider->value();
    if (nGear == 0)
        ui->MainLightSlider->setValue(1);
    else if(nGear  > 0 && nGear <= 89)
        ui->MainLightSlider->setValue(nGear + 11);
    else if(nGear == 100)
    {
        m_PtzVal[0] = (char)m_nMainLightGear;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_MAIN_LAMP, 1);
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_SUB_LAMP, 1);
    }
    else
        ui->MainLightSlider->setValue(100);
}

void MainWindow::on_AssistLightSubBtn_clicked()
{
    int nGear = ui->AssistLightSlider->value();
    if (nGear >= 12)
        ui->AssistLightSlider->setValue(nGear - 11);
    else if(nGear == 0)
    {
        //  m_PtzVal[0] = (char)m_nAssistLightGear;
        m_CarVal[0] = (char)m_nAssistLightGear;
        BuildCarCtrl(Srod::Device::CAR_CTRL_SUB_LAMP, 1);
        // BuildPtzCtrl(Srod::Device::PTZ_CTRL_SUB_LAMP, 1);
    }
    else
        ui->AssistLightSlider->setValue(0);
}

void MainWindow::on_AssistLightAddBtn_clicked()
{
    int nGear = ui->AssistLightSlider->value();
    if (nGear == 0)
        ui->AssistLightSlider->setValue(1);
    else if (nGear  > 0 && nGear <= 89)
        ui->AssistLightSlider->setValue(nGear + 11);
    else if(nGear == 100)
    {
        //  m_PtzVal[0] = (char)m_nAssistLightGear;
        m_CarVal[0] = (char)m_nAssistLightGear;
        BuildCarCtrl(Srod::Device::CAR_CTRL_SUB_LAMP, 1);
        // BuildPtzCtrl(Srod::Device::PTZ_CTRL_SUB_LAMP, 1);
    }
    else
        ui->AssistLightSlider->setValue(100);
}

void MainWindow::on_BackLightSubBtn_clicked()
{
    int nGear = ui->BackLightSlider->value();
    if (nGear >= 12)
        ui->BackLightSlider->setValue(nGear - 11);
    else if(nGear == 0)
    {
        m_CarVal[0] = (char)m_nBackLightGear;
        BuildCarCtrl(Srod::Device::CAR_CTRL_BACK_LAMP, 1);
    }
    else
        ui->BackLightSlider->setValue(0);
}

void MainWindow::on_BackLightAddBtn_clicked()
{
    int nGear = ui->BackLightSlider->value();
    if (nGear == 0)
        ui->BackLightSlider->setValue(1);
    else if (nGear  > 0 && nGear <= 89)
        ui->BackLightSlider->setValue(nGear + 11);
    else if(nGear == 100)
    {
        m_CarVal[0] = (char)m_nBackLightGear;
        BuildCarCtrl(Srod::Device::CAR_CTRL_BACK_LAMP, 1);
    }
    else
        ui->BackLightSlider->setValue(100);
}

void MainWindow::on_CarGearSubBtn_clicked()
{
    //    int nGear = ui->CarGearSlider->value();
    //    if (nGear >= 11)
    //        ui->CarGearSlider->setValue(nGear - 11);
    //    else
    //        ui->CarGearSlider->setValue(0);
    int nGear = ui->CarGearSlider->value();
    if(nGear > 11)
        ui->CarGearSlider->setValue(nGear - 11);
    else
        ui->CarGearSlider->setValue(0);
}

void MainWindow::on_CarGearAddBtn_clicked()
{
    //    int nGear = ui->CarGearSlider->value();
    //    if (nGear == 0)
    //       ui->CarGearSlider->setValue(1);
    //    if (nGear <= 88)
    //        ui->CarGearSlider->setValue(nGear + 11);
    //    else
    //        ui->CarGearSlider->setValue(99);
    int nGear = ui->CarGearSlider->value();
    if (nGear == 0)
        ui->CarGearSlider->setValue(1);
    else if(nGear  > 0 && nGear <= 67)
        ui->CarGearSlider->setValue(nGear + 11);
    else
        ui->CarGearSlider->setValue(89);
}

void MainWindow::on_PtzGearSubBtn_clicked()
{
    int gear = m_PtzSlider->value();
    if(m_DeviceType == "Analog"|| m_DeviceType == "Analog_Old")
    {
        if (gear > 1)
            gear--;
    }
    else
    {
        if (gear > 11)
            gear -= 11;
    }
    m_PtzSlider->setValue(gear);
}

void MainWindow::on_PtzGearAddBtn_clicked()
{
    int gear = m_PtzSlider->value();
    if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
    {
        if (gear < 3)
            gear++;
    }
    else
    {
        if (gear < 100)
            gear += 11;
    }
    m_PtzSlider->setValue(gear);
}

void MainWindow::on_PtzResetBtn_clicked()
{
    m_PtzVal[0] = (char)0x01;
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_RESET, 1);
}

void MainWindow::on_PtzUpBtn_pressed()
{
    m_PtzVal[0] = (char)0x20;
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_UP, 1);
}

void MainWindow::on_PtzUpBtn_released()
{
    m_PtzVal[0] = 0;
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_STOP, 1);

}

void MainWindow::on_PtzDownBtn_pressed()
{
    m_PtzVal[0] = (char)0x10;
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_DOWN, 1);
}

void MainWindow::on_PtzDownBtn_released()
{
    m_PtzVal[0] = 0;
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_STOP, 1);
}

void MainWindow::on_PtzLeftBtn_pressed()
{
    m_PtzVal[0] = (char)0x08;
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_LEFT, 1);
    m_ttTimer.start(); // 开始计时
    m_isPress = true; // 记录按钮被按下状态
}

void MainWindow::on_PtzLeftBtn_released()
{
    if (m_isPress && m_ttTimer.elapsed() >= 10000)
    { // 检查是否长按（1000毫秒）
        // qDebug() << "长按触发！"; // 长按触发时的操作
        // on_CarForwardBtn_pressed();
    }
    else
    {
        // 非长按释放，可以执行其他操作（如普通点击操作）
        // ...执行其他操作...
        m_PtzVal[0] = 0;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_STOP, 1);
    }
    m_isPress = false; // 重置状态标志位
    m_ttTimer.invalidate(); // 重置计时器（可选）


}

void MainWindow::on_PtzRightBtn_pressed()
{
    m_PtzVal[0] = (char)0x04;
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_RIGHT, 1);
    m_ttTimer.start(); // 开始计时
    m_isPress = true; // 记录按钮被按下状态
}

void MainWindow::on_PtzRightBtn_released()
{
    if (m_isPress && m_ttTimer.elapsed() >= 10000)
    { // 检查是否长按（1000毫秒）
        // qDebug() << "长按触发！"; // 长按触发时的操作
        // on_CarForwardBtn_pressed();
    }
    else
    {
        // 非长按释放，可以执行其他操作（如普通点击操作）
        // ...执行其他操作...
        m_PtzVal[0] = 0;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_STOP, 1);
    }
    m_isPress = false; // 重置状态标志位
    m_ttTimer.invalidate(); // 重置计时器（可选）

}

void MainWindow::on_ZoomSubBtn_pressed()
{
    m_PtzVal[0] = (char)0x02;
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_ZOOM_OUT, 1);
    if(m_DeviceType == "Digital")
        PtzActionShow(true, 0x05);
}

void MainWindow::on_ZoomSubBtn_released()
{
    m_PtzVal[0] = (char)0x00;
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_ZOOM_STOP, 1);
    if(m_DeviceType == "Digital")
        PtzActionShow(false, 0x05);
}

void MainWindow::on_ZoomPlusBtn_pressed()
{
    m_PtzVal[0] = (char)0x01;
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_ZOOM_IN, 1);
    if(m_DeviceType == "Digital")
        PtzActionShow(true, 0x07);
}

void MainWindow::on_ZoomPlusBtn_released()
{
    m_PtzVal[0] = (char)0x00;
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_ZOOM_STOP, 1);
    if(m_DeviceType == "Digital")
        PtzActionShow(false, 0x07);
}

void MainWindow::on_CarForwardBtn_pressed()
{
    if(m_SettingObj->RolloverLimit(m_nRollAngle) || m_SettingObj->PitchoverLimit(m_nPitchAngle))
        return;
    //记米超过限定值停止放线
    if(m_CableCarMeterState == 2)
       return;
    if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
        m_CarAction = 1;
    m_CarVal[0] = (char)0x01;
    m_CarVal[1] = (char)m_nCarGear;
    BuildCarCtrl(Srod::Device::CAR_CTRL_MOVE_FORWARD, 2);
    m_CableCarVal[0] = (char)0x01;
    m_CableCarVal[1] = (char)m_nCarGear;
    BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_MOVE_FORWARD, 2);
    m_lastCmd = 1;
}

void MainWindow::on_CarForwardBtn_released()
{

}

void MainWindow::on_CarBackBtn_pressed()
{
    if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
        m_CarAction = 2;
    //手动收线状态
    if(ui->TakeupBtn->isChecked())
    {
        m_CarVal[0] = (char)0x02;
        m_CarVal[1] = (char)m_nCarGear;
        BuildCarCtrl(Srod::Device::CAR_CTRL_MOVE_BACKWARD, 2);
        m_CableCarVal[0] = (char)0x02;
        m_CableCarVal[1] = (char)m_nCarGear;
        BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_MOVE_BACKWARD, 2);
    }
    else
    {
        //自动收线状态
        on_CarStopBtn_clicked();
        m_CableCarVal[0] = (char)0x02;
        m_CableCarVal[1] = (char)m_nCarGear;
        BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_MOVE_BACKWARD, 2);
    }
}

void MainWindow::on_CarBackBtn_released()
{

}

void MainWindow::on_CarLeftBtn_pressed()
{
    if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
        m_CarAction = 3;
    m_CarVal[0] = (char)0x03;
    m_CarVal[1] = (char)m_nTurnGear;
    BuildCarCtrl(Srod::Device::CAR_CTRL_MOVE_LEFT, 2);
    m_CableCarVal[0] = (char)0x03;
    m_CableCarVal[1] = (char)m_nTurnGear;
    BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_MOVE_LEFT, 2);
}

void MainWindow::on_CarLeftBtn_released()
{
    //    if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
    //        m_CarAction = 0;
    //    m_CarVal[0] = 0;
    //    m_CarVal[1] = 0;
    //    BuildCarCtrl(Srod::Device::CAR_CTRL_MOVE_STOP, 2);
    //    m_CableCarVal[0] = (char)0;
    //    m_CableCarVal[1] = (char)0;
    //    BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_MOVE_STOP, 2);
    on_CarStopBtn_clicked();
    if(m_lastCmd == 1)
        on_CarForwardBtn_pressed();
}

void MainWindow::on_CarRightBtn_pressed()
{
    if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
        m_CarAction = 4;
    m_CarVal[0] = (char)0x04;
    m_CarVal[1] = (char)m_nTurnGear;
    BuildCarCtrl(Srod::Device::CAR_CTRL_MOVE_RIGHT, 2);
    m_CableCarVal[0] = (char)0x04;
    m_CableCarVal[1] = (char)m_nTurnGear;
    BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_MOVE_RIGHT, 2);
}

void MainWindow::on_CarRightBtn_released()
{
    //    if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
    //        m_CarAction = 0;
    //    m_CarVal[0] = 0;
    //    m_CarVal[1] = 0;
    //    BuildCarCtrl(Srod::Device::CAR_CTRL_MOVE_STOP, 2);
    //    m_CableCarVal[0] = (char)0;
    //    m_CableCarVal[1] = (char)0;
    //    BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_MOVE_STOP, 2);
    on_CarStopBtn_clicked();
    if(m_lastCmd == 1)
        on_CarForwardBtn_pressed();
}

void MainWindow::on_CarStopBtn_clicked()
{
    if(m_DeviceType == "Analog" || m_DeviceType == "Analog_Old")
        m_CarAction = 0;
    m_CarVal[0] = 0;
    m_CarVal[1] = 0;
    BuildCarCtrl(Srod::Device::CAR_CTRL_MOVE_STOP, 2);
    m_CableCarVal[0] = (char)0;
    m_CableCarVal[1] = (char)0;
    BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_MOVE_STOP, 2);
    m_lastCmd = 0;
}

void MainWindow::on_MediaBtn_clicked()
{
    if(CheckRecordState())
        return;
    QString mediaPath = m_SystemCfg.data_dir().c_str();
    QDir dir(mediaPath);
    if(!dir.exists())
    {
        //        m_WarningDialog->SetTitle(tr("截图"));
        //        m_WarningDialog->SetBody(tr("媒体路径不存在,请重新选择"));
        //        m_WarningDialog->exec();
        //        return;
        bool ismkdir = QDir().mkpath(mediaPath);
        if(!ismkdir)
        {
            if(!m_WarningDialog)
                m_WarningDialog = new WarningDialog(this);
            m_WarningDialog->SetTitle(tr("截图"));
            m_WarningDialog->SetBody(tr("媒体路径不存在,请重新选择"));
            m_WarningDialog->exec();
            return;
        }
    }
    //    m_MediaObj = new MediaManager(mediaPath,this);
    //    connect(this,&MainWindow::SigMediaQuit,m_MediaObj,&MediaManager::SlotQuit1);
    //    m_MediaObj->SetDefectInfo(m_SystemCfg.language().c_str(), m_SystemCfg.inspect_standard().c_str());

    //    if (m_MediaObj->exec() == QDialog::Accepted)
    //    {

    //    }
    //    else
    //    {

    //    }
    MediaManager media(mediaPath);

    connect(this,&MainWindow::SigMediaQuit,&media,&MediaManager::SlotQuit1);
    media.SetDefectInfo(m_SystemCfg.language().c_str(), m_SystemCfg.inspect_standard().c_str());
    media.exec();

}

void MainWindow::on_SettingBtn_clicked()
{
    if(CheckRecordState())
        return;
    GetDeviceVer();
    m_SettingObj->InitOtherSetting();
    m_SettingObj->LoadLastPage();

    QTimer::singleShot(500,[&](){
         m_SettingObj->ShowDeviceVer();
    });
    m_SettingObj->exec();
    char strCfg[PVCONFIG_MAXLENGTH] = { 0 };
    int len = PVCONFIG_MAXLENGTH;
    SROD_PV_LoadConfig(strCfg, &len);
    PBSerializer<Srod::PipeVideo::PVConfig>::ParseFromArray(m_SystemCfg, strCfg, len);
    GetCurrentUnit(m_SystemCfg.meter_unit(), m_SystemCfg.speed_unit());
}

void MainWindow::on_VideoSetBtn_clicked()
{
    if(CheckRecordState())
        return;
    m_SettingObj->m_isPreview = false;
    m_SettingObj->InitOtherSetting();
    m_SettingObj->SelectPage(3);
    m_SettingObj->ShowDeviceVer();
    m_SettingObj->exec();
    char strCfg[PVCONFIG_MAXLENGTH] = { 0 };
    int len = PVCONFIG_MAXLENGTH;
    SROD_PV_LoadConfig(strCfg, &len);
    PBSerializer<Srod::PipeVideo::PVConfig>::ParseFromArray(m_SystemCfg, strCfg, len);
    GetCurrentUnit(m_SystemCfg.meter_unit(), m_SystemCfg.speed_unit());
}

void MainWindow::on_RecordBtn_clicked(bool checked)
{
    if (checked)
    {
        QString path = m_SystemCfg.data_dir().c_str();
        QDir dir(path);
        if (!dir.exists())
        {
            bool ismkdir = QDir().mkpath(path);
            if(!ismkdir)
            {
                if(!m_WarningDialog)
                    m_WarningDialog = new WarningDialog(this);
                m_WarningDialog->SetTitle(tr("截图"));
                m_WarningDialog->SetBody(tr("媒体路径不存在,请重新选择"));
                m_WarningDialog->exec();
                return;
            }
        }
        //清除坡度高度
        m_FrontCamera->ClearHeight();
        QDir rootdir(path+"/"+m_SettingObj->GetLocation());
        if (!rootdir.exists())
            bool ismkdir = QDir().mkdir(path+"/"+m_SettingObj->GetLocation());
        QString currentTime = QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
        path = rootdir.path() + "\\";
        m_CurrentRecordName = m_SettingObj->GetNameRule() + currentTime + "." + m_SystemCfg.video_format().c_str();
        path = path + m_CurrentRecordName;
        // if(isF_CurrentVideo)
        emit SigStartRecord(m_SystemCfg.language().c_str(), path,m_width,m_height);
        //  else
        //  emit SigStartRecordR(m_SystemCfg.language().c_str(), path);
    }
    else
    {
        ui->RecordBtn->setChecked(true);
        //  if(isF_CurrentVideo)
        emit SigStopRecord(m_SystemCfg.language().c_str(),ui->DistanceValue->text().toDouble());
        // else
        //emit SigStopRecordR(m_SystemCfg.language().c_str(),ui->DistanceValue->text().toDouble());
    }
}

void MainWindow::on_SnapshotBtn_clicked()
{
    QString path = m_SystemCfg.data_dir().c_str();
    QDir dir(path);
    if (!dir.exists())
    {
        bool ismkdir = QDir().mkpath(path);
        if(!ismkdir)
        {
            if(!m_WarningDialog)
                m_WarningDialog = new WarningDialog(this);
            m_WarningDialog->SetTitle(tr("截图"));
            m_WarningDialog->SetBody(tr("媒体路径不存在,请重新选择"));
            m_WarningDialog->exec();
            return;
        }
    }
    QDir rootdir(path+"/"+m_SettingObj->GetLocation());
    if (!rootdir.exists())
        bool ismkdir = QDir().mkdir(path+"/"+m_SettingObj->GetLocation());

    path += "\\";
    QString datetime = QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
    QString fileName =  m_SettingObj->GetNameRule() + datetime;
    QString imageName = m_SettingObj->GetNameRule() + datetime
            + "." + m_SystemCfg.image_format().c_str();

    if (m_nRecordStatus == Srod::PipeVideo::RECORD_ING ||
            m_nRecordStatus ==  Srod::PipeVideo::RECORD_PAUSE)
    {
        path =  rootdir.path()  + "\\" + imageName;
        QFileInfo fInfo(path);

        path.replace("/", "\\");
        QString timestamp  = "";
        QString titlepath  = "";
        if(isF_CurrentVideo  || m_SystemCfg.device_type() == "Analog")
        {
            emit SigSnapshotF(path, false);
            timestamp  = m_FrontCamera->m_RecordTime;
            titlepath = m_FrontCamera->m_Titlepath;
        }
        else
        {
            emit SigSnapshotR(path, false);
            timestamp  = m_RearCamera->m_RecordTime;
            titlepath = m_RearCamera->m_Titlepath;
        }

        PhotoEditor photoPage(fInfo, m_SystemCfg.language().c_str(), m_SystemCfg.inspect_standard().c_str());
        QString pipeNo = m_SettingObj->GetCurrentPipeNo();
        uint currTime = m_FrontCamera->GetCurrentRecordTime() / 1000;
        QString time = GetStringTime(currTime);
        photoPage.SetPhotoInfo(pipeNo, ui->DistanceValue->text(), time);
        photoPage.SetVideoName(m_CurrentRecordName);
        photoPage.SetTime(timestamp,titlepath,datetime);
        photoPage.LoadTimerStart();
        if (photoPage.exec() != QDialog::Accepted)
            QFile::remove(path);
        return;
    }
    path =  rootdir.path()  + "\\" + imageName;
    QFileInfo fInfo(path);

    path.replace("/", "\\");
    if(isF_CurrentVideo  || m_SystemCfg.device_type() == "Analog")
        emit SigSnapshotF(path, true);
    else
        emit SigSnapshotR(path, true);
}

void MainWindow::on_CameraSwitchBtn_clicked(bool checked)
{
    static int aa = 0;
    ui->CameraSwitchBtn->setEnabled(false);
    // emit SigRun();
    //500W机芯设计的延迟
    //    if(aa ==0)
    // m_RearCamera->PauseRear(!checked);
    //    aa++;
    // SigPauseRear(!checked);
    if (checked)
    {
        m_CarVal[0] = (char)1;
    }
    else
    {
        m_CarVal[0] = (char)0;
    }
    if(m_DeviceType == "Digital")
    {
        ui->video1->setVisible(!checked);
        ui->video2->setVisible(checked);
    }
    else
        BuildCarCtrl(Srod::Device::CAR_CTRL_CAMERA_SWITCH, 1);
    if (checked)
    {

        isF_CurrentVideo = false;
        ui->CameraSwitchBtn->setText(tr("\n\n切换到前视   "));
        m_SkipBackLightSync = true;
        ui->BackLightSlider->setValue(45);
    }
    else
    {

        isF_CurrentVideo = true;
        ui->CameraSwitchBtn->setText(tr("\n\n切换到后视   "));
        m_SkipBackLightSync = true;
        ui->BackLightSlider->setValue(0);
    }
    QTimer* switchtimer = new QTimer(this);
    switchtimer->setSingleShot(true);
    connect(switchtimer, &QTimer::timeout, [=](){
        ui->CameraSwitchBtn->setEnabled(true);
        delete switchtimer;
    });
    switchtimer->start(2000);
}

void MainWindow::on_Turn90Btn_pressed()
{
    ui->Turn90Btn->setIcon(QIcon(BOTTOMAREA_ICON1_PRESSED));
    if(m_PtzAction == 0x40)
    {
        m_PtzVal[0] = 0;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_STOP, 1);
        return;
    }
    m_PtzVal[0] = (char)0;
    m_PtzVal[1] = (char)90;
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_SET_VANGLE, 2);
}

void MainWindow::on_Turn90Btn_released()
{
    ui->Turn90Btn->setIcon(QIcon(BOTTOMAREA_ICON1_RELEASE));
}

void MainWindow::on_Turn360Btn_pressed()
{
    QString style = BOTTOMAREA_ICON1_PRESSED;
    ui->Turn360Btn->setIcon(QIcon(style.replace("1-2", "5-2")));
    if(m_PtzAction == 0x02)
    {
        m_PtzVal[0] = 0;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_STOP, 1);
        return;
    }
    m_PtzVal[0] = (char)0x02;
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_ROTATE360, 1);
}

void MainWindow::on_Turn360Btn_released()
{
    QString style = BOTTOMAREA_ICON1_RELEASE;
    ui->Turn360Btn->setIcon(QIcon(style.replace("1-1", "5-1")));
}

void MainWindow::on_DefogBtn_clicked(bool checked)
{
    ui->DefogBtn->setChecked(checked);
    if (checked)
    {
        on_FocusBtn_clicked(false);
        ui->DefogWidget->setVisible(true);
    }
    else
        ui->DefogWidget->setVisible(false);
}

void MainWindow::on_FocusBtn_clicked(bool checked)
{
    ui->FocusBtn->setChecked(checked);
    if (checked)
    {
        on_DefogBtn_clicked(false);
        ui->FocusWidget->setVisible(true);
    }
    else
        ui->FocusWidget->setVisible(false);
}

void MainWindow::on_GpsBtn_clicked(bool checked)
{

}

void MainWindow::on_LaserBtn_clicked(bool checked)
{
    if (checked)
    {
        m_PtzVal[0] = (char)0x01;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_LASER_ON, 1);
    }
    else
    {
        m_PtzVal[0] = 0;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_LASER_OFF, 1);
    }
}

void MainWindow::on_TakeupBtn_clicked(bool checked)
{
    if (checked)
    {
        m_SkipAutoTakeupSync = true;
        ui->TakeupWidget->setVisible(true);
        if (ui->TakeupAutoBtn->isChecked())
        {
            ui->TakeupAutoBtn->setChecked(false);
            ui->TakeupAutoWidget->setVisible(false);
            m_CableCarVal[0] = (char)0;
            m_CableCarVal[1] = (char)0;
            BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_STOP_AUTO_TAKEBACK, 2);
            m_CarVal[0] = (char)0;
            BuildCarCtrl(Srod::Device::CAR_CTRL_STOP_TAKEBACK_SYN_WITH_CAR, 1);
        }
    }
    else
        ui->TakeupBtn->setChecked(true);
}

void MainWindow::on_TakeupAutoBtn_clicked(bool checked)
{
    if (checked)
    {
        if (m_nAutoTakeupGear == -1)
            ui->TakeupAutoSlider->setValue(10);
        m_SkipAutoTakeupSync = true;
        if (ui->TakeupBtn->isChecked())
        {
            ui->TakeupBtn->setChecked(false);
            ui->TakeupWidget->setVisible(false);
        }
        ui->TakeupAutoWidget->setVisible(true);
        m_CableCarVal[0] = (char)0x01;
        m_CableCarVal[1] = (char)0;
        BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_AUTO_TAKEBACK, 2);
        m_CarVal[0] = (char)0x01;
        BuildCarCtrl(Srod::Device::CAR_CTRL_TAKEBACK_SYN_WITH_CAR, 1);
    }
    else
        ui->TakeupAutoBtn->setChecked(true);
}

void MainWindow::on_LiftUpBtn_pressed()
{
    //上升时有两种情况，当没有停止上升限制或者在设置界面时，正常上升
    static int number = 1;
    if(!m_StopUp || m_setHeight)
    {
        m_CarVal[0] = (char)0x02;
        BuildCarCtrl(Srod::Device::CAR_CTRL_ILFTER_UP, 1);
        number = 1;
        QString style = BOTTOMAREA_ICON1_PRESSED;
        ui->LiftUpBtn->setIcon(QIcon(style.replace("left-icon1-2", "right-icon3-2")));

    }
    //有上升限制且没有进入该函数且不在设置界面时，需要停止
    //下降同理
    if(m_StopUp && number == 1 && !m_setHeight)
    {
        m_CarVal[0] = 0;
        BuildCarCtrl(Srod::Device::CAR_CTRL_ILFTER_STOP, 1);
        QString style = BOTTOMAREA_ICON1_RELEASE;
        ui->LiftUpBtn->setIcon(QIcon(style.replace("left-icon1-1", "right-icon3-1")));
        number ++;
    }
}

void MainWindow::on_LiftUpBtn_released()
{
    m_CarVal[0] = 0;
    BuildCarCtrl(Srod::Device::CAR_CTRL_ILFTER_STOP, 1);
    QString style = BOTTOMAREA_ICON1_RELEASE;
    ui->LiftUpBtn->setIcon(QIcon(style.replace("left-icon1-1", "right-icon3-1")));
}

void MainWindow::on_LiftDownBtn_pressed()
{
    static int number = 1;
    if(!m_StopDown || m_setHeight)
    {
        m_CarVal[0] = (char)0x01;
        BuildCarCtrl(Srod::Device::CAR_CTRL_ILFTER_DOWN, 1);
        number = 1;
        QString style = BOTTOMAREA_ICON1_PRESSED;
        ui->LiftDownBtn->setIcon(QIcon(style.replace("left-icon1-2", "right-icon4-2")));
    }
    if(m_StopDown && number == 1 && !m_setHeight)
    {
        m_CarVal[0] = 0;
        BuildCarCtrl(Srod::Device::CAR_CTRL_ILFTER_STOP, 1);
        QString style = BOTTOMAREA_ICON1_RELEASE;
        ui->LiftDownBtn->setIcon(QIcon(style.replace("left-icon1-1", "right-icon4-1")));
        number ++;
    }
}

void MainWindow::on_LiftDownBtn_released()
{
    m_CarVal[0] = 0;
    BuildCarCtrl(Srod::Device::CAR_CTRL_ILFTER_STOP, 1);
    QString style = BOTTOMAREA_ICON1_RELEASE;
    ui->LiftDownBtn->setIcon(QIcon(style.replace("left-icon1-1", "right-icon4-1")));
}

void MainWindow::on_MainLightSlider_valueChanged(int value)
{
    QString style;
    if(value == 0)
    {
        m_nMainLightGear = 0;
        style = "#MainLightSlider::handle:Horizontal{ height: 17px; width: 0px; background-color: rgba(255, 255, 255, 0);};";
    }
    else if(value > 0 && value < 12)
    {
        m_nMainLightGear = 1;
        style = "#MainLightSlider::handle:Horizontal{ height: 17px; width: 8px; border-image: url(:/ImageResources/homepage/gear-1.png);};";
    }
    else
    {
        m_nMainLightGear = value / 11 + 1;
        style = "#MainLightSlider::handle:Horizontal{ height: 17px; width: 8px; border-image: url(:/ImageResources/homepage/gear-1.png);};";
    }
    ui->MainLightSlider->setStyleSheet(style);
    ui->MainLightGearLabel->setText(QString::number(m_nMainLightGear));
    m_PtzVal[0] = (char)m_nMainLightGear;
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_MAIN_LAMP, 1);
    BuildPtzCtrl(Srod::Device::PTZ_CTRL_SUB_LAMP, 1);
    m_SkipMainLightSync = true;
}

void MainWindow::on_AssistLightSlider_valueChanged(int value)
{
    QString style;
    if(value == 0)
    {
        m_nAssistLightGear = 0;
        style = "#AssistLightSlider::handle:Horizontal{ height: 17px; width: 0px; background-color: rgba(255, 255, 255, 0);};";
    }
    else if(value > 0 && value < 12)
    {
        m_nAssistLightGear = 1;
        style = "#AssistLightSlider::handle:Horizontal{ height: 17px; width: 8px; border-image: url(:/ImageResources/homepage/gear-1.png);};";
    }
    else
    {
        m_nAssistLightGear = value / 11 + 1;
        style = "#AssistLightSlider::handle:Horizontal{ height: 17px; width: 8px; border-image: url(:/ImageResources/homepage/gear-1.png);};";
    }
    ui->AssistLightGearLabel->setText(QString::number(m_nAssistLightGear));
    ui->AssistLightSlider->setStyleSheet(style);
    //  m_PtzVal[0] = (char)m_nAssistLightGear;
    m_CarVal[0] = (char)m_nAssistLightGear;
    BuildCarCtrl(Srod::Device::CAR_CTRL_SUB_LAMP, 1);
    // BuildPtzCtrl(Srod::Device::PTZ_CTRL_SUB_LAMP, 1);
    m_SkipAssistLightSync = true;
}

void MainWindow::on_BackLightSlider_valueChanged(int value)
{
    QString style;
    if(value == 0)
    {
        m_nBackLightGear = 0;
        style = "#BackLightSlider::handle:Horizontal{ height: 17px; width: 0px; background-color: rgba(255, 255, 255, 0);};";
    }
    else if(value > 0 && value < 12)
    {
        m_nBackLightGear = 1;
        style = "#BackLightSlider::handle:Horizontal{ height: 17px; width: 8px; border-image: url(:/ImageResources/homepage/gear-1.png);};";
    }
    else
    {
        m_nBackLightGear = value / 11 + 1;
        style = "#BackLightSlider::handle:Horizontal{ height: 17px; width: 8px; border-image: url(:/ImageResources/homepage/gear-1.png);};";
    }
    ui->BackLightSlider->setStyleSheet(style);
    ui->BackLightGearLabel->setText(QString::number(m_nBackLightGear));
    m_CarVal[0] = (char)m_nBackLightGear;
    BuildCarCtrl(Srod::Device::CAR_CTRL_BACK_LAMP, 1);
    m_SkipBackLightSync = true;
}

void MainWindow::on_CarGearSlider_valueChanged(int value)
{
    QString style;
    int gear = value / 11 + 1;
    if(value == 0)
    {
        gear = 0;
        style = "#CarGearSlider::handle:Horizontal{ height: 17px; width: 0px; background-color: rgba(255, 255, 255, 0);};";
    }
    else
    {
        style = "#CarGearSlider::handle:Horizontal{ height: 17px; width: 8px; border-image: url(:/ImageResources/homepage/gear-1.png);};";
    }
    ui->CarGearSlider->setStyleSheet(style);
    ui->CarGearLabel->setText(QString::number(gear));
    if(!m_bCarGear)
    {
        m_nTurnGear = gear;
        return;
    }
    m_nCarGear = gear;
    if(m_CarAction == 0)
        return;
    Srod::Device::CAR_CTRL carCmd = Srod::Device::CAR_CTRL_MOVE_STOP;
    Srod::Device::CABLE_CAR_CTRL cablecarCmd = Srod::Device::CABLE_CAR_CTRL_MOVE_STOP;
    if(m_CarAction == 1)
    {
        carCmd = Srod::Device::CAR_CTRL_MOVE_FORWARD;
        cablecarCmd = Srod::Device::CABLE_CAR_CTRL_MOVE_FORWARD;
    }
    else if(m_CarAction == 2)
    {
        carCmd = Srod::Device::CAR_CTRL_MOVE_BACKWARD;
        cablecarCmd = Srod::Device::CABLE_CAR_CTRL_MOVE_BACKWARD;
    }
    else if(m_CarAction == 3)
    {
        carCmd = Srod::Device::CAR_CTRL_MOVE_LEFT;
        cablecarCmd = Srod::Device::CABLE_CAR_CTRL_MOVE_LEFT;
    }
    else if(m_CarAction == 4)
    {
        carCmd = Srod::Device::CAR_CTRL_MOVE_RIGHT;
        cablecarCmd = Srod::Device::CABLE_CAR_CTRL_MOVE_RIGHT;
    }
    m_CarVal[0] = (char)m_CarAction;
    m_CarVal[1] = (char)m_nCarGear;
    m_CableCarVal[0] = (char)m_CarAction;
    m_CableCarVal[1] = (char)m_nCarGear;
    BuildCarCtrl(carCmd, 2);
    BuildCableCarCtrl(cablecarCmd, 2);
}

void MainWindow::on_PtzGearSlider_valueChanged(int value)
{
    m_PtzVal[0] = (char)value;
    if(m_bRollGear)
    {
        m_nPtzGear = value;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_SET_HSPEED, 1);
    }
    else
    {
        m_nPitchGear = value;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_SET_VSPEED, 1);
    }
    ui->PtzGearLabel->setText(QString::number(value));
    m_SkipPtzGearSync = true;

}
static int aa = 300;
void MainWindow::on_FocusAutoBtn_clicked(bool checked)
{
    if(m_PtzType == "SD1090F")
    {
        if (checked)
        {
            m_PtzVal[0] = (char)0x04;
            BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_AUTO, 1);
        }
        else
        {
            m_PtzVal[0] = (char)0x05;
            BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_MANUAL, 1);
        }
        m_FocusSkip = 1;
    }
    else
    {
        UsbCtrlType type;
        type = ctrl_switchfocus;
        int ret = 0;
        if (checked)
        {
            //usb摄像头zi动聚焦
            ret =  srod_usb_ctrlnew(m_sdf,1,type);
            ui->FocusAutoBtn->setChecked(checked);
            aa = 0;
        }
        else
        {
            //usb摄像头手动聚焦
            ret =  srod_usb_ctrlnew(m_sdf,0,type);
            ui->FocusAutoBtn->setChecked(checked);

        }
    }
}


void MainWindow::on_FocusAddBtn_pressed()
{
    if(m_PtzType == "SD1090F")
    {
        if(ui->FocusAutoBtn->isChecked())
        {
            //            m_WarningDialog->SetTitle(tr("聚焦"));
            //            m_WarningDialog->SetBody(tr("请先切换到手动聚焦"));
            //            m_WarningDialog->exec();
            //            return;
            ui->FocusAutoBtn->setChecked(false);
            m_PtzVal[0] = (char)0x05;
            BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_MANUAL, 1);
            m_FocusSkip = 1;
            QTime time;
            time.start();
            while(time.elapsed() < 100)             //等待时间流逝50ms
                QCoreApplication::processEvents();   //处理事件
        }
        m_PtzVal[0] = (char)0x06;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_FAR, 1);
    }
    else
    {

        aa+= 30;
        int cc = aa;
        UsbCtrlType type;
        type = ctrl_switchfocus;
        int ret = 0;
        //1.先切换成手动聚焦
        ret =  srod_usb_ctrlnew(m_sdf,0,type);
        //2.设置聚焦值
        type = ctrl_setfocus;
        ret =  srod_usb_ctrlnew(m_sdf,cc,type);
        ui->FocusAutoBtn->setChecked(false);
    }
}

void MainWindow::on_FocusAddBtn_released()
{
    if(m_PtzType == "SD1090F")
    {
        m_PtzVal[0] = (char)0x03;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_STOP, 1);
    }
}

void MainWindow::on_FocusSubBtn_pressed()
{
    if(m_PtzType == "SD1090F")
    {
        if(ui->FocusAutoBtn->isChecked())
        {
            //            m_WarningDialog->SetTitle(tr("聚焦"));
            //            m_WarningDialog->SetBody(tr("请先切换到手动聚焦"));
            //            m_WarningDialog->exec();
            //            return;
            ui->FocusAutoBtn->setChecked(false);
            m_PtzVal[0] = (char)0x05;
            BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_MANUAL, 1);
            m_FocusSkip = 1;
            QTime time;
            time.start();
            while(time.elapsed() < 50)             //等待时间流逝50ms
                QCoreApplication::processEvents();   //处理事件
        }
        m_PtzVal[0] = (char)0x07;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_NEAR, 1);
    }
    else
    {
        aa-= 30;
        int cc = aa;;
        UsbCtrlType type;
        type = ctrl_switchfocus;
        int ret = 0;
        //1.先切换成手动聚焦
        ret =  srod_usb_ctrlnew(m_sdf,0,type);
        //2.设置聚焦值
        type = ctrl_setfocus;
        ret =  srod_usb_ctrlnew(m_sdf,cc,type);
        ui->FocusAutoBtn->setChecked(false);
    }
}

void MainWindow::on_FocusSubBtn_released()
{
    if(m_PtzType == "SD1090F")
    {
        m_PtzVal[0] = (char)0x03;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_FOUCS_STOP, 1);
    }
}

void MainWindow::on_DefogCheck_stateChanged(int arg1)
{
    if (arg1 == 0)
    {
        ui->DefogState->setText("OFF");
        ui->DefogTime->setText("00:00");
        m_PtzVal[0] = 0;
        m_PtzVal[1] = 0;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_DEMIST_OFF, 2);
        m_DefogTimer = false;
    }
    else
    {
        m_DefogTime = DEFOG_TIME;
        ui->DefogState->setText("ON");
        ui->DefogTime->setText("01:00");
        m_PtzVal[0] = (char)0x80;
        m_PtzVal[1] = (char)0x3C;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_DEMIST_ON, 2);
        m_DefogTimer = true;
    }
}

void MainWindow::on_TakeupAutoGearAdd_pressed()
{
    int currGear = ui->TakeupAutoSlider->value();
    if (currGear >= 100)
    {
        m_CableCarVal[0] = (char)100;
        BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_AUTO_TAKEBACK_GEAR, 1);
    }
    else
    {
        currGear += 10;
        if (currGear > 100)
            currGear = 100;
        ui->TakeupAutoSlider->setValue(currGear);
    }
}

void MainWindow::on_TakeupAutoGearSub_pressed()
{
    int currGear = ui->TakeupAutoSlider->value();
    if (currGear <= 0)
    {
        m_CableCarVal[0] = 0;
        BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_AUTO_TAKEBACK_GEAR, 1);
    }
    else
    {
        currGear -= 10;
        if (currGear < 0)
            currGear = 0;
        ui->TakeupAutoSlider->setValue(currGear);
    }
}

void MainWindow::on_TakeupAutoSlider_valueChanged(int value)
{
    m_CableCarVal[0] = (char)value;
    m_nAutoTakeupGear = value;
    BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_AUTO_TAKEBACK_GEAR, 1);
}

void MainWindow::on_ReleaseBtn_pressed()
{
    m_CableCarVal[0] = (char)0x01;
    BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_RELEASE, 1);
}

void MainWindow::on_ReleaseBtn_released()
{
    m_CableCarVal[0] = 0;
    BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_STOP, 1);
}

void MainWindow::on_PullBtn_pressed()
{
    //记米低于限定值停止收线
    if(m_CableCarMeterState == -2)
       return;
    m_CableCarVal[0] = (char)0x02;
    BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_TAKEBACK, 1);
}

void MainWindow::on_PullBtn_released()
{
    m_CableCarVal[0] = 0;
    BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_STOP, 1);
}

void MainWindow::on_TakeupGearSub_pressed()
{
    int currGear = ui->TakeupSlider->value();
    if (currGear <= 0)
    {
        m_CableCarVal[0] = 0;
        BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_AUTO_TAKEBACK_GEAR, 1);
    }
    else
    {
        currGear -= 10;
        if (currGear < 0)
            currGear = 0;
        ui->TakeupSlider->setValue(currGear);
    }
}

void MainWindow::on_TakeupGearAdd_pressed()
{
    int currGear = ui->TakeupSlider->value();
    if (currGear >= 100)
    {
        m_CableCarVal[0] = 100;
        BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_AUTO_TAKEBACK_GEAR, 1);
    }
    else
    {
        currGear += 10;
        if (currGear > 100)
            currGear = 100;
        ui->TakeupSlider->setValue(currGear);
    }
}

void MainWindow::on_TakeupSlider_valueChanged(int value)
{
    m_CableCarVal[0] = (char)value;
    BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL_AUTO_TAKEBACK_GEAR, 1);
}

void MainWindow::on_SpeedSetBtn_clicked()
{
    if(CheckRecordState())
        return;

    m_SettingObj->InitOtherSetting();
    m_SettingObj->ShowDeviceVer();
    m_SettingObj->SetSystemPage();
    m_SettingObj->SelectPage(1);
    m_SettingObj->exec();

    char strCfg[PVCONFIG_MAXLENGTH] = { 0 };
    int len = PVCONFIG_MAXLENGTH;
    SROD_PV_LoadConfig(strCfg, &len);
    PBSerializer<Srod::PipeVideo::PVConfig>::ParseFromArray(m_SystemCfg, strCfg, len);
    GetCurrentUnit(m_SystemCfg.meter_unit(), m_SystemCfg.speed_unit());
}

void MainWindow::on_WincanBtn_clicked()
{
    if(m_WincanVXObj == nullptr)
    {
        m_WincanVXObj = new WincanDialog(QString(m_SystemCfg.wincan_port().c_str()), m_SystemCfg.wincan_baudrate(), this);
        connect(m_WincanVXObj, &WincanDialog::SigWincanVXStart, this, &MainWindow::SlotWincanVXStart);
        connect(m_WincanVXObj, &WincanDialog::SigWincanVXCtrl, this, &MainWindow::SlotWincanVXCtrl);
        connect(this, &MainWindow::SigWincanVXStatus, m_WincanVXObj, &WincanDialog::SlotWincanVXStatus);
    }
    m_WincanVXObj->exec();
}

void MainWindow::on_CarSwitch_clicked(bool checked)
{
    if(checked)
    {
        m_bCarGear = true;
        ui->CarGearText->setText(tr("车体\n挡位"));
        ui->CarSwitch->setEnabled(false);
        ui->CarLRSwitch->setEnabled(true);
        ui->CarGearSlider->setValue(m_nCarGear * 11 -10);
    }
    if(ui->CarLRSwitch->isChecked())
        ui->CarLRSwitch->setChecked(false);
}

void MainWindow::on_CarLRSwitch_clicked(bool checked)
{
    if(checked)
    {
        m_bCarGear = false;
        ui->CarGearText->setText(tr("转向\n挡位"));
        ui->CarSwitch->setEnabled(true);
        ui->CarLRSwitch->setEnabled(false);
        ui->CarGearSlider->setValue(m_nTurnGear * 11 -10);
    }
    if(ui->CarSwitch->isChecked())
        ui->CarSwitch->setChecked(false);
}

void MainWindow::on_RollSwitch_clicked(bool checked)
{
    if(checked)
    {
        m_bRollGear = true;
        ui->PtzGearText->setText(tr("旋转\n挡位"));
        ui->PitchSwitch->setEnabled(true);
        ui->RollSwitch->setEnabled(false);
        if(m_DeviceType == "Digital")
        {
            m_PtzSlider->setValue(m_nPtzGear * 11);
        }
        else
        {
            m_PtzSlider->setValue(m_nPtzGear);
        }
    }
    if(ui->PitchSwitch->isChecked())
        ui->PitchSwitch->setChecked(false);
}

void MainWindow::on_PitchSwitch_clicked(bool checked)
{
    if(checked)
    {
        ui->PtzGearText->setText(tr("俯仰\n挡位"));
        m_bRollGear = 0;
        ui->RollSwitch->setEnabled(true);
        ui->PitchSwitch->setEnabled(false);
        if(m_DeviceType == "Digital")
        {
            //  int *aa = new int();
            //  *aa = m_nPitchGear * 11;
            m_PtzSlider->setValue( m_nPitchGear * 11);
        }
        else
        {
            m_PtzSlider->setValue(m_nPitchGear);
        }
    }
    if(ui->RollSwitch->isChecked())
        ui->RollSwitch->setChecked(false);
}

void MainWindow::on_PitchGearSlider_valueChanged(int value)
{
    int gear = value / 11;
    m_PtzVal[0] = (char)gear;
    if(m_bRollGear)
    {
        m_nPtzGear = gear;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_SET_HSPEED, 1);
    }
    else
    {
        m_nPitchGear = gear;
        BuildPtzCtrl(Srod::Device::PTZ_CTRL_SET_VSPEED, 1);
    }
    ui->PtzGearLabel->setText(QString::number(gear));
    m_SkipPtzGearSync = true;
}

void MainWindow::on_DistanceSetBtn_clicked()
{
    if(ui->SetDistanceWidget->isVisible())
        ui->SetDistanceWidget->setVisible(false);
    else
        ui->SetDistanceWidget->setVisible(true);
}

void MainWindow::on_MeterSetBtn_clicked()
{
    float val = ui->DistanceLEdit->text().toFloat();
    m_fDistanceClear = 0.0;
    m_fDistanceSet = val - m_fDistance;
    ui->SetDistanceWidget->setVisible(false);
}

void MainWindow::on_CloseDistanceBtn_clicked()
{
    ui->SetDistanceWidget->setVisible(false);
}

void MainWindow::on_m_BtnText_clicked()
{
    m_BtnText->hide();
    m_RemarkWidget->setWindowFlags(Qt::FramelessWindowHint | Qt::Tool);
    m_RemarkWidget->setAttribute(Qt::WA_TranslucentBackground,this);
    // 确保SDL渲染在底层，QT窗口在上层
    m_RemarkWidget->setAttribute(Qt::WA_AlwaysStackOnTop); // 对于透明QT窗口
    QRect rect = ui->video1->geometry();
    m_RemarkWidget->setGeometry(rect.x(), rect.y(), rect.width(), rect.height());
    m_RemarkWidget->show();
    int currentRow = m_SettingObj->GetOSDIndex();
    m_RemarkWidget->setIndex(currentRow);
}

void MainWindow::on_pushButton_clicked()
{
    if(!m_process->waitForStarted())
    {
        connect(m_process,&QProcess::readyReadStandardOutput,this,&MainWindow::SlotRevTestExe);
        connect(m_process,&QProcess::readyReadStandardError,this,[=](){
            QString log = m_process->readAllStandardError();
            //  print_log(0,log);
        });
        QStringList argunments;
        argunments <<"123456";
        m_process->start("Agingtest.exe",argunments);
    }
    else
    {
        m_process->write("show\n");
    }
}

void MainWindow::on_CheckBtn_clicked()
{
    m_CheckItemDialog->show();
}
