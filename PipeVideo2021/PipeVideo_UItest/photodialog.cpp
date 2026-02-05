#include "photodialog.h"
#include "ui_photodialog.h"

PhotoDialog::PhotoDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PhotoDialog)
{
    ui->setupUi(this);
    QPixmap firstImage("D:\\records\\SHENZHEN_SROD_REPORT_TEST\\_W3~W4_20210901162454.jpg");
    ui->PhotoLabel->setPixmap(firstImage.scaled(1000, 618));
}

PhotoDialog::~PhotoDialog()
{
    delete ui;
}

void PhotoDialog::on_pushButton_2_clicked()
{
    close();
}
