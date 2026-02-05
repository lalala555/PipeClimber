#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "login/logindialog.h"
#include "homepage.h"
#include "QLabel"
#include "homepage/painterwidget.h"
#include "mediaManger/mediamanager.h"
#include "QThread"
#include "cablecarthread/cablecarthread.h"
#include "carthread/carthread.h"
#include "ptzthread/ptzthread.h"
#include "camera/CameraThread.h"
#include "login/connectdialog.h"
#include <QTimer>
#include "setting/settingdialog.h"
#include <QDir>
#include "warningdialog.h"
#include <QSharedPointer>
#include <joystick/joystick.h>
#include <QMutex>
#include "wincan/wincandialog.h"
#include <QTranslator>
#include <homepage/recordwidget.h>
#include <remarkwidget.h>
#include <QProcess>
#include <joystick/cjoystick.h>
#include "checkitemdialog.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void ShowAfter();

//protected:
//    bool eventFilter(QObject *object, QEvent *event);
protected:
    //鼠标按下事件
    void mousePressEvent(QMouseEvent *event);

private slots:
    void on_CloseBtn_clicked();
    void on_PowerBtn_clicked(bool checked);
    void on_DistanceClearBtn_clicked();

    void on_MainLightSubBtn_clicked();
    void on_MainLightAddBtn_clicked();
    void on_AssistLightSubBtn_clicked();
    void on_AssistLightAddBtn_clicked();
    void on_BackLightSubBtn_clicked();
    void on_BackLightAddBtn_clicked();
    void on_CarGearSubBtn_clicked();
    void on_CarGearAddBtn_clicked();
    void on_PtzGearSubBtn_clicked();
    void on_PtzGearAddBtn_clicked();

    void on_PtzResetBtn_clicked();
    void on_PtzUpBtn_pressed();
    void on_PtzUpBtn_released();
    void on_PtzDownBtn_pressed();
    void on_PtzDownBtn_released();
    void on_PtzLeftBtn_pressed();
    void on_PtzLeftBtn_released();
    void on_PtzRightBtn_pressed();
    void on_PtzRightBtn_released();
    void on_ZoomSubBtn_pressed();
    void on_ZoomSubBtn_released();
    void on_ZoomPlusBtn_pressed();
    void on_ZoomPlusBtn_released();

    void on_CarForwardBtn_pressed();
    void on_CarForwardBtn_released();
    void on_CarBackBtn_pressed();
    void on_CarBackBtn_released();
    void on_CarLeftBtn_pressed();
    void on_CarLeftBtn_released();
    void on_CarRightBtn_pressed();
    void on_CarRightBtn_released();
    void on_CarStopBtn_clicked();

    void on_MediaBtn_clicked();
    void on_SettingBtn_clicked();
    void on_VideoSetBtn_clicked();
    void on_RecordBtn_clicked(bool checked);
    void on_SnapshotBtn_clicked();
    void on_CameraSwitchBtn_clicked(bool checked);
    void on_Turn90Btn_pressed();
    void on_Turn90Btn_released();
    void on_Turn360Btn_pressed();
    void on_Turn360Btn_released();
    void on_DefogBtn_clicked(bool checked);
    void on_FocusBtn_clicked(bool checked);
    void on_GpsBtn_clicked(bool checked);
    void on_LaserBtn_clicked(bool checked);
    void on_TakeupBtn_clicked(bool checked);
    void on_TakeupAutoBtn_clicked(bool checked);
    void on_LiftUpBtn_pressed();
    void on_LiftUpBtn_released();
    void on_LiftDownBtn_pressed();
    void on_LiftDownBtn_released();

    void on_MainLightSlider_valueChanged(int value);
    void on_AssistLightSlider_valueChanged(int value);
    void on_BackLightSlider_valueChanged(int value);
    void on_CarGearSlider_valueChanged(int value);
    void on_PtzGearSlider_valueChanged(int value);

    void on_FocusAutoBtn_clicked(bool checked);
    void on_FocusAddBtn_pressed();
    void on_FocusAddBtn_released();
    void on_FocusSubBtn_pressed();
    void on_FocusSubBtn_released();
    void on_DefogCheck_stateChanged(int arg1);
    void on_TakeupAutoGearSub_pressed();
    void on_TakeupAutoGearAdd_pressed();
    void on_TakeupAutoSlider_valueChanged(int value);
    void on_ReleaseBtn_pressed();
    void on_ReleaseBtn_released();
    void on_PullBtn_pressed();
    void on_PullBtn_released();
    void on_TakeupGearSub_pressed();
    void on_TakeupGearAdd_pressed();
    void on_TakeupSlider_valueChanged(int value);
    void on_SpeedSetBtn_clicked();
    void on_WincanBtn_clicked();
    void on_CarSwitch_clicked(bool checked);
    void on_CarLRSwitch_clicked(bool checked);
    void on_RollSwitch_clicked(bool checked);
    void on_PitchSwitch_clicked(bool checked);
    void on_PitchGearSlider_valueChanged(int value);
    void on_DistanceSetBtn_clicked();
    void on_MeterSetBtn_clicked();
    void on_CloseDistanceBtn_clicked();

    void on_m_BtnText_clicked();

    //老化按钮
    void on_pushButton_clicked();
    //自检按钮
    void on_CheckBtn_clicked();


private:
    void Login(Srod::PipeVideo::PVConfig* p_cfg);
    void InitUI();
    void UninitUI();
    void SetGear(QList<QLabel*> *p_List, int p_nGear);
    void SetGear(QWidget *p_Widget, int p_nGear);
    void SetRightAreaState(bool p_bPress, LeftAreaBtn p_Idx);
    void SetBottomAreaState(bool p_bPress, BottomAreaBtn p_Idx);
    int VerifyTime(Srod::PipeVideo::PVConfig* p_cfg);

    void InitPipeVideo();
    void UninitPipeVideo();
    void InitDevice();
    void UninitDevice();
    void InitLiveVideo();
    void UninitLiveVideo();
    //判断小车车体上升下降
    void CarHeightCtrl();

    void BuildCableCarCtrl(Srod::Device::CABLE_CAR_CTRL p_CmdType, int p_Len);
    void BuildCarCtrl(Srod::Device::CAR_CTRL p_CmdType, int p_Len);
    void BuildPtzCtrl(Srod::Device::PTZ_CTRL p_CmdType, int p_Len);

    void SetCalibrationData(Srod::Device::CalibratingParam *p_out, Srod::Device::CalibratingParam p_in);
    int  GetLightSliderValue(int p_gear);
    void CarActionShow(int p_type);
    void PtzActionShow(bool p_clear, int p_type);
    void GetDeviceVer(int p_type = 0);
    void GetCurrentUnit(std::string p_distance, std::string p_speed);
    void GetCarCalib(int p_type);
    bool CheckRecordState();

    //启动无线游戏手柄控制
    void StartHandle();



signals:
    //单独小车后退的信号
    void SigCarBack();
    void SigCableCarCmd(stCableCarCmd p_CmdType, char* p_Value, int p_Len);
    void SigCarCmd(stCarCmd p_CmdType, char* p_Value, int p_Len);
    void SigPtzCmd(stPtzCmd p_CmdType, char* p_Value, int p_Len);
    void SigUsbPtzCmd(int cmdType,std::string cmd,int len);
    //生成坡度表的数据
    void SigPoduData(double meter,int angle);

    void SigInitLive();
    void SigStopFrontLive();
    void SigStopRearLive();
    void SigSnapshotF(const QString p_file,  bool p_need);
    void SigSnapshotR(const QString p_file,  bool p_need);
    void SigStartRecord(const QString p_language, const QString p_file,int width,int height);
    void SigPauseRecord(int p_state);
    void SigStopRecord(const QString p_language,const double length);
    void SigStartRecordR(const QString p_language, const QString p_file);
    void SigPauseRecordR(int p_state);
    void SigStopRecordR(const QString p_language,const double length);
    void SigDistanceData(QString p_meter, QString p_speed, QString p_meterUnit, QString p_speedUnit);
    void SigZoomData(QString p_zoom);
    void SigSlopeData(QString p_slope);
    void SigInitJoystick();
    void SigUninitJoystick();
    void SigStartJoystick();
    void SigStopJoystick();
    void SigJoystickStatus(Srod::Device::JoystickStatus p_JoystickStatus);
    void SigtJoystickChannel(int p_channel);
    void SigWincanVXStatus(void *p_data, int p_len);

    void SigCableCarState(Srod::Device::CableCarStatus p_State);
    void SigCableCarAttr(Srod::Device::CableCarAttributeParam p_Attr);
    void SigCarStatus(Srod::Device::CarStatus p_State);
    void SigCarAttr(Srod::Device::CarAttributeParam p_Attr);
    void SigPtzStatus(Srod::Device::PtzStatus p_State);
    void SigPtzAttr(Srod::Device::PtzAttributeParam p_Attr);
    void SigCablecarConnect(int p_state, int p_error);
    void SigCarConnect(int p_state, int p_error);
    void SigPtzConnect(int p_state, int p_error);
    //退出媒体界面
    void SigMediaQuit();
    //更新备注
    void UpdateRemark(Srod::PipeVideo::VideoOSDList OSDdata);
    //暂停后视
    void SigPauseRear(bool check);
    void SigRun();
    //自检项刷新
    void SigUpdateCheckItem(QList<CheckItem> &checkitemlist);

public slots:
    void SlotCarBack();
    void SlotCalibrationCtrl(int p_type);
    void SlotStartCalibration(int p_type, bool p_start);
    void SlotSaveCalibration(int p_type,  Srod::Device::CalibratingParam p_data);
    void SlotRecordStatus(int p_status, int p_error);
    void SlotDeviceTimeout();
    void SlotSnapshotStatus(int p_ret);
    void SlotJoystick(int p_type, QString p_serial, int baud);
    void SlotJoystickCmd(int p_type, QByteArray p_data);
    void SlotJoystickInit(int p_type, int p_ret);
    void SlotJoystickChannel(int p_channel);
    void SlotChangeJoystickRet(int p_type, int p_ret);
    void SlotSystemTimerout();
    void SlotCameraStatus(int p_type, bool p_state);
    void SlotWincanVXCtrl(void *p_data, int p_len);
    void SlotWincanVXTimeout();
    void SlotWincanVXStart(bool p_start, QString p_serial, int p_baud);
    void SlotLanguageChange(int p_type);
    void SlotThemeChange(int p_type);
    void SlotPowerState(bool p_state);
    void SlotConncet(bool p_state, QString p_cablecar, QString p_car);
    //收线车解锁
    void SlotLockOn(char * cableVal);
    //保存时间戳和验证码
    void SlotSaveCode(QString code,QString time);
      //验证是否需要解锁
    void SlotVerityTimer();

    void CableCarState(Srod::Device::CableCarStatus p_State);
    void CableCarAttr(Srod::Device::CableCarAttributeParam p_Attr);
    //回调小车状态
    void CarStatus(Srod::Device::CarStatus p_State);
    void CarAttr(Srod::Device::CarAttributeParam p_Attr);
    void PtzStatus(Srod::Device::PtzStatus p_State);
    void PtzAttr(Srod::Device::PtzAttributeParam p_Attr);
    void CablecarConnect(int p_state, int p_error);
    void CarConnect(int p_state, int p_error);
    void PtzConnect(int p_state, int p_error);

    void SlotAllTimer();

    //自检项刷新
    void SlotCheckItem();
    //刷新图标
    void SlotUpdateMainPic(bool isNormal);
    //获得播放器的句柄
    void SlotGetPlayer(long long id);

    //从配置文件获得小车的标定数据
    int  GetCarCalibOld(int p_type);
     //暂时断开和遥控盒的连接
    void SlotDisConnectJoy(bool flag);
    //接收进程传来的消息
    void SlotRevTestExe();
    //手柄处理
    void joystick_connected_slot(void);
    void joystick_disconnected_slot(void);
    void joystick_key_slot(QString key, int val1, int val2, int val3);
    //手柄修改配置
    void SlotUpdateHandle(QString strstr);

    //获取辅助放线类的指令
    void SlotEleCmd(Srod::Device::CABLE_CAR_CTRL p_CmdType, char* p_Value, int p_Len);

    //查询辅助放线
    void SlotQueryCmd(int type);

private:
    Ui::MainWindow *ui;
    Srod::PipeVideo::PVConfig m_SystemCfg;
    LoginDialog *m_LoginDialog;

    UiTheme m_UiTheme;

    PainterWidget* m_RollWidget;
    PainterWidget* m_PitchWidget;

    int m_nMainLightGear;
    int m_nAssistLightGear;
    int m_nBackLightGear;
    bool m_bCarGear;
    int m_nCarGear;
    int m_nTurnGear;
    bool m_bRollGear;
    int m_nPtzGear;   //roll
    int m_nPitchGear; //pitch
    int m_FocusSkip;
    QSlider* m_PtzSlider;
    bool m_SkipMainLightSync;
    bool m_SkipAssistLightSync;
    bool m_SkipBackLightSync;
    bool m_SkipPtzGearSync;
    bool m_SkipAutoTakeupSync;
    int m_nRollAngle;
    int m_nPitchAngle;
    int m_nCarHeight;
    int m_PtzAngleH;
    int m_PtzAngleV;
    short m_CarPressTopState;
    short m_CarPressLowState;
    short m_PtzPressState;

    short m_CarPitchAngleState;//前后倾角状态
    short m_CarRollAngleState; //左右倾角状态

    short m_CableCarMeterState; //收线车记米状态

    bool m_CableCarConnectState;  //收线车连接状态
    bool m_CarConnectState;  //收线车连接状态
    bool m_PtzConnectState;  //收线车连接状态

    float m_PtzPressure;  //机头气压值
    float m_CarTopPressure;  //上舱气压值
    float m_CarDownPressure; //下仓气压值

    int m_CarBattery;  //车体电池

    float m_fDistance;
    float m_fDistanceClear;
    float m_fLastDistance;
    float m_fDistanceSet;
    float m_fSpeed;
    int m_nAutoTakeupGear;
    int m_nRecordStatus;

    QThread *m_CableCarThread;
    QThread *m_CarThread;
    QThread *m_PtzThread;
    QThread *m_FrontCameraThread;
    QThread *m_RearCameraThread;
    CableCarThread *m_CableCar;
    CarThread *m_Car;
    PtzThread *m_Ptz;
    CameraThread *m_FrontCamera;
    CameraThread *m_RearCamera;
    QThread  *m_JoystickThread;
    Joystick *m_Joystick;
    //游戏手柄线程
    CJoystick * m_CJoystick;
    QThread *  m_CJoystickThread;
    // 控制手柄
    QMap<QString, QString> customKeys;

    char m_CableCarVal[64];
    char m_CarVal[64];
    char m_PtzVal[64];

    bool m_DefogTimer;
    int m_DefogTime;

    SettingDialog* m_SettingObj;
    MediaManager *m_MediaObj;
   // std::shared_ptr<Srod::Device::CableCarAttributeParam> m_CableCarCalib = std::make_shared<Srod::Device::CableCarAttributeParam>();
    Srod::Device::CableCarAttributeParam    m_CableCarCalib;
    CarCalibrating                          m_CarCalib;
    Srod::Device::PtzAttributeParam         m_PtzCalib;
    int m_CalibrationType;
    bool m_isCalibration;

    QString m_CurrentRecordName;

    WarningDialog* m_WarningDialog;
    RemarkWidget * m_RemarkWidget;
    bool m_DeviceTimer;
    int m_DeviceRet;
    int m_CarAction; //0 stop 1 forward 2 back 3 left 4 right
    int m_PtzAction;
    bool m_JoystickTimer;
    Srod::Device::JoystickStatus m_JoystickStatus;
    QMutex m_Mutex;

    QString m_DeviceType; //Digital Analog
    WincanDialog* m_WincanVXObj;
    bool m_WincanVXTimer;
    int m_CurrentUnit;
    int m_MeterCalibCnt;
    int m_PtzCalibCnt;
    int m_CarPressureCalibCnt;
    int m_CarPressureDCalibCnt;
    int m_CarAngleHCalibCnt;
    int m_CarAngleVCalibCnt;
    int m_CarHeightCalibCnt;
    QTimer m_AllTimer; //500ms
    QTimer m_VerityTimer;//验证是否锁机
    QTimer m_CheckItemTimer; //1000ms 自检项
    int m_AllTimerCnt;
    QTranslator* m_Translator;
    recordwidget *m_recordwidget;

    bool m_StopUp = false;//停止上升；
    bool m_StopDown = false; //停止下降；
    bool m_setHeight = false; //设置页面调整高度，不受停止值的限

    bool startRecordPos = false;
    double m_meter; //上一次的记米
    int  m_angle; //上一次的倾角
    double m_CurrentHeight;
    QMutex mutex;
    //上锁剩余时间(分钟)
    int m_LockTime;
    bool isFirst ;
    QString m_PtzType;
    bool isF_CurrentVideo;
    float m_printMeter;
    QPushButton *m_BtnText;
    bool m_isShowBtn = false;
    QProcess *m_process;
    int m_lastStep = 0;
    QTimer *MousePressTimer;  //鼠标长按事件
    int m_lastCmd = 0; //上一步小车的操作指令，0停止，1前进
    int m_width = 0;
    int m_height = 0;
    QElapsedTimer m_ttTimer;
    bool m_isPress = false;
    QList<CheckItem> m_CheckItemList;
    CheckItemDialog *m_CheckItemDialog;
    long long m_sdf = 0;
public:
    int m_ret =0;


};
#endif // MAINWINDOW_H
