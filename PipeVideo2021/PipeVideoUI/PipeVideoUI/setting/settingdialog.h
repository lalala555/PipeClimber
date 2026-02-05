#ifndef SETTINGDIALOG_H
#define SETTINGDIALOG_H

#include <QDialog>
#include "SrodPipeVideoDefine.pb.h"
#include <QList>
#include <QLabel>
#include <QModelIndex>
#include <QTableWidget>
#include <QMap>
#include <QListWidgetItem>
#include "common.h"
#include <warningdialog.h>
#include <QCheckBox>
#include "previewthread.h"
#include "waitdialog.h"
#include "pulldialog.h"

#define OP_CREATE 0
#define OP_QUERY  1
#define OP_UPDATE 2
#define OP_DELETE 3

#define OSD_COUNT 24

enum CalibrationList{
    ENM_CALIBRATION_METER = 0,
    ENM_CALIBRATION_TOP,
    ENM_CALIBRATION_DOWN,
    ENM_CALIBRATION_LIFT,
    ENM_CALIBRATION_PITCH,
    ENM_CALIBRATION_ROLL,
    ENM_CALIBRATION_HEIGHT,
    ENM_CALIBRATION_PTZ,
    ENM_CALIBRATION_PTZCENTER,
    ENM_CALIBRATION_ELECTRICITY,
    ENM_CALIBRATION_TEMPERATURE
};

enum CalibrationCmd{
    ENM_CALIBRATION_CMD_UP = 20,
    ENM_CALIBRATION_CMD_DOWN,
    ENM_CALIBRATION_CMD_STOP,
    ENM_CALIBRATION_CMD_ZERO,
    ENM_CALIBRATION_CMD_CENTER
};
namespace Ui {
class SettingDialog;
}

class SettingDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SettingDialog(Srod::PipeVideo::PVConfig p_cfg, QWidget *parent = nullptr);
    ~SettingDialog();

    void LoadLastPage();
    //获得停止值的极限
    void GetStopHeight(float &stopLValue,float &stopHValue);
    //设置系统设置的第一个页面
    //获得机头类型
    QString GetPtzType();
    //获得单位
    QString GetMeterUnit();
    void SetSystemPage();
    void LoadSystemConfig();
    int SaveSystemConfig();
    void OSDConfig(int p_type);
    void CloseDialog();
    void SetCalibration(const Srod::Device::CableCarAttributeParam &p_Cablecar);
    void SetCalibration(const CarCalibrating &p_car, int p_type);
    void SetCalibration(const Srod::Device::PtzAttributeParam &p_ptz);
    void SetEle(int value1,int value2);
    void SetPull(QList<int> &values);
    //针对100a车体的设置标定数据
    void SetCalibrationOld(const Srod::Device::CalibratingParam &param,int p_type);
    void SetCalibrationValue(const int p_value);
    Srod::PipeVideo::VideoOSD GetCurrentOSD();
    QString GetCurrentPipeNo();
    QString GetNameRule();
    QString GetNameRuleNew();
    QString GetLocation();
    void SelectPage(int p_idx);
    void SetCablecarVer(QString p_ver);
    void SetCarTopVer(QString p_ver);
    void SetCarLowVer(QString p_ver);
    void SetPtzVer(QString p_ver);
    void ShowDeviceVer();
    void InitOtherSetting();
    void UninitOtherSetting();
    bool CheckCom(QString p_com, int baud);
    //左右倾角保护
    bool RolloverLimit(int p_value);
    //前后倾角保护
    bool PitchoverLimit(int p_value);
    //判断左右倾角是否已经超过报警值
    bool RollOverWarnValue(int p_value);
    //判断前后倾角是否已经超过报警值
    bool PitchOverWarnValue(int p_value);
    //判断平台高度是否已经超过报警值
    bool CarHeightOverWarnValue(int p_value);

    bool SaveOSDConfig();
    //返回当前字幕所在行
    int GetOSDIndex();

    //获得报警值上下限
    void GetAlarmValue(int &lowValue,int &highValue,int index);

    //获得限定值上下限
    void GetLimitValue(int &lowValue,int &highValue,int index);

protected:
    bool eventFilter(QObject *, QEvent *);

private:
    void InitUI();
    bool OSDDataCheck(int p_Row);
    void LoadOSDCfg();
    void ResetConfig();
    void ExitSettings();
    void LoadOSDPosition();
    void Jump2RowOSD(bool p_needCjeck, QModelIndex p_idx);
    void CreateOSD2Save(int p_row);

    void SetPage(int p_idx);

    void EnableOSDPosition(bool p_enable);
    void SetPosFont();
    void SetOSD(int p_idx);
    bool SaveCalibrationData();
    void GetAB(int p_realLow, int p_realHigh, int p_setLow, int p_setHigh, float &p_A, float &p_B);
    void SetCalibrationValue(int p_type, Srod::Device::CalibratingParam p_data);

    void BuildNameRule();

    void LoadSystemCfg();
    void UpdateOSDUI(int p_row);
    void UpdateOSDTable();

    void GetVideoPropertySilder();
    void SetVideoPropertySilder(int p_idx, int p_val);
    QString convertToRangeStr(int row, int col);
    void FillDefaultValue();
    void SetOsdValue(Srod::PipeVideo::VideoOSD* newOSD, bool p_value, int p_row);

public slots:
    void SlotOSDPosition(bool p_checked);
    void SlotGetVideoProprety(VideoProperty p_attr);
    void SlotChangeChannel(int p_channel);
    void SlotConnectSerial(int p_type, QString p_str, int p_baud);
    //保存验证码
     void SlotSaveCode(QString code, QString time);
     void UpdatePreview(bool status);
     //更新备注
     void SlotUpdateRemark(Srod::PipeVideo::VideoOSDList OSDdata);
     //亮度设置
     void on_BrightnessValue_editingFinished();
     void on_ContrastValue_editingFinished();
     void on_HueValue_editingFinished();
     void on_SaturationValue_editingFinished();
     void on_SharpnessValue_editingFinished();


private slots:
    void on_CloseBtn_clicked();
    void on_CancelBtn_clicked();
    void on_SaveBtn_clicked();

    void on_OSDSetBtn_clicked(bool checked);
    void on_SystemSetBtn_clicked(bool checked);
    void on_UserSetBtn_clicked(bool checked);
    void on_OtherSetBtn_clicked(bool checked);
    void on_AdvancedSetBtn_clicked(bool checked);
    void on_OSDFirstBtn_clicked();
    void on_OSDPreBtn_clicked();
    void on_OSDNextBtn_clicked();
    void on_OSDLastBtn_clicked();
    void on_OSDAddBtn_clicked();
    void on_OSDDeleteBtn_clicked();
    void on_OSDExportBtn_clicked();
    void on_OSDHeadBtn_clicked(bool checked);
    void on_OSDBodyBtn_clicked(bool checked);
    void on_OSDTailBtn_clicked(bool checked);
    void on_TaskNumValue_textChanged(const QString &arg1);
    void on_TestCompanyValue_textChanged(const QString &arg1);
    void on_StartNoValue_textChanged(const QString &arg1);
    void on_StopNoValue_textChanged(const QString &arg1);
    void on_WellDeepValue_textChanged(const QString &arg1);
    void on_TestingStaffValue_textChanged(const QString &arg1);
    void on_TestingDirectionValue_currentTextChanged(const QString &arg1);
    void on_TestDateValue_textChanged(const QString &arg1);
    void on_PipeTypeValue_currentTextChanged(const QString &arg1);
    void on_PipeMaterialValue_currentTextChanged(const QString &arg1);
    void on_PipeLengthValue_textChanged(const QString &arg1);
    void on_PipeDiameterValue_textChanged(const QString &arg1);
    void on_LongitudeValue_textChanged(const QString &arg1);
    void on_LatitudeValue_textChanged(const QString &arg1);
    void on_AltitudeValue_textChanged(const QString &arg1);
    void on_RemarkValue_textChanged(const QString &arg1);

    void on_FilePathBtn_clicked();
    void on_BrightnessSlider_valueChanged(int value);
    void on_ContrastSlider_valueChanged(int value);
    void on_HueSlider_valueChanged(int value);
    void on_SaturationSlider_valueChanged(int value);
    void on_SharpnessSlider_valueChanged(int value);
    void on_ResetBtn_clicked();
    void on_HFlipBtn_clicked(bool checked);
    void on_VFlipBtn_clicked(bool checked);
    //更改激活码
    void on_ProbationBtn_clicked();
    //崩溃日志提交
    void on_CrashBtn_clicked();
    void on_OSDTableWidget_pressed(const QModelIndex &index);
    void on_TestingLocationValue_textChanged(const QString &arg1);
    void on_TaskNameValue_textChanged(const QString &arg1);

    void on_OSDTabWidget_tabBarClicked(int index);
    void on_FontSizeCBox_currentIndexChanged(const QString &arg1);
    void on_FontsCBox_currentIndexChanged(const QString &arg1);
    void on_FontColorCBox_currentIndexChanged(const int &arg1);
    void on_OSDColorBtn_clicked();

    void on_JpgCBox_stateChanged(int arg1);
    void on_PngCBox_stateChanged(int arg1);
    void on_Mp4CBox_stateChanged(int arg1);
    void on_AviCBox_stateChanged(int arg1);
    void on_CalibrationTableWidget_itemPressed(QTableWidgetItem *item);
    void on_LiftZeroBtn_clicked();
    void on_LiftUpBtn_pressed();
    void on_LiftUpBtn_released();
    void on_LiftDownBtn_pressed();
    void on_LiftDownBtn_released();
    void on_PtzCenterBtn_clicked();
    void on_MeasureLBtn_clicked(bool checked);
    void on_MeasureHBtn_clicked(bool checked);
    void on_MeasureLValue_textChanged(const QString &arg1);
    void on_MeasureHValue_textChanged(const QString &arg1);
    void on_CalibrationLValue_textChanged(const QString &arg1);
    void on_CalibrationHValue_textChanged(const QString &arg1);
    void on_StopLValue_textChanged(const QString &arg1);
    void on_StopHValue_textChanged(const QString &arg1);
    void on_WanningLValue_textChanged(const QString &arg1);
    void on_WanningHValue_textChanged(const QString &arg1);
    void on_AValue_textChanged(const QString &arg1);
    void on_BValue_textChanged(const QString &arg1);

    void on_TasknameCBox_stateChanged(int arg1);
    void on_TaskNumCBox_stateChanged(int arg1);
    void on_StartNoBox_stateChanged(int arg1);
    void on_PipediameterCBox_stateChanged(int arg1);
    void on_TestPositionBox_stateChanged(int arg1);
    void on_TestdirectionCBox_stateChanged(int arg1);
    void on_PipeTypeCBox_stateChanged(int arg1);
    void on_PipematerialCBox_stateChanged(int arg1);
    void on_DistanceCBox_currentIndexChanged(const QString &arg1);
    void on_SetDefaultBtn_clicked();
    void on_JoystickBtn_clicked();

signals:
    void SigCalibrationCtrl(int p_type);
    void SigStartCalibration(int p_type, bool p_start);
    void SigSaveCalibration(int p_type,  Srod::Device::CalibratingParam p_data);
    void SigUpdateOSD();

    void SigInitHCNetSDK();
    void SigUninitHCNetSDK();
    void SigSetVideoProprety(VideoProperty p_attr);
    void SigGetVideoProprety();
    void SigStartVideoPreview();
    void SigStopVideoPreview();
    void SigSetVideoMirror(int p_attr);
    void SigJoystick(int p_type, QString p_serial, int baud);
    //void SigJoystickCmd(int p_type, QByteArray p_data);
    void SigLanguageChange(int p_type);
    void SigThemeChange(int p_type);
    //模拟预览
    void SigAngPreview(long long PlayerID,long long MediaHandle,long long wid);
    //usb摄像头预览
    void SigUsbPreview(long long PlayerID,long long MediaHandle);
    //发送锁/解锁机指令
    void SignalsLockOn(char * cableVal);
    //主窗口保存验证码
    void SigSaveCode(QString code, QString time);
    //设置界面保存标定数据，主界面查询标定数据，适配100a车体
    void SigSaveCali(int p_type);

    //新增暂时断开遥控盒连接的信号
    void SigDisconnectJoy(bool flag);

    //手柄修改配置
    void SigUpdateHandle(QString strstr);

    //设置页面的消息
     void SigCmd(Srod::Device::CABLE_CAR_CTRL p_CmdType, char* p_Value, int p_Len);

     //查询
     void SigQueryCmd(int type);

public:
    int m_CalibrationValue;
    float m_CalibrationA[8];
    float m_CalibrationB[8];
    float m_StopLValue = 0;  //停止低值
    float m_StopHValue = 200; //停止高值
    long long m_SourceMedia = 0; //源视频的媒体源句柄
    long long m_RearMedia = 0; //源视频的媒体源句柄
    QDialog* m_VideoLab;
    bool m_isPreview; //是否已经创建预览界面
    long long m_MainPlayerID = 0;

private:
    Ui::SettingDialog *ui;
    Srod::PipeVideo::PVConfig m_SystemCfg;
    Srod::PipeVideo::UserList m_UserList;
    Srod::PipeVideo::User m_CurrentUser;

    /*------------------------------------------OSD-----------------------------------*/
    QTableWidget *m_OSDTable;
    Srod::PipeVideo::VideoOSDList m_OSDdata;
    Srod::PipeVideo::VideoOSDList m_LastOSDPos;
    QModelIndex    m_CurrentOSDIdx;
    QList<QLabel*> m_PointList;
    QList<std::string> m_OSDNameList;
    QList<QWidget*> m_OSDTitleList;
    int m_CurrentOSDTitle;
    int m_HeadOSDTime;
    int m_BodyOSDTime;
    int m_TailOSDTime;
    QList<QListWidgetItem*> m_OSDItemList;
    QList<QString> m_OSDTitleHead;
    QList<QLabel*> m_OSDPosition;
    QString m_CurrFonts;
    uint m_CurrFontSize;
    QString m_CurrColor;
    QMap<int, QString> m_OSDheadTitleMap;

    /*---------------------------------------Calibrating--------------------------------*/
    QList<Srod::Device::CalibratingParam*> m_CalibList;
    Srod::Device::CalibratingParam m_MeterCalib;
    Srod::Device::CalibratingParam m_TopPressure;
    Srod::Device::CalibratingParam m_DownPressure;
    Srod::Device::CalibratingParam m_LiftPressure;
    Srod::Device::CalibratingParam m_PitchAngle;
    Srod::Device::CalibratingParam m_RollAngle;
    Srod::Device::CalibratingParam m_Height;
    Srod::Device::CalibratingParam m_PtzPressure;
    int m_CalibCurrentRow;

    /*---------------------------------------system file set--------------------------------*/
    QList<QCheckBox*> m_NameRuleObjList;
    uchar m_NameRule[8];
    QString m_CurrentNameRule;
    QString m_CablecarVer;
    QString m_CarTopVer;
    QString m_CarLowVer;
    QString m_PtzVer;

    /*---------------------------------------other set--------------------------------*/
    VideoProperty m_VideoProperty;

    QThread* m_PreviewThread;
    PreviewThread* m_PreviewObj;

    long long m_PlayerID = 0;
    long long m_MediaHandle = 0; //句柄
    WarningDialog *m_WarningDialog;
    //剩余上锁时间
    int m_LockTime;
    //过期日期
    QString m_EndTime;
    WaitDialog *m_WaitDialog = nullptr;
    bool m_usbPreview = false;
    long long m_wid = 0;
    bool m_isBatch;
 //   QTimer * pSwitchPage;
    QString m_strstr; //手柄配置项

    //辅助放线widget
    PullDialog * m_PullDialog;


};

#endif // SETTINGDIALOG_H
