#include "checkwidgetitem.h"
#include "ui_checkwidgetitem.h"
#include <QRandomGenerator>
#include "common.h"

CheckWidgetItem::CheckWidgetItem(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CheckWidgetItem)
{
    ui->setupUi(this);
   // LoadStyleSheet(this, ":/uistyle/media/item.qss");
    //this->setWindowFlag(Qt::FramelessWindowHint);
   // this->setAttribute(Qt::WA_TranslucentBackground, true);
}

CheckWidgetItem::~CheckWidgetItem()
{
    delete ui;
}

void CheckWidgetItem::SetTitle(QString &text)
{
    ui->TextLab->setText(text);
}

void CheckWidgetItem::SetDescribe(QString &text)
{
    ui->DiscribeLab->setText(text);
}
