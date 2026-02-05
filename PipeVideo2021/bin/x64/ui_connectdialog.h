/********************************************************************************
** Form generated from reading UI file 'connectdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CONNECTDIALOG_H
#define UI_CONNECTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>

QT_BEGIN_NAMESPACE

class Ui_ConnectDialog
{
public:
    QLabel *TitleLabel;
    QLabel *BodyLabel;
    QLabel *IconLabel;
    QLabel *ConnectLabel;
    QLabel *BackgroundLabel;

    void setupUi(QDialog *ConnectDialog)
    {
        if (ConnectDialog->objectName().isEmpty())
            ConnectDialog->setObjectName(QString::fromUtf8("ConnectDialog"));
        ConnectDialog->resize(600, 444);
        ConnectDialog->setWindowTitle(QString::fromUtf8(""));
        ConnectDialog->setStyleSheet(QString::fromUtf8(""));
        TitleLabel = new QLabel(ConnectDialog);
        TitleLabel->setObjectName(QString::fromUtf8("TitleLabel"));
        TitleLabel->setGeometry(QRect(33, 22, 200, 27));
        TitleLabel->setStyleSheet(QString::fromUtf8(""));
        BodyLabel = new QLabel(ConnectDialog);
        BodyLabel->setObjectName(QString::fromUtf8("BodyLabel"));
        BodyLabel->setGeometry(QRect(0, 65, 600, 308));
        BodyLabel->setStyleSheet(QString::fromUtf8(""));
        BodyLabel->setText(QString::fromUtf8(""));
        IconLabel = new QLabel(ConnectDialog);
        IconLabel->setObjectName(QString::fromUtf8("IconLabel"));
        IconLabel->setGeometry(QRect(80, 120, 460, 100));
        IconLabel->setStyleSheet(QString::fromUtf8(""));
        IconLabel->setText(QString::fromUtf8(""));
        ConnectLabel = new QLabel(ConnectDialog);
        ConnectLabel->setObjectName(QString::fromUtf8("ConnectLabel"));
        ConnectLabel->setGeometry(QRect(140, 250, 311, 31));
        ConnectLabel->setStyleSheet(QString::fromUtf8(""));
        ConnectLabel->setAlignment(Qt::AlignCenter);
        BackgroundLabel = new QLabel(ConnectDialog);
        BackgroundLabel->setObjectName(QString::fromUtf8("BackgroundLabel"));
        BackgroundLabel->setGeometry(QRect(0, 0, 600, 444));
        BackgroundLabel->setStyleSheet(QString::fromUtf8(""));
        BackgroundLabel->setText(QString::fromUtf8(""));
        BackgroundLabel->raise();
        TitleLabel->raise();
        BodyLabel->raise();
        IconLabel->raise();
        ConnectLabel->raise();

        retranslateUi(ConnectDialog);

        QMetaObject::connectSlotsByName(ConnectDialog);
    } // setupUi

    void retranslateUi(QDialog *ConnectDialog)
    {
        TitleLabel->setText(QCoreApplication::translate("ConnectDialog", "\347\231\273\345\275\225\350\277\236\346\216\245", nullptr));
        ConnectLabel->setText(QCoreApplication::translate("ConnectDialog", "\350\256\276\345\244\207\350\277\236\346\216\245\344\270\255...", nullptr));
        (void)ConnectDialog;
    } // retranslateUi

};

namespace Ui {
    class ConnectDialog: public Ui_ConnectDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CONNECTDIALOG_H
