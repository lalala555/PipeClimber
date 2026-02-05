#ifndef CHECKITEMDIALOG_H
#define CHECKITEMDIALOG_H

#include <QDialog>
#include "checkwidgetitem.h"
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
namespace Ui {
class CheckItemDialog;
}

class CheckItemDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CheckItemDialog(QWidget *parent = nullptr);
    ~CheckItemDialog();
private slots:
    void on_CloseBtn_clicked();
    void onSwitchToggled(bool checked);
public slots:
    void SlotUpdateCheckItem(QList<CheckItem> &checkitemlist);
signals:
    void SigUpdateMainPic(bool isNormal);
private:
    int m_WarningItem;


private:
    Ui::CheckItemDialog *ui;
};

#endif // CHECKITEMDIALOG_H
