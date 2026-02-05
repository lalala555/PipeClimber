#ifndef JOYSTICKSETTINGDIALOG_H
#define JOYSTICKSETTINGDIALOG_H

#include <QDialog>
#include "cjoystick.h"
#include <QMap>

namespace Ui {
class JoystickSettingDialog;
}

class JoystickSettingDialog : public QDialog
{
    Q_OBJECT

public:
    explicit JoystickSettingDialog(QString settingsStr, QWidget *parent = 0);
    ~JoystickSettingDialog();
    QString widget_settings();
    QMap<QString, QString> createMapKeys();
    QList<int> vidAndPid(void);

private slots:
    void on_closeButton_clicked();
    void on_okButton_clicked();
    void on_cancelButton_clicked();
    void on_setDefaultButton_clicked();
    void on_searchDevButton_clicked();
    void on_testDevButton_clicked(bool checked);
    void on_devsComboBox_currentIndexChanged(int index);

    // FOR joystick io
    void connected_slot();
    void disconnected_slot();
    void key_slot(QString key, int val1, int val2, int val3);

private:
    void widget_load(QString settingsStr);
    void resetUI(QWidget *pWidget);
    void resizeChildrenWidget(QWidget *pWidget,float scale);
signals:
    void SigConnectSerial(int p_type, QString vid, int pid);
    void sig_key(int p_type, QString vid, int pid);
public:
    QString dev;
private:
    Ui::JoystickSettingDialog *ui;

    CJoystick *joystick;
    QStringList devsInfo;
    QStringList keyItems;

    QMap<QString, QString> customKeys;

    QPoint testLeftStickCenterP;
    QPoint testRightStickCenterP;
};

#endif // JOYSTICKSETTINGDIALOG_H
