#include "photoformen.h"
#include "ui_photoformen.h"
#include "common.h"

PhotoFormEn::PhotoFormEn(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PhotoFormEn)
{
    ui->setupUi(this);
    LoadStyleSheet(this, ":/uistyle/media/photoformen.qss");
    QRegExpValidator* NumRule = new QRegExpValidator(QRegExp("^[0-9]+$"), this);
    QRegExpValidator* wordRule = new QRegExpValidator(QRegExp("[a-zA-Z0-9.@#%*+/,':!&()_+-=]+$"), this);
    QDoubleValidator* decimalRule = new QDoubleValidator(-9999.999, 99999.999, 3, this);
    ui->DistanceValEn->setValidator(decimalRule);
    ui->CodeValEn->setValidator(wordRule);
    ui->FirstValEn->setValidator(wordRule);
    ui->SecondValEn->setValidator(wordRule);
    ui->PercentValEn->setValidator(NumRule);
    ui->JointValEn->setValidator(wordRule);
    ui->LocationValEn1->setValidator(wordRule);
    ui->LocationValEn2->setValidator(wordRule);

}

PhotoFormEn::~PhotoFormEn()
{
    delete ui;
}

void PhotoFormEn::InitText(Srod::PipeVideo::Bug *p_bugInfo)
{
    ui->DistanceValEn->setText(QString::number(p_bugInfo->distance_en(), 'f', 3));
    ui->RefValueEn->setPlainText(p_bugInfo->videoref().c_str());
    ui->CodeValEn->setText(p_bugInfo->sub_code().c_str());
    ui->ModifierCBoxEn->setCurrentIndex(ui->ModifierCBoxEn->findText(p_bugInfo->modifier().c_str()));
    ui->ContinuousCBoxEn->setCurrentIndex(ui->ContinuousCBoxEn->findText(p_bugInfo->continuous().c_str()));
    ui->ValueCBoxEn->setCurrentIndex(ui->ValueCBoxEn->findText(p_bugInfo->bug_size().c_str()));
    ui->FirstValEn->setText(p_bugInfo->bug_first().c_str());
    ui->SecondValEn->setText(p_bugInfo->bug_second().c_str());
    ui->PercentValEn->setText(QString(p_bugInfo->bug_precent()));
    ui->JointValEn->setText(p_bugInfo->joint().c_str());
    ui->LocationValEn1->setText(p_bugInfo->location_start().c_str());
    ui->LocationValEn2->setText(p_bugInfo->loaction_stop().c_str());
    ui->RemarksValEn->setText(p_bugInfo->remarks_en().c_str());
}

void PhotoFormEn::GetText(Srod::PipeVideo::Bug *p_bugInfo)
{
    p_bugInfo->set_distance_en(ui->DistanceValEn->text().toFloat());
    p_bugInfo->set_videoref(ui->RefValueEn->toPlainText().toStdString());
    p_bugInfo->set_modifier(ui->ModifierCBoxEn->currentText().toStdString());
    p_bugInfo->set_continuous(ui->ContinuousCBoxEn->currentText().toStdString());
    p_bugInfo->set_bug_size(ui->ValueCBoxEn->currentText().toStdString());
    p_bugInfo->set_bug_first(ui->FirstValEn->text().toStdString());
    p_bugInfo->set_bug_second(ui->SecondValEn->text().toStdString());
    p_bugInfo->set_bug_precent(ui->PercentValEn->text().toInt());
    p_bugInfo->set_joint(ui->JointValEn->text().toStdString());
    p_bugInfo->set_location_start(ui->LocationValEn1->text().toStdString());
    p_bugInfo->set_loaction_stop(ui->LocationValEn2->text().toStdString());
    p_bugInfo->set_remarks_en(ui->RemarksValEn->toPlainText().toStdString());
}

void PhotoFormEn::on_RefValueEn_textChanged()
{
    if(ui->RefValueEn->toPlainText().count() > 20)
    {
        QString temp = ui->RefValueEn->toPlainText();
        temp.chop(ui->RefValueEn->toPlainText().count() - 400);
        ui->RefValueEn->setPlainText(temp);
        QTextCursor cursor = ui->RefValueEn->textCursor();
        cursor.movePosition(QTextCursor::End);
        ui->RefValueEn->setTextCursor(cursor);
    }
}

void PhotoFormEn::on_RemarksValEn_textChanged()
{
    if(ui->RemarksValEn->toPlainText().count() > 400)
    {
        QString temp = ui->RemarksValEn->toPlainText();
        temp.chop(ui->RemarksValEn->toPlainText().count() - 400);
        ui->RemarksValEn->setPlainText(temp);
        QTextCursor cursor = ui->RemarksValEn->textCursor();
        cursor.movePosition(QTextCursor::End);
        ui->RemarksValEn->setTextCursor(cursor);
    }
}
