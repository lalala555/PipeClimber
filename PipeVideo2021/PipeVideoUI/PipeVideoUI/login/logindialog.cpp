#include "logindialog.h"
#include "ui_logindialog.h"
#include "QMouseEvent"
#include "UIstyle.h"
#include "QDebug"
#include "SrodPipeVideoApi.h"
#include "SrodError.pb.h"
#include "QRegExpValidator"
#include "qresource.h"
#include "PBSerializer.h"


LoginDialog::LoginDialog(Srod::PipeVideo::PVConfig* p_cfg, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoginDialog)
  , m_RegisterDialog(nullptr)
  , m_LostPwdDialog(nullptr)
  , m_MachineDialog(nullptr)
  , m_ConnectDialog(nullptr)
  , m_Cfg(nullptr)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setWindowTitle("PipeClimber");
    m_Cfg = p_cfg;
    m_Theme = m_Cfg->theme();
    InitUI();
}

LoginDialog::~LoginDialog()
{
    delete ui;
}

void LoginDialog::ClearLogin()
{
    if(m_ConnectDialog != nullptr)
    {
        m_ConnectDialog->hide();
        m_ConnectDialog->close();
        m_ConnectDialog->deleteLater();
        delete m_ConnectDialog;
    }
    m_ConnectDialog = nullptr;
}

void LoginDialog::InitUI()
{
    QRegExpValidator* userRule = new QRegExpValidator(QRegExp("^[0-9A-Za-z_]+$"), this);
    LoadStyleSheet(this, ":/uistyle/login/login.qss");
    //英文版需要更换图片
    if(m_Cfg->language() == "en" )
    {
        ui->LoginTopLabel->setStyleSheet("border-image: url(:/ImageResources/login/login-title_en.png);");
    }
    ui->UserLEdit->setValidator(userRule);
    if(m_Cfg->remember_password())
        ui->PwdCheck->setChecked(true);
    if(m_Cfg->record_title())
        ui->TitleCheck->setChecked(true);
}

void LoginDialog::on_RegisterBtn_clicked()
{
    m_RegisterDialog = new RegisterDialog(TYPE_REGISTER, m_Theme);
    m_RegisterDialog->exec();
    delete m_RegisterDialog;
    m_RegisterDialog = nullptr;
}

void LoginDialog::on_LoginBtn_clicked()
{
    std::string UserVal = ui->UserLEdit->text().toStdString();
    std::string PwdVal = ui->PwdLEdit->text().toStdString();
    if(UserVal.length() < 1)
    {
        return;
    }
    else if(PwdVal.length() < 1)
    {
        return;
    }
    if(Login((char*)UserVal.c_str(), (char*)PwdVal.c_str()))
    {
        SaveCfg();
        done(QDialog::Accepted);
        close();
        OpenConnectDialog();
    }
}

void LoginDialog::on_MachineCodeBtn_clicked()
{
    m_MachineDialog = new MachineCodeDialog();
    int nRet = m_MachineDialog->exec();
    if(nRet == QDialog::Accepted)
    {
        SaveCfg();
        done(QDialog::Accepted);
        close();
        OpenConnectDialog();
    }
    delete m_MachineDialog;
    m_MachineDialog = nullptr;
}

void LoginDialog::on_LostPwdBtn_clicked()
{
    m_LostPwdDialog = new RegisterDialog(TYPE_LOSTPWD, m_Theme);
    m_LostPwdDialog->exec();
    delete m_LostPwdDialog;
    m_LostPwdDialog = nullptr;
}

bool LoginDialog::Login(char *p_user, char *p_pwd)
{
    switch(SROD_PV_Login(p_user, p_pwd))
    {
    case Srod::Error::SROD_ERR_WRONG_PASSWORD:
        return false;
    case Srod::Error::SROD_ERR_NOT_FOUND:
        return false;
    case Srod::Error::SROD_ERR_SUCCESS:
        break;
    }
    return true;
}

void LoginDialog::SaveCfg()
{
    bool needSave = false;
    if(ui->TitleCheck->isChecked() != m_Cfg->record_title())
    {
        m_Cfg->set_record_title(ui->TitleCheck->isChecked());
        needSave = true;
    }
    else if(ui->PwdCheck->isChecked() != m_Cfg->remember_password())
    {
        m_Cfg->set_remember_password(ui->PwdCheck->isChecked());
        needSave = true;
    }
    if(!needSave)
        return;
    char buf[PVCONFIG_MAXLENGTH] = { 0 };
    int len = PVCONFIG_MAXLENGTH;
    PBSerializer<Srod::PipeVideo::PVConfig>::SerializeToArray(*m_Cfg, buf, &len);
    SROD_PV_SaveConfig(buf, len);
}

void LoginDialog::OpenConnectDialog()
{
    m_ConnectDialog = new ConnectDialog();
    m_ConnectDialog->show();
}
