#ifndef WARNDIALOG_H
#define WARNDIALOG_H

#include <QDialog>
#include <QTimer>

namespace Ui {
class WarnDialog;
}

struct  CheckItem
{
    int id;  //自检项id
    int Level;  //等级 1正常 2警告 3严重
    int type;   //自检类型
    QString titletext; //具体value
    QString describe;  //描述
};

enum WarningType
{
    PtzNo = 1,
    CarNo,
    CableCarNo,
    PtzPressHigh,
    PtzPressLow,
    CarPressHigh,
    CarPressLow,
    MotorTHigh,
    DriveTHigh,
    CarBatteryLow,
    Angle1High,
    Angle2High,
    Angle1Low,
    Angle2Low,
    MeterHigh,
    MeterLow,
    CableCarBatteryLow,
    MemoryLow
};
class WarnDialog : public QDialog
{
    Q_OBJECT

public:
    explicit WarnDialog(QWidget *parent = nullptr);
    ~WarnDialog();

    void ReStartTimer();

    void SetText(const QString &text);
    void SetDescribe(const QString &text);
    void SetTitle(const QString &text);
    void SetBtnText(const QString &btn1text,const QString &btn2text);

private slots:
    void SlotsUpdateTime();
    void on_OkBtn_clicked();
    void on_NoTipBtn_clicked();
    void on_CloseBtn_clicked();

private:
    Ui::WarnDialog *ui;
    QTimer * m_ReTimer;
    int m_MaxTime;
    int m_WariningType;
};


#endif // WARNDIALOG_H
