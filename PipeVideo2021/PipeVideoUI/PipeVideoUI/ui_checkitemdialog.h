/********************************************************************************
** Form generated from reading UI file 'checkitemdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHECKITEMDIALOG_H
#define UI_CHECKITEMDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <switchbutton.h>

QT_BEGIN_NAMESPACE

class Ui_CheckItemDialog
{
public:
    QLabel *TilteLab;
    QPushButton *CloseBtn;
    QLabel *TilteLab_2;
    QListWidget *listWidget;
    SwitchButton *SwitchWidget;

    void setupUi(QDialog *CheckItemDialog)
    {
        if (CheckItemDialog->objectName().isEmpty())
            CheckItemDialog->setObjectName(QString::fromUtf8("CheckItemDialog"));
        CheckItemDialog->resize(965, 624);
        CheckItemDialog->setStyleSheet(QString::fromUtf8(""));
        TilteLab = new QLabel(CheckItemDialog);
        TilteLab->setObjectName(QString::fromUtf8("TilteLab"));
        TilteLab->setGeometry(QRect(0, 0, 965, 57));
        CloseBtn = new QPushButton(CheckItemDialog);
        CloseBtn->setObjectName(QString::fromUtf8("CloseBtn"));
        CloseBtn->setGeometry(QRect(890, 10, 41, 41));
        TilteLab_2 = new QLabel(CheckItemDialog);
        TilteLab_2->setObjectName(QString::fromUtf8("TilteLab_2"));
        TilteLab_2->setGeometry(QRect(0, 70, 965, 41));
        listWidget = new QListWidget(CheckItemDialog);
        listWidget->setObjectName(QString::fromUtf8("listWidget"));
        listWidget->setGeometry(QRect(20, 120, 921, 491));
        listWidget->setStyleSheet(QString::fromUtf8(""));
        SwitchWidget = new SwitchButton(CheckItemDialog);
        SwitchWidget->setObjectName(QString::fromUtf8("SwitchWidget"));
        SwitchWidget->setGeometry(QRect(820, 70, 111, 41));

        retranslateUi(CheckItemDialog);

        QMetaObject::connectSlotsByName(CheckItemDialog);
    } // setupUi

    void retranslateUi(QDialog *CheckItemDialog)
    {
        CheckItemDialog->setWindowTitle(QCoreApplication::translate("CheckItemDialog", "Dialog", nullptr));
        TilteLab->setText(QCoreApplication::translate("CheckItemDialog", "     \350\256\276\345\244\207\350\207\252\346\243\200", nullptr));
        CloseBtn->setText(QString());
        TilteLab_2->setText(QCoreApplication::translate("CheckItemDialog", "      2\346\235\241\345\274\202\345\270\270\346\217\220\351\206\222", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CheckItemDialog: public Ui_CheckItemDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHECKITEMDIALOG_H
