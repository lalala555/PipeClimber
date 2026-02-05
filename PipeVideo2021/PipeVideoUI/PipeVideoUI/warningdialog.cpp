#include "warningdialog.h"
#include "ui_warningdialog.h"
#include "common.h"

WarningDialog::WarningDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::WarningDialog)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground, true);
    //setWindowFlags(Qt::WindowStaysOnTopHint);
    LoadStyleSheet(this, ":/uistyle/other/warning.qss");
}

WarningDialog::~WarningDialog()
{
    delete ui;
}

void WarningDialog::SetTitle(QString p_text)
{
    ui->TitleLab->clear();
    ui->TitleLab->setText(p_text);
}

void WarningDialog::SetBody(QString p_text)
{
    ui->BodyLab->clear();
    ui->BodyLab->setText(p_text);
}

void WarningDialog::setBtnName(QString p_text)
{
     ui->OkBtn->setText(tr("强制退出"));
}

void WarningDialog::on_CancelBtn_clicked()
{
    done(QDialog::Rejected);
    close();
}

void WarningDialog::on_OkBtn_clicked()
{
    done(QDialog::Accepted);
    close();
}
