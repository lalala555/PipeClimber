#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include "registerdialog.h"
#include "machinecodedialog.h"
#include "connectdialog.h"

#define PVCONFIG_MAXLENGTH 2048

namespace Ui {
class LoginDialog;
}

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(Srod::PipeVideo::PVConfig* p_cfg, QWidget *parent = nullptr);
    ~LoginDialog();

    void ClearLogin();

private slots:
    void InitUI();

    void on_RegisterBtn_clicked();
    void on_LoginBtn_clicked();
    void on_MachineCodeBtn_clicked();
    void on_LostPwdBtn_clicked();

private:
    bool Login(char* p_user, char* p_pwd);
    void SaveCfg();
    void OpenConnectDialog();

private:
    Ui::LoginDialog *ui;

    RegisterDialog *m_RegisterDialog;
    RegisterDialog *m_LostPwdDialog;
    MachineCodeDialog *m_MachineDialog;
    ConnectDialog *m_ConnectDialog;
    Srod::PipeVideo::SYSTEM_THEME_TYPE m_Theme;
    Srod::PipeVideo::PVConfig* m_Cfg;
};

#endif // LOGINDIALOG_H
