/********************************************************************************
** Form generated from reading UI file 'ctrlboxdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CTRLBOXDIALOG_H
#define UI_CTRLBOXDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CtrlBoxDialog
{
public:
    QLabel *DialogNameLab;
    QLabel *TitleLabel;
    QLabel *BottomLabel;
    QWidget *BodyWidget;
    QWidget *ContextWidget;
    QComboBox *BaudrateCBox;
    QComboBox *ComCBox;
    QPushButton *SearchBtn;
    QPushButton *TestBtn;
    QLabel *BaudLab;
    QComboBox *ChannelCBox;
    QLabel *ChannelLab;
    QPushButton *ChannelBtn;
    QPushButton *CancelBtn;
    QPushButton *SaveBtn;

    void setupUi(QDialog *CtrlBoxDialog)
    {
        if (CtrlBoxDialog->objectName().isEmpty())
            CtrlBoxDialog->setObjectName(QString::fromUtf8("CtrlBoxDialog"));
        CtrlBoxDialog->resize(1630, 940);
        CtrlBoxDialog->setWindowTitle(QString::fromUtf8(""));
        CtrlBoxDialog->setStyleSheet(QString::fromUtf8(""));
        DialogNameLab = new QLabel(CtrlBoxDialog);
        DialogNameLab->setObjectName(QString::fromUtf8("DialogNameLab"));
        DialogNameLab->setGeometry(QRect(33, 22, 161, 21));
        TitleLabel = new QLabel(CtrlBoxDialog);
        TitleLabel->setObjectName(QString::fromUtf8("TitleLabel"));
        TitleLabel->setGeometry(QRect(0, 0, 1630, 64));
        TitleLabel->setStyleSheet(QString::fromUtf8(""));
        BottomLabel = new QLabel(CtrlBoxDialog);
        BottomLabel->setObjectName(QString::fromUtf8("BottomLabel"));
        BottomLabel->setGeometry(QRect(0, 886, 1630, 55));
        BottomLabel->setStyleSheet(QString::fromUtf8(""));
        BodyWidget = new QWidget(CtrlBoxDialog);
        BodyWidget->setObjectName(QString::fromUtf8("BodyWidget"));
        BodyWidget->setGeometry(QRect(0, 64, 1630, 820));
        ContextWidget = new QWidget(BodyWidget);
        ContextWidget->setObjectName(QString::fromUtf8("ContextWidget"));
        ContextWidget->setGeometry(QRect(27, 25, 1576, 770));
        BaudrateCBox = new QComboBox(ContextWidget);
        BaudrateCBox->addItem(QString::fromUtf8("9600"));
        BaudrateCBox->addItem(QString::fromUtf8("14400"));
        BaudrateCBox->addItem(QString::fromUtf8("19200"));
        BaudrateCBox->addItem(QString::fromUtf8("28800"));
        BaudrateCBox->addItem(QString::fromUtf8("38400"));
        BaudrateCBox->addItem(QString::fromUtf8("57600"));
        BaudrateCBox->addItem(QString::fromUtf8("115200"));
        BaudrateCBox->addItem(QString::fromUtf8("230400"));
        BaudrateCBox->setObjectName(QString::fromUtf8("BaudrateCBox"));
        BaudrateCBox->setGeometry(QRect(748, 560, 191, 38));
        BaudrateCBox->setCurrentText(QString::fromUtf8("9600"));
        ComCBox = new QComboBox(ContextWidget);
        ComCBox->setObjectName(QString::fromUtf8("ComCBox"));
        ComCBox->setGeometry(QRect(638, 640, 300, 38));
        ComCBox->setCurrentText(QString::fromUtf8(""));
        SearchBtn = new QPushButton(ContextWidget);
        SearchBtn->setObjectName(QString::fromUtf8("SearchBtn"));
        SearchBtn->setGeometry(QRect(510, 620, 80, 80));
        SearchBtn->setFlat(true);
        TestBtn = new QPushButton(ContextWidget);
        TestBtn->setObjectName(QString::fromUtf8("TestBtn"));
        TestBtn->setGeometry(QRect(980, 620, 80, 80));
        TestBtn->setCheckable(true);
        TestBtn->setFlat(true);
        BaudLab = new QLabel(ContextWidget);
        BaudLab->setObjectName(QString::fromUtf8("BaudLab"));
        BaudLab->setGeometry(QRect(590, 560, 130, 38));
        BaudLab->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        ChannelCBox = new QComboBox(ContextWidget);
        ChannelCBox->addItem(QString::fromUtf8("1"));
        ChannelCBox->addItem(QString::fromUtf8("2"));
        ChannelCBox->addItem(QString::fromUtf8("3"));
        ChannelCBox->addItem(QString::fromUtf8("4"));
        ChannelCBox->addItem(QString::fromUtf8("5"));
        ChannelCBox->addItem(QString::fromUtf8("6"));
        ChannelCBox->addItem(QString::fromUtf8("7"));
        ChannelCBox->addItem(QString::fromUtf8("8"));
        ChannelCBox->setObjectName(QString::fromUtf8("ChannelCBox"));
        ChannelCBox->setGeometry(QRect(750, 480, 191, 38));
        ChannelCBox->setCurrentText(QString::fromUtf8("1"));
        ChannelLab = new QLabel(ContextWidget);
        ChannelLab->setObjectName(QString::fromUtf8("ChannelLab"));
        ChannelLab->setGeometry(QRect(590, 480, 130, 38));
        ChannelLab->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        ChannelBtn = new QPushButton(ContextWidget);
        ChannelBtn->setObjectName(QString::fromUtf8("ChannelBtn"));
        ChannelBtn->setGeometry(QRect(980, 460, 80, 80));
        ChannelBtn->setFlat(true);
        BaudrateCBox->raise();
        ComCBox->raise();
        SearchBtn->raise();
        BaudLab->raise();
        ChannelCBox->raise();
        ChannelLab->raise();
        TestBtn->raise();
        ChannelBtn->raise();
        CancelBtn = new QPushButton(CtrlBoxDialog);
        CancelBtn->setObjectName(QString::fromUtf8("CancelBtn"));
        CancelBtn->setGeometry(QRect(700, 900, 110, 32));
        CancelBtn->setStyleSheet(QString::fromUtf8(""));
        SaveBtn = new QPushButton(CtrlBoxDialog);
        SaveBtn->setObjectName(QString::fromUtf8("SaveBtn"));
        SaveBtn->setGeometry(QRect(900, 900, 110, 32));
        SaveBtn->setStyleSheet(QString::fromUtf8(""));
        TitleLabel->raise();
        BottomLabel->raise();
        BodyWidget->raise();
        CancelBtn->raise();
        SaveBtn->raise();
        DialogNameLab->raise();

        retranslateUi(CtrlBoxDialog);

        BaudrateCBox->setCurrentIndex(0);
        ChannelCBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(CtrlBoxDialog);
    } // setupUi

    void retranslateUi(QDialog *CtrlBoxDialog)
    {
        DialogNameLab->setText(QCoreApplication::translate("CtrlBoxDialog", "\346\211\213\346\237\204\350\256\276\347\275\256", nullptr));
        TitleLabel->setText(QString());
        BottomLabel->setText(QString());

        SearchBtn->setText(QCoreApplication::translate("CtrlBoxDialog", "\346\220\234\347\264\242", nullptr));
        TestBtn->setText(QCoreApplication::translate("CtrlBoxDialog", "\350\277\236\346\216\245", nullptr));
        BaudLab->setText(QCoreApplication::translate("CtrlBoxDialog", "\346\263\242\347\211\271\347\216\207", nullptr));

        ChannelLab->setText(QCoreApplication::translate("CtrlBoxDialog", "\351\200\232\350\256\257\344\277\241\351\201\223", nullptr));
        ChannelBtn->setText(QCoreApplication::translate("CtrlBoxDialog", "\350\256\276\347\275\256", nullptr));
        CancelBtn->setText(QCoreApplication::translate("CtrlBoxDialog", "\345\217\226\346\266\210", nullptr));
        SaveBtn->setText(QCoreApplication::translate("CtrlBoxDialog", "\344\277\235\345\255\230", nullptr));
        (void)CtrlBoxDialog;
    } // retranslateUi

};

namespace Ui {
    class CtrlBoxDialog: public Ui_CtrlBoxDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CTRLBOXDIALOG_H
