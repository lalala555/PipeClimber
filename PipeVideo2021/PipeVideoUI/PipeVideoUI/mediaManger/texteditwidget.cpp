#include "texteditwidget.h"
#include "ui_texteditwidget.h"

TextEditWidget::TextEditWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::TextEditWidget)
{
    ui->setupUi(this);
  //  connect(ui->lineEdit,SIGNAL(editingFinished()),this,SLOT(TextEditFinished()));
    connect(ui->lineEdit,SIGNAL(returnPressed()),this,SLOT(TextEditFinished()));
    ui->lineEdit->setStyleSheet("background:transparent;color:#FF0000;border:3px dashed #000000");
}

TextEditWidget::~TextEditWidget()
{
    delete ui;
}

QString TextEditWidget::GetText()
{
    return ui->lineEdit->text();
}

void TextEditWidget::clear()
{
    ui->lineEdit->clear();
}

QFont TextEditWidget::GetFont()
{
   QFont ss = ui->lineEdit->font();
   return ui->lineEdit->font();
}

void TextEditWidget::TextEditFinished()
{
  QString text = ui->lineEdit->text();
  emit TextFinished(text);
}
