/********************************************************************************
** Form generated from reading UI file 'wincandialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WINCANDIALOG_H
#define UI_WINCANDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_WincanDialog
{
public:
    QWidget *BodyWidget;
    QLabel *SetNameLab;
    QComboBox *SerialCBox;
    QComboBox *BaudCBox;
    QLabel *SerialLab;
    QLabel *BaudLab;
    QPushButton *MinimizeBtn;
    QWidget *BottomLabel;
    QPushButton *OkBtn;
    QWidget *TitleLabel;
    QLabel *DialogNameLab;
    QPushButton *CloseBtn;

    void setupUi(QDialog *WincanDialog)
    {
        if (WincanDialog->objectName().isEmpty())
            WincanDialog->setObjectName(QString::fromUtf8("WincanDialog"));
        WincanDialog->resize(640, 360);
        WincanDialog->setWindowTitle(QString::fromUtf8(""));
        WincanDialog->setStyleSheet(QString::fromUtf8(""));
        BodyWidget = new QWidget(WincanDialog);
        BodyWidget->setObjectName(QString::fromUtf8("BodyWidget"));
        BodyWidget->setGeometry(QRect(0, 54, 640, 252));
        BodyWidget->setStyleSheet(QString::fromUtf8("QComboBox QAbstractItemView\n"
"{\n"
"    selection-background-color: #1C90D5;\n"
"    background: #EDF1F5;\n"
"}"));
        SetNameLab = new QLabel(BodyWidget);
        SetNameLab->setObjectName(QString::fromUtf8("SetNameLab"));
        SetNameLab->setGeometry(QRect(30, 10, 200, 20));
        SerialCBox = new QComboBox(BodyWidget);
        SerialCBox->setObjectName(QString::fromUtf8("SerialCBox"));
        SerialCBox->setGeometry(QRect(330, 50, 150, 36));
        SerialCBox->setCurrentText(QString::fromUtf8(""));
        BaudCBox = new QComboBox(BodyWidget);
        BaudCBox->addItem(QString::fromUtf8("9600"));
        BaudCBox->addItem(QString::fromUtf8("14400"));
        BaudCBox->addItem(QString::fromUtf8("19200"));
        BaudCBox->addItem(QString::fromUtf8("28800"));
        BaudCBox->addItem(QString::fromUtf8("38400"));
        BaudCBox->addItem(QString::fromUtf8("57600"));
        BaudCBox->addItem(QString::fromUtf8("115200"));
        BaudCBox->setObjectName(QString::fromUtf8("BaudCBox"));
        BaudCBox->setGeometry(QRect(330, 120, 150, 36));
        BaudCBox->setCurrentText(QString::fromUtf8("9600"));
        SerialLab = new QLabel(BodyWidget);
        SerialLab->setObjectName(QString::fromUtf8("SerialLab"));
        SerialLab->setGeometry(QRect(200, 50, 100, 36));
        BaudLab = new QLabel(BodyWidget);
        BaudLab->setObjectName(QString::fromUtf8("BaudLab"));
        BaudLab->setGeometry(QRect(200, 120, 100, 36));
        MinimizeBtn = new QPushButton(BodyWidget);
        MinimizeBtn->setObjectName(QString::fromUtf8("MinimizeBtn"));
        MinimizeBtn->setGeometry(QRect(270, 190, 100, 30));
        MinimizeBtn->setMinimumSize(QSize(100, 30));
        MinimizeBtn->setMaximumSize(QSize(200, 30));
        MinimizeBtn->setCheckable(true);
        BottomLabel = new QWidget(WincanDialog);
        BottomLabel->setObjectName(QString::fromUtf8("BottomLabel"));
        BottomLabel->setGeometry(QRect(0, 306, 640, 54));
        OkBtn = new QPushButton(BottomLabel);
        OkBtn->setObjectName(QString::fromUtf8("OkBtn"));
        OkBtn->setGeometry(QRect(270, 12, 100, 30));
        OkBtn->setMinimumSize(QSize(100, 30));
        OkBtn->setMaximumSize(QSize(200, 30));
        OkBtn->setCheckable(true);
        TitleLabel = new QWidget(WincanDialog);
        TitleLabel->setObjectName(QString::fromUtf8("TitleLabel"));
        TitleLabel->setGeometry(QRect(0, 0, 640, 54));
        DialogNameLab = new QLabel(TitleLabel);
        DialogNameLab->setObjectName(QString::fromUtf8("DialogNameLab"));
        DialogNameLab->setGeometry(QRect(30, 12, 141, 30));
        DialogNameLab->setMinimumSize(QSize(100, 20));
        DialogNameLab->setSizeIncrement(QSize(200, 20));
        DialogNameLab->setText(QString::fromUtf8("WincanVX"));
        CloseBtn = new QPushButton(TitleLabel);
        CloseBtn->setObjectName(QString::fromUtf8("CloseBtn"));
        CloseBtn->setGeometry(QRect(600, 12, 30, 30));
        CloseBtn->setText(QString::fromUtf8(""));

        retranslateUi(WincanDialog);

        QMetaObject::connectSlotsByName(WincanDialog);
    } // setupUi

    void retranslateUi(QDialog *WincanDialog)
    {
        SetNameLab->setText(QCoreApplication::translate("WincanDialog", "\351\205\215\347\275\256\344\270\262\345\217\243", nullptr));

        SerialLab->setText(QCoreApplication::translate("WincanDialog", "\344\270\262\345\217\243\345\217\267", nullptr));
        BaudLab->setText(QCoreApplication::translate("WincanDialog", "\346\263\242\347\211\271\347\216\207", nullptr));
        MinimizeBtn->setText(QCoreApplication::translate("WincanDialog", "\351\232\220\350\227\217\347\250\213\345\272\217", nullptr));
        OkBtn->setText(QCoreApplication::translate("WincanDialog", "\345\220\257\345\212\250", nullptr));
        (void)WincanDialog;
    } // retranslateUi

};

namespace Ui {
    class WincanDialog: public Ui_WincanDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WINCANDIALOG_H
