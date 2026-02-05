/********************************************************************************
** Form generated from reading UI file 'waitdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WAITDIALOG_H
#define UI_WAITDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_WaitDialog
{
public:
    QPushButton *CancelBtn;
    QLabel *GifLab;
    QLabel *TipLab;

    void setupUi(QDialog *WaitDialog)
    {
        if (WaitDialog->objectName().isEmpty())
            WaitDialog->setObjectName(QString::fromUtf8("WaitDialog"));
        WaitDialog->resize(265, 325);
        CancelBtn = new QPushButton(WaitDialog);
        CancelBtn->setObjectName(QString::fromUtf8("CancelBtn"));
        CancelBtn->setGeometry(QRect(10, 260, 231, 41));
        GifLab = new QLabel(WaitDialog);
        GifLab->setObjectName(QString::fromUtf8("GifLab"));
        GifLab->setGeometry(QRect(50, 20, 161, 141));
        TipLab = new QLabel(WaitDialog);
        TipLab->setObjectName(QString::fromUtf8("TipLab"));
        TipLab->setGeometry(QRect(30, 200, 191, 51));
        TipLab->setScaledContents(false);
        TipLab->setWordWrap(true);

        retranslateUi(WaitDialog);

        QMetaObject::connectSlotsByName(WaitDialog);
    } // setupUi

    void retranslateUi(QDialog *WaitDialog)
    {
        WaitDialog->setWindowTitle(QCoreApplication::translate("WaitDialog", "Dialog", nullptr));
        CancelBtn->setText(QCoreApplication::translate("WaitDialog", "\345\217\226\346\266\210\347\255\211\345\276\205", nullptr));
        GifLab->setText(QString());
        TipLab->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class WaitDialog: public Ui_WaitDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WAITDIALOG_H
