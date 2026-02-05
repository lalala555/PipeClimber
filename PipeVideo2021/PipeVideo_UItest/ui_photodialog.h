/********************************************************************************
** Form generated from reading UI file 'photodialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PHOTODIALOG_H
#define UI_PHOTODIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_PhotoDialog
{
public:
    QWidget *TitleWidget;
    QPushButton *pushButton_2;
    QWidget *BottomWidget;
    QWidget *ToolWidget;
    QPushButton *pushButton;
    QLabel *PhotoLabel;
    QWidget *BugsWidget;
    QWidget *TipWidget;

    void setupUi(QDialog *PhotoDialog)
    {
        if (PhotoDialog->objectName().isEmpty())
            PhotoDialog->setObjectName(QString::fromUtf8("PhotoDialog"));
        PhotoDialog->resize(1600, 900);
        PhotoDialog->setStyleSheet(QString::fromUtf8("#PhotoDialog{\n"
"	background-color: rgb(0, 0, 127);\n"
"}"));
        TitleWidget = new QWidget(PhotoDialog);
        TitleWidget->setObjectName(QString::fromUtf8("TitleWidget"));
        TitleWidget->setGeometry(QRect(0, 0, 1600, 80));
        TitleWidget->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/secondarypage_dark/set-mainlist-bg2.png);"));
        pushButton_2 = new QPushButton(TitleWidget);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));
        pushButton_2->setGeometry(QRect(1420, 20, 40, 40));
        pushButton_2->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/secondarypage_dark/set-lefticon-del2.png);"));
        pushButton_2->setFlat(false);
        BottomWidget = new QWidget(PhotoDialog);
        BottomWidget->setObjectName(QString::fromUtf8("BottomWidget"));
        BottomWidget->setGeometry(QRect(0, 850, 1600, 50));
        BottomWidget->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/secondarypage_dark/set-mainlist-bg2.png);"));
        ToolWidget = new QWidget(PhotoDialog);
        ToolWidget->setObjectName(QString::fromUtf8("ToolWidget"));
        ToolWidget->setGeometry(QRect(0, 80, 120, 770));
        pushButton = new QPushButton(ToolWidget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(40, 40, 40, 40));
        pushButton->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/secondarypage_dark/edit-lefticon-icon1-1.png);"));
        PhotoLabel = new QLabel(PhotoDialog);
        PhotoLabel->setObjectName(QString::fromUtf8("PhotoLabel"));
        PhotoLabel->setGeometry(QRect(125, 100, 1000, 618));
        BugsWidget = new QWidget(PhotoDialog);
        BugsWidget->setObjectName(QString::fromUtf8("BugsWidget"));
        BugsWidget->setGeometry(QRect(1135, 100, 455, 750));
        BugsWidget->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 0, 255);"));
        TipWidget = new QWidget(PhotoDialog);
        TipWidget->setObjectName(QString::fromUtf8("TipWidget"));
        TipWidget->setGeometry(QRect(125, 720, 1000, 123));

        retranslateUi(PhotoDialog);

        QMetaObject::connectSlotsByName(PhotoDialog);
    } // setupUi

    void retranslateUi(QDialog *PhotoDialog)
    {
        PhotoDialog->setWindowTitle(QCoreApplication::translate("PhotoDialog", "Dialog", nullptr));
        pushButton_2->setText(QString());
        pushButton->setText(QString());
        PhotoLabel->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class PhotoDialog: public Ui_PhotoDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PHOTODIALOG_H
