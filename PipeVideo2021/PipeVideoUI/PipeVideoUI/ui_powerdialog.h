/********************************************************************************
** Form generated from reading UI file 'powerdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_POWERDIALOG_H
#define UI_POWERDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_PowerDialog
{
public:
    QWidget *BottomLabel;
    QWidget *BodyWidget;
    QComboBox *CablecarSerialCBox;
    QComboBox *CarSerialCBox;
    QLabel *CablecarSerialLab;
    QLabel *CarSerialLab;
    QPushButton *ConnectBtn;
    QPushButton *PowerOffBtn;
    QPushButton *PowerOnBtn;
    QWidget *TitleLabel;
    QLabel *DialogNameLab;
    QPushButton *CloseBtn;

    void setupUi(QDialog *PowerDialog)
    {
        if (PowerDialog->objectName().isEmpty())
            PowerDialog->setObjectName(QString::fromUtf8("PowerDialog"));
        PowerDialog->setEnabled(true);
        PowerDialog->resize(640, 360);
        PowerDialog->setStyleSheet(QString::fromUtf8(""));
        BottomLabel = new QWidget(PowerDialog);
        BottomLabel->setObjectName(QString::fromUtf8("BottomLabel"));
        BottomLabel->setGeometry(QRect(0, 306, 640, 54));
        BodyWidget = new QWidget(PowerDialog);
        BodyWidget->setObjectName(QString::fromUtf8("BodyWidget"));
        BodyWidget->setGeometry(QRect(0, 54, 640, 252));
        BodyWidget->setStyleSheet(QString::fromUtf8("QComboBox QAbstractItemView\n"
"{\n"
"    selection-background-color: #1C90D5;\n"
"    background: #EDF1F5;\n"
"}"));
        CablecarSerialCBox = new QComboBox(BodyWidget);
        CablecarSerialCBox->setObjectName(QString::fromUtf8("CablecarSerialCBox"));
        CablecarSerialCBox->setGeometry(QRect(260, 40, 150, 36));
        CablecarSerialCBox->setStyleSheet(QString::fromUtf8(""));
        CablecarSerialCBox->setCurrentText(QString::fromUtf8(""));
        CarSerialCBox = new QComboBox(BodyWidget);
        CarSerialCBox->setObjectName(QString::fromUtf8("CarSerialCBox"));
        CarSerialCBox->setGeometry(QRect(260, 100, 150, 36));
        CarSerialCBox->setCurrentText(QString::fromUtf8(""));
        CablecarSerialLab = new QLabel(BodyWidget);
        CablecarSerialLab->setObjectName(QString::fromUtf8("CablecarSerialLab"));
        CablecarSerialLab->setGeometry(QRect(20, 40, 210, 36));
        CablecarSerialLab->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        CarSerialLab = new QLabel(BodyWidget);
        CarSerialLab->setObjectName(QString::fromUtf8("CarSerialLab"));
        CarSerialLab->setGeometry(QRect(20, 100, 210, 36));
        CarSerialLab->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        ConnectBtn = new QPushButton(BodyWidget);
        ConnectBtn->setObjectName(QString::fromUtf8("ConnectBtn"));
        ConnectBtn->setGeometry(QRect(460, 70, 100, 36));
        ConnectBtn->setMinimumSize(QSize(100, 36));
        ConnectBtn->setMaximumSize(QSize(200, 30));
        ConnectBtn->setCheckable(true);
        PowerOffBtn = new QPushButton(BodyWidget);
        PowerOffBtn->setObjectName(QString::fromUtf8("PowerOffBtn"));
        PowerOffBtn->setGeometry(QRect(190, 180, 120, 36));
        PowerOffBtn->setMinimumSize(QSize(100, 36));
        PowerOffBtn->setMaximumSize(QSize(200, 30));
        PowerOffBtn->setCheckable(true);
        PowerOnBtn = new QPushButton(BodyWidget);
        PowerOnBtn->setObjectName(QString::fromUtf8("PowerOnBtn"));
        PowerOnBtn->setGeometry(QRect(360, 180, 120, 36));
        PowerOnBtn->setMinimumSize(QSize(100, 36));
        PowerOnBtn->setMaximumSize(QSize(200, 30));
        PowerOnBtn->setCheckable(true);
        TitleLabel = new QWidget(PowerDialog);
        TitleLabel->setObjectName(QString::fromUtf8("TitleLabel"));
        TitleLabel->setGeometry(QRect(0, 0, 640, 54));
        DialogNameLab = new QLabel(TitleLabel);
        DialogNameLab->setObjectName(QString::fromUtf8("DialogNameLab"));
        DialogNameLab->setGeometry(QRect(30, 12, 141, 30));
        DialogNameLab->setMinimumSize(QSize(100, 20));
        DialogNameLab->setSizeIncrement(QSize(200, 20));
        CloseBtn = new QPushButton(TitleLabel);
        CloseBtn->setObjectName(QString::fromUtf8("CloseBtn"));
        CloseBtn->setGeometry(QRect(600, 12, 30, 30));
        CloseBtn->setText(QString::fromUtf8(""));

        retranslateUi(PowerDialog);

        QMetaObject::connectSlotsByName(PowerDialog);
    } // setupUi

    void retranslateUi(QDialog *PowerDialog)
    {
        PowerDialog->setWindowTitle(QCoreApplication::translate("PowerDialog", "Dialog", nullptr));
        CablecarSerialLab->setText(QCoreApplication::translate("PowerDialog", "\346\224\266\347\272\277\350\275\246\344\270\262\345\217\243\345\217\267", nullptr));
        CarSerialLab->setText(QCoreApplication::translate("PowerDialog", "\345\260\217\350\275\246\344\270\262\345\217\243\345\217\267", nullptr));
        ConnectBtn->setText(QCoreApplication::translate("PowerDialog", "\350\277\236\346\216\245", nullptr));
        PowerOffBtn->setText(QCoreApplication::translate("PowerDialog", "\345\260\217\350\275\246\346\226\255\347\224\265", nullptr));
        PowerOnBtn->setText(QCoreApplication::translate("PowerDialog", "\345\260\217\350\275\246\344\270\212\347\224\265", nullptr));
        DialogNameLab->setText(QCoreApplication::translate("PowerDialog", "\347\224\265\346\272\220", nullptr));
    } // retranslateUi

};

namespace Ui {
    class PowerDialog: public Ui_PowerDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_POWERDIALOG_H
