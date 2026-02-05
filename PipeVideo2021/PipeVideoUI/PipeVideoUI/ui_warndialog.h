/********************************************************************************
** Form generated from reading UI file 'warndialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WARNDIALOG_H
#define UI_WARNDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_WarnDialog
{
public:
    QLabel *TitleLab;
    QLabel *BottomLab;
    QLabel *label;
    QPushButton *CloseBtn;
    QLabel *IconLab;
    QLabel *TextLab;
    QLabel *DescribeLab;
    QPushButton *NoTipBtn;
    QPushButton *OkBtn;

    void setupUi(QDialog *WarnDialog)
    {
        if (WarnDialog->objectName().isEmpty())
            WarnDialog->setObjectName(QString::fromUtf8("WarnDialog"));
        WarnDialog->resize(400, 300);
        TitleLab = new QLabel(WarnDialog);
        TitleLab->setObjectName(QString::fromUtf8("TitleLab"));
        TitleLab->setGeometry(QRect(0, 0, 401, 51));
        BottomLab = new QLabel(WarnDialog);
        BottomLab->setObjectName(QString::fromUtf8("BottomLab"));
        BottomLab->setGeometry(QRect(0, 250, 401, 51));
        label = new QLabel(WarnDialog);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(20, 10, 91, 31));
        CloseBtn = new QPushButton(WarnDialog);
        CloseBtn->setObjectName(QString::fromUtf8("CloseBtn"));
        CloseBtn->setGeometry(QRect(354, 10, 31, 31));
        IconLab = new QLabel(WarnDialog);
        IconLab->setObjectName(QString::fromUtf8("IconLab"));
        IconLab->setGeometry(QRect(30, 100, 81, 81));
        TextLab = new QLabel(WarnDialog);
        TextLab->setObjectName(QString::fromUtf8("TextLab"));
        TextLab->setGeometry(QRect(140, 90, 201, 31));
        DescribeLab = new QLabel(WarnDialog);
        DescribeLab->setObjectName(QString::fromUtf8("DescribeLab"));
        DescribeLab->setGeometry(QRect(140, 130, 211, 81));
        NoTipBtn = new QPushButton(WarnDialog);
        NoTipBtn->setObjectName(QString::fromUtf8("NoTipBtn"));
        NoTipBtn->setGeometry(QRect(70, 260, 91, 31));
        OkBtn = new QPushButton(WarnDialog);
        OkBtn->setObjectName(QString::fromUtf8("OkBtn"));
        OkBtn->setGeometry(QRect(220, 262, 91, 31));

        retranslateUi(WarnDialog);

        QMetaObject::connectSlotsByName(WarnDialog);
    } // setupUi

    void retranslateUi(QDialog *WarnDialog)
    {
        WarnDialog->setWindowTitle(QCoreApplication::translate("WarnDialog", "Dialog", nullptr));
        TitleLab->setText(QString());
        BottomLab->setText(QString());
        label->setText(QCoreApplication::translate("WarnDialog", "\346\217\220\347\244\272", nullptr));
        CloseBtn->setText(QCoreApplication::translate("WarnDialog", "PushButton", nullptr));
        IconLab->setText(QString());
        TextLab->setText(QString());
        DescribeLab->setText(QString());
        NoTipBtn->setText(QCoreApplication::translate("WarnDialog", "\344\270\215\345\206\215\346\217\220\347\244\272", nullptr));
        OkBtn->setText(QCoreApplication::translate("WarnDialog", "\346\210\221\345\267\262\347\237\245\346\231\223", nullptr));
    } // retranslateUi

};

namespace Ui {
    class WarnDialog: public Ui_WarnDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WARNDIALOG_H
