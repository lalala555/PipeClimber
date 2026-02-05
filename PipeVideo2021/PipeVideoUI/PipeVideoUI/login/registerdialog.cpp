#include "registerdialog.h"
#include "ui_registerdialog.h"
#include "qtranslator.h"
#include "QRegExpValidator"



RegisterDialog::RegisterDialog(uint8_t p_DialogType, Srod::PipeVideo::SYSTEM_THEME_TYPE p_theme, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::RegisterDialog)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground, true);
    m_DialogType = p_DialogType;
    m_Theme = p_theme;
    InitUI();
}

RegisterDialog::~RegisterDialog()
{
    delete ui;
}

void RegisterDialog::InitUI()
{
    QPalette palette = ui->PhoneLEdit->palette();
    if(m_Theme == Srod::PipeVideo::THEME_LIGHT)
    {
        palette.setColor(QPalette::Normal, QPalette::PlaceholderText, QColor(QRgb(0x00637EA2)));
    }
    else if(m_Theme == Srod::PipeVideo::THEME_DARK)
    {
        palette.setColor(QPalette::Normal, QPalette::PlaceholderText, QColor(QRgb(0x001C9BD9)));
    }
    LoadStyleSheet(this, ":/uistyle/login/subpage.qss");
    ui->PhoneLEdit->setPlaceholderText(tr("请输入手机号"));
    QRegExpValidator* ruleNum = new QRegExpValidator(QRegExp("^[0-9]+$"), this);
    ui->PhoneLEdit->setValidator(ruleNum);
    ui->VerifyLEdit->setValidator(ruleNum);
    if(m_DialogType == TYPE_LOSTPWD)
    {
        ui->TitleLabel->setText(tr("找回密码"));
        ui->PwdLabel->setText(tr("新密码"));
        ui->RegisterBtn->setText(tr("确认更改密码"));
        ui->RegisterBtn->setGeometry(227, 387, 146, 36);
    }
     ui->PhoneLEdit->setPalette(palette);
}

void RegisterDialog::on_VerifyBtn_clicked()
{

}

void RegisterDialog::on_RegisterBtn_clicked()
{

}

void RegisterDialog::on_CloseBtn_clicked()
{
    close();
}
