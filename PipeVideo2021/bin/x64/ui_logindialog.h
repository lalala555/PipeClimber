/********************************************************************************
** Form generated from reading UI file 'logindialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINDIALOG_H
#define UI_LOGINDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LoginDialog
{
public:
    QWidget *LoginWidget;
    QLabel *LoginTopLabel;
    QLabel *LoginBodyLabel;
    QLabel *UserLabel;
    QLineEdit *UserLEdit;
    QLineEdit *PwdLEdit;
    QLabel *PwdLabel;
    QPushButton *RegisterBtn;
    QPushButton *LoginBtn;
    QCheckBox *TitleCheck;
    QCheckBox *PwdCheck;
    QLabel *UserIcon;
    QLabel *PwdIcon;
    QPushButton *MachineCodeBtn;
    QPushButton *LostPwdBtn;

    void setupUi(QDialog *LoginDialog)
    {
        if (LoginDialog->objectName().isEmpty())
            LoginDialog->setObjectName(QString::fromUtf8("LoginDialog"));
        LoginDialog->resize(1920, 1080);
        LoginDialog->setWindowTitle(QString::fromUtf8(""));
        LoginDialog->setStyleSheet(QString::fromUtf8(""));
        LoginWidget = new QWidget(LoginDialog);
        LoginWidget->setObjectName(QString::fromUtf8("LoginWidget"));
        LoginWidget->setGeometry(QRect(394, 288, 475, 542));
        LoginTopLabel = new QLabel(LoginWidget);
        LoginTopLabel->setObjectName(QString::fromUtf8("LoginTopLabel"));
        LoginTopLabel->setGeometry(QRect(0, 0, 461, 35));
        LoginTopLabel->setStyleSheet(QString::fromUtf8(""));
        LoginTopLabel->setText(QString::fromUtf8(""));
        LoginBodyLabel = new QLabel(LoginWidget);
        LoginBodyLabel->setObjectName(QString::fromUtf8("LoginBodyLabel"));
        LoginBodyLabel->setGeometry(QRect(0, 50, 470, 492));
        LoginBodyLabel->setStyleSheet(QString::fromUtf8(""));
        LoginBodyLabel->setText(QString::fromUtf8(""));
        UserLabel = new QLabel(LoginWidget);
        UserLabel->setObjectName(QString::fromUtf8("UserLabel"));
        UserLabel->setGeometry(QRect(82, 140, 100, 13));
        UserLabel->setStyleSheet(QString::fromUtf8(""));
        UserLEdit = new QLineEdit(LoginWidget);
        UserLEdit->setObjectName(QString::fromUtf8("UserLEdit"));
        UserLEdit->setGeometry(QRect(123, 163, 271, 40));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font.setPointSize(14);
        UserLEdit->setFont(font);
        UserLEdit->setStyleSheet(QString::fromUtf8(""));
        UserLEdit->setInputMask(QString::fromUtf8(""));
        UserLEdit->setText(QString::fromUtf8(""));
        UserLEdit->setMaxLength(20);
        PwdLEdit = new QLineEdit(LoginWidget);
        PwdLEdit->setObjectName(QString::fromUtf8("PwdLEdit"));
        PwdLEdit->setGeometry(QRect(123, 239, 271, 40));
        PwdLEdit->setFont(font);
        PwdLEdit->setStyleSheet(QString::fromUtf8(""));
        PwdLEdit->setInputMask(QString::fromUtf8(""));
        PwdLEdit->setText(QString::fromUtf8(""));
        PwdLEdit->setMaxLength(20);
        PwdLEdit->setEchoMode(QLineEdit::Password);
        PwdLabel = new QLabel(LoginWidget);
        PwdLabel->setObjectName(QString::fromUtf8("PwdLabel"));
        PwdLabel->setGeometry(QRect(83, 217, 100, 15));
        PwdLabel->setStyleSheet(QString::fromUtf8(""));
        PwdLabel->setAlignment(Qt::AlignBottom|Qt::AlignLeading|Qt::AlignLeft);
        RegisterBtn = new QPushButton(LoginWidget);
        RegisterBtn->setObjectName(QString::fromUtf8("RegisterBtn"));
        RegisterBtn->setGeometry(QRect(75, 405, 149, 38));
        RegisterBtn->setFocusPolicy(Qt::NoFocus);
        RegisterBtn->setStyleSheet(QString::fromUtf8(""));
        LoginBtn = new QPushButton(LoginWidget);
        LoginBtn->setObjectName(QString::fromUtf8("LoginBtn"));
        LoginBtn->setGeometry(QRect(246, 405, 149, 38));
        LoginBtn->setFocusPolicy(Qt::NoFocus);
        LoginBtn->setStyleSheet(QString::fromUtf8(""));
        TitleCheck = new QCheckBox(LoginWidget);
        TitleCheck->setObjectName(QString::fromUtf8("TitleCheck"));
        TitleCheck->setGeometry(QRect(83, 336, 201, 18));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Microsoft YaHei"));
        font1.setPointSize(10);
        font1.setKerning(true);
        TitleCheck->setFont(font1);
        TitleCheck->setFocusPolicy(Qt::NoFocus);
        TitleCheck->setStyleSheet(QString::fromUtf8(""));
        PwdCheck = new QCheckBox(LoginWidget);
        PwdCheck->setObjectName(QString::fromUtf8("PwdCheck"));
        PwdCheck->setGeometry(QRect(284, 336, 151, 18));
        QFont font2;
        font2.setFamily(QString::fromUtf8("Microsoft YaHei"));
        font2.setPointSize(10);
        PwdCheck->setFont(font2);
        PwdCheck->setFocusPolicy(Qt::NoFocus);
        PwdCheck->setStyleSheet(QString::fromUtf8(""));
        UserIcon = new QLabel(LoginWidget);
        UserIcon->setObjectName(QString::fromUtf8("UserIcon"));
        UserIcon->setGeometry(QRect(75, 163, 48, 40));
        UserIcon->setStyleSheet(QString::fromUtf8(""));
        PwdIcon = new QLabel(LoginWidget);
        PwdIcon->setObjectName(QString::fromUtf8("PwdIcon"));
        PwdIcon->setGeometry(QRect(75, 239, 48, 40));
        PwdIcon->setStyleSheet(QString::fromUtf8(""));
        MachineCodeBtn = new QPushButton(LoginWidget);
        MachineCodeBtn->setObjectName(QString::fromUtf8("MachineCodeBtn"));
        MachineCodeBtn->setGeometry(QRect(90, 100, 361, 31));
        MachineCodeBtn->setFocusPolicy(Qt::NoFocus);
        MachineCodeBtn->setFlat(true);
        LostPwdBtn = new QPushButton(LoginWidget);
        LostPwdBtn->setObjectName(QString::fromUtf8("LostPwdBtn"));
        LostPwdBtn->setGeometry(QRect(254, 285, 181, 23));
        LostPwdBtn->setFocusPolicy(Qt::NoFocus);
        LostPwdBtn->setFlat(true);
        LoginTopLabel->raise();
        LoginBodyLabel->raise();
        UserLabel->raise();
        PwdLEdit->raise();
        PwdLabel->raise();
        RegisterBtn->raise();
        LoginBtn->raise();
        UserLEdit->raise();
        TitleCheck->raise();
        PwdCheck->raise();
        UserIcon->raise();
        PwdIcon->raise();
        MachineCodeBtn->raise();
        LostPwdBtn->raise();

        retranslateUi(LoginDialog);

        QMetaObject::connectSlotsByName(LoginDialog);
    } // setupUi

    void retranslateUi(QDialog *LoginDialog)
    {
        UserLabel->setText(QCoreApplication::translate("LoginDialog", "\347\224\250\346\210\267\345\220\215", nullptr));
        PwdLabel->setText(QCoreApplication::translate("LoginDialog", "\345\257\206 \347\240\201", nullptr));
        RegisterBtn->setText(QCoreApplication::translate("LoginDialog", "\346\263\250\345\206\214", nullptr));
        LoginBtn->setText(QCoreApplication::translate("LoginDialog", "\347\231\273\345\275\225", nullptr));
        TitleCheck->setText(QCoreApplication::translate("LoginDialog", "\345\275\225\345\210\266\347\211\207\345\244\264", nullptr));
        PwdCheck->setText(QCoreApplication::translate("LoginDialog", "\350\256\260\344\275\217\345\257\206\347\240\201", nullptr));
        UserIcon->setText(QString());
        PwdIcon->setText(QString());
        MachineCodeBtn->setText(QCoreApplication::translate("LoginDialog", "\345\210\207\346\215\242\347\241\254\344\273\266\344\270\262\347\240\201\347\231\273\345\275\225", nullptr));
        LostPwdBtn->setText(QCoreApplication::translate("LoginDialog", "\345\277\230\350\256\260\345\257\206\347\240\201?", nullptr));
        (void)LoginDialog;
    } // retranslateUi

};

namespace Ui {
    class LoginDialog: public Ui_LoginDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINDIALOG_H
