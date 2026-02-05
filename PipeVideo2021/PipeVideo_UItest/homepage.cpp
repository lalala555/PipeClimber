#include "homepage.h"
#include "ui_homepage.h"
#include "QDebug"
#include <QPixmap>
#include <QBitmap>
#include "UIstyle.h"
#include "filedialog.h"

HomePage::HomePage(QDialog *parent) :
    QDialog(parent),
    ui(new Ui::HomePage)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setWindowModality(Qt::ApplicationModal);
    //ui->BottomWidget->setAttribute(Qt::WA_TranslucentBackground, true);
    //this->setAttribute(Qt::WA_TranslucentBackground, true);
    //this->statusBar()->hide();
    QPixmap powerImage;
    powerImage.load(":/resource/homepage_dark/home-foot-duan2.png");
    ui->PowerBtn->resize(powerImage.size());
    ui->PowerBtn->setMask(powerImage.mask());
}

HomePage::~HomePage()
{
    delete ui;
}

void HomePage::on_PowerBtn_clicked()
{
    qDebug()<<" is power btn";
}

void HomePage::on_OpenfileTopBtn_pressed()
{
    ui->OpnefileBtn->setStyleSheet(DARK_HOMEPAGE_FILEBTN_ON_STYLE);
    ui->OpenfileLabel->setStyleSheet("color: rgb(85, 170, 255);");
}

void HomePage::on_OpenfileTopBtn_released()
{
    ui->OpnefileBtn->setStyleSheet(DARK_HOMEPAGE_FILEBTN_STYLE);
    ui->OpenfileLabel->setStyleSheet("color: rgb(255, 255, 255);");
}

void HomePage::on_OpenfileTopBtn_clicked()
{
    FileDialog fileDialog(this);
    fileDialog.show();
    fileDialog.exec();
}
