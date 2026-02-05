/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>
#include "mylineedit.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QWidget *MainLogin;
    QLabel *LogLabel;
    QWidget *LoginWidget;
    QLabel *CodeLabel;
    QLabel *UserNameLabel;
    QLabel *UserLabel;
    QLineEdit *UserLE;
    QLabel *UserLabel1;
    QLabel *PwdNameLabel;
    QLabel *PwdLabel;
    QLabel *PwdLabel1;
    MyLineEdit *PwdLE;
    QLabel *FpwdLabel;
    QCheckBox *TitleCheck;
    QLabel *TitleLabel;
    QLabel *RPwdLabel;
    QCheckBox *RPwdCheck;
    QPushButton *RegisterBtn;
    QPushButton *LoginBtn;
    QWidget *TitleWidget;
    QPushButton *CloseBtn;
    QPushButton *MiniBtn;
    QPushButton *MaxBtn;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1920, 1080);
        MainWindow->setStyleSheet(QString::fromUtf8("#centralwidget[Theme='light']{\n"
"	border-image: url(:/resource/login/loginbg.png);\n"
"}\n"
"#centralwidget[Theme='dark']{\n"
"	border-image: url(:/resource/login_dark/loginbg.png);\n"
"}"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        MainLogin = new QWidget(centralwidget);
        MainLogin->setObjectName(QString::fromUtf8("MainLogin"));
        MainLogin->setGeometry(QRect(391, 352, 461, 485));
        LogLabel = new QLabel(MainLogin);
        LogLabel->setObjectName(QString::fromUtf8("LogLabel"));
        LogLabel->setGeometry(QRect(3, 0, 458, 37));
        LogLabel->setStyleSheet(QString::fromUtf8("#LogLael[Theme='light']{\n"
"	border-image: url(:/resource/login/login-title.png);\n"
"}\n"
"#LogLael[Theme='dark']{\n"
"	border-image: url(:/resource/login_dark/login-title.png);\n"
"}"));
        LoginWidget = new QWidget(MainLogin);
        LoginWidget->setObjectName(QString::fromUtf8("LoginWidget"));
        LoginWidget->setGeometry(QRect(0, 48, 461, 437));
        LoginWidget->setStyleSheet(QString::fromUtf8("#LoginWidget[Theme='light']{\n"
"	border-image: url(:/resource/login/login-boxbg.png);\n"
"}\n"
"#LoginWidget[Theme='dark']{	\n"
"	border-image: url(:/resource/login_dark/login-boxbg.png);\n"
"}"));
        CodeLabel = new QLabel(LoginWidget);
        CodeLabel->setObjectName(QString::fromUtf8("CodeLabel"));
        CodeLabel->setGeometry(QRect(275, 55, 113, 16));
        QFont font;
        font.setFamily(QString::fromUtf8("Microsoft YaHei"));
        font.setBold(false);
        font.setUnderline(true);
        font.setWeight(50);
        CodeLabel->setFont(font);
        CodeLabel->setStyleSheet(QString::fromUtf8("width: 113px;\n"
"height: 14px;\n"
"font-size: 14px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"text-decoration: underline;\n"
"color: #343434;"));
        UserNameLabel = new QLabel(LoginWidget);
        UserNameLabel->setObjectName(QString::fromUtf8("UserNameLabel"));
        UserNameLabel->setGeometry(QRect(82, 86, 41, 13));
        UserNameLabel->setStyleSheet(QString::fromUtf8("width: 41px;\n"
"height: 13px;\n"
"font-size: 14px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #343434;"));
        UserLabel = new QLabel(LoginWidget);
        UserLabel->setObjectName(QString::fromUtf8("UserLabel"));
        UserLabel->setGeometry(QRect(75, 109, 48, 40));
        UserLabel->setStyleSheet(QString::fromUtf8("#UserLabel{\n"
"border-image: url(:/resource/login/lightlogin-user.png);\n"
"background: #1DB9E5;\n"
"}"));
        UserLE = new QLineEdit(LoginWidget);
        UserLE->setObjectName(QString::fromUtf8("UserLE"));
        UserLE->setGeometry(QRect(123, 109, 270, 40));
        QFont font1;
        font1.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font1.setPointSize(14);
        UserLE->setFont(font1);
        UserLE->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/login/login-inputbg-user3.png);\n"
"\n"
""));
        UserLabel1 = new QLabel(LoginWidget);
        UserLabel1->setObjectName(QString::fromUtf8("UserLabel1"));
        UserLabel1->setGeometry(QRect(91, 119, 16, 19));
        UserLabel1->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/login/login-inputicon-user.png);"));
        PwdNameLabel = new QLabel(LoginWidget);
        PwdNameLabel->setObjectName(QString::fromUtf8("PwdNameLabel"));
        PwdNameLabel->setGeometry(QRect(83, 163, 35, 14));
        QFont font2;
        font2.setFamily(QString::fromUtf8("Microsoft YaHei"));
        font2.setBold(false);
        font2.setWeight(50);
        PwdNameLabel->setFont(font2);
        PwdNameLabel->setStyleSheet(QString::fromUtf8("width: 35px;\n"
"height: 12px;\n"
"font-size: 14px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #343434;"));
        PwdLabel = new QLabel(LoginWidget);
        PwdLabel->setObjectName(QString::fromUtf8("PwdLabel"));
        PwdLabel->setGeometry(QRect(75, 185, 48, 40));
        PwdLabel->setStyleSheet(QString::fromUtf8("#PwdLabel{\n"
"border-image: url(:/resource/login/lightlogin-user.png);\n"
"background: #1DB9E5;\n"
"}"));
        PwdLabel1 = new QLabel(LoginWidget);
        PwdLabel1->setObjectName(QString::fromUtf8("PwdLabel1"));
        PwdLabel1->setGeometry(QRect(91, 196, 16, 19));
        PwdLabel1->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/login/login-inputicon-mima.png);"));
        PwdLE = new MyLineEdit(LoginWidget);
        PwdLE->setObjectName(QString::fromUtf8("PwdLE"));
        PwdLE->setGeometry(QRect(123, 185, 270, 40));
        PwdLE->setFont(font1);
        PwdLE->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/login/login-inputbg-user3.png);\n"
"\n"
""));
        FpwdLabel = new QLabel(LoginWidget);
        FpwdLabel->setObjectName(QString::fromUtf8("FpwdLabel"));
        FpwdLabel->setGeometry(QRect(316, 245, 64, 14));
        FpwdLabel->setStyleSheet(QString::fromUtf8("font-size: 14px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #343434;"));
        TitleCheck = new QCheckBox(LoginWidget);
        TitleCheck->setObjectName(QString::fromUtf8("TitleCheck"));
        TitleCheck->setGeometry(QRect(87, 282, 18, 18));
        TitleCheck->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:unchecked {\n"
"image: url(:/resource/login/login-icon-check1.png);\n"
"border: 1px;\n"
"background: #FFFFFF;\n"
"}\n"
"QCheckBox::indicator:checked {\n"
"image: url(:/resource/login/login-icon-check2.png);\n"
"border: 1px;\n"
"background: #FFFFFF;\n"
"}\n"
""));
        TitleLabel = new QLabel(LoginWidget);
        TitleLabel->setObjectName(QString::fromUtf8("TitleLabel"));
        TitleLabel->setGeometry(QRect(118, 282, 60, 15));
        TitleLabel->setStyleSheet(QString::fromUtf8("font-size: 14px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #343434;"));
        RPwdLabel = new QLabel(LoginWidget);
        RPwdLabel->setObjectName(QString::fromUtf8("RPwdLabel"));
        RPwdLabel->setGeometry(QRect(315, 282, 60, 15));
        RPwdLabel->setStyleSheet(QString::fromUtf8("font-size: 14px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #343434;"));
        RPwdCheck = new QCheckBox(LoginWidget);
        RPwdCheck->setObjectName(QString::fromUtf8("RPwdCheck"));
        RPwdCheck->setGeometry(QRect(284, 282, 18, 18));
        RPwdCheck->setStyleSheet(QString::fromUtf8("QCheckBox::indicator:unchecked {\n"
"	image: url(:/resource/login/login-icon-check1.png);\n"
"border: 1px;\n"
"background: #FFFFFF;\n"
"}\n"
"QCheckBox::indicator:checked {\n"
"	image: url(:/resource/login/login-icon-check2.png);\n"
"border: 1px;\n"
"background: #FFFFFF;\n"
"}\n"
""));
        RegisterBtn = new QPushButton(LoginWidget);
        RegisterBtn->setObjectName(QString::fromUtf8("RegisterBtn"));
        RegisterBtn->setGeometry(QRect(75, 331, 149, 38));
        RegisterBtn->setStyleSheet(QString::fromUtf8("QPushButton[Theme='light']{\n"
"	border-image: url(:/resource/login/login-btnbg2-1.png);\n"
"background: rgba(202, 237, 250, 0.73);\n"
"border: 1px solid #66D4FF;\n"
"font-size: 16px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #757575;\n"
"}\n"
"QPushButton:pressed[Theme='light']{\n"
"	border-image: url(:/resource/login/login-btnbg2-2.png);\n"
"background: rgba(202, 237, 250, 0.73);\n"
"border: 1px solid #66D4FF;\n"
"font-size: 16px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #757575;\n"
"}\n"
"QPushButton[Theme='dark']{	\n"
"	border-image: url(:/resource/login_dark/login-btnbg2-1.png);\n"
"background: rgba(202, 237, 250, 0.73);\n"
"border: 1px solid #66D4FF;\n"
"font-size: 16px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #757575;\n"
"}\n"
"QPushButton:pressed[Theme='dark']{\n"
"	border-image: url(:/resource/login_dark/login-btnbg2-2.png);\n"
"background: rgba(202, 237, 250, 0.73);\n"
"border: 1px solid #66D4FF;\n"
"font-size: 16px;\n"
"fo"
                        "nt-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #757575;\n"
"}"));
        LoginBtn = new QPushButton(LoginWidget);
        LoginBtn->setObjectName(QString::fromUtf8("LoginBtn"));
        LoginBtn->setGeometry(QRect(246, 331, 149, 38));
        LoginBtn->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"background: linear-gradient(90deg, #1C90D5, #1DB9E5);\n"
"	border-image: url(:/resource/login/login-btnbg1-1.png);\n"
"font-size: 16px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #FFFFFF;\n"
"}\n"
"QPushButton:pressed{\n"
"	border-image: url(:/resource/login/login-btnbg1-2.png);\n"
"background: linear-gradient(90deg, #1C90D5, #1DB9E5);\n"
"font-size: 16px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #FFFFFF;\n"
"}"));
        TitleWidget = new QWidget(centralwidget);
        TitleWidget->setObjectName(QString::fromUtf8("TitleWidget"));
        TitleWidget->setGeometry(QRect(1810, 0, 110, 30));
        CloseBtn = new QPushButton(TitleWidget);
        CloseBtn->setObjectName(QString::fromUtf8("CloseBtn"));
        CloseBtn->setGeometry(QRect(80, 0, 30, 30));
        CloseBtn->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/login/windows-close2.png);"));
        CloseBtn->setIconSize(QSize(20, 20));
        CloseBtn->setFlat(true);
        MiniBtn = new QPushButton(TitleWidget);
        MiniBtn->setObjectName(QString::fromUtf8("MiniBtn"));
        MiniBtn->setGeometry(QRect(0, 0, 30, 30));
        MiniBtn->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/login/windows-close1.png);"));
        MiniBtn->setIconSize(QSize(20, 20));
        MiniBtn->setFlat(false);
        MaxBtn = new QPushButton(TitleWidget);
        MaxBtn->setObjectName(QString::fromUtf8("MaxBtn"));
        MaxBtn->setGeometry(QRect(40, 0, 30, 30));
        MaxBtn->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/login/windows-close1.png);"));
        MaxBtn->setIconSize(QSize(20, 20));
        MaxBtn->setFlat(false);
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 1920, 23));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        LogLabel->setText(QString());
        CodeLabel->setText(QCoreApplication::translate("MainWindow", "\345\210\207\346\215\242\347\241\254\344\273\266\344\270\262\347\240\201\347\231\273\345\275\225", nullptr));
        UserNameLabel->setText(QCoreApplication::translate("MainWindow", "\347\224\250\346\210\267\345\220\215", nullptr));
        UserLabel->setText(QString());
        UserLabel1->setText(QString());
        PwdNameLabel->setText(QCoreApplication::translate("MainWindow", "\345\257\206 \347\240\201", nullptr));
        PwdLabel->setText(QString());
        PwdLabel1->setText(QString());
        FpwdLabel->setText(QCoreApplication::translate("MainWindow", "\345\277\230\350\256\260\345\257\206\347\240\201\357\274\237", nullptr));
        TitleCheck->setText(QString());
        TitleLabel->setText(QCoreApplication::translate("MainWindow", "\345\275\225\345\210\266\347\211\207\345\244\264", nullptr));
        RPwdLabel->setText(QCoreApplication::translate("MainWindow", "\345\275\225\345\210\266\347\211\207\345\244\264", nullptr));
        RPwdCheck->setText(QString());
        RegisterBtn->setText(QCoreApplication::translate("MainWindow", "\346\263\250\345\206\214", nullptr));
        LoginBtn->setText(QCoreApplication::translate("MainWindow", "\347\231\273\345\275\225", nullptr));
        CloseBtn->setText(QString());
        MiniBtn->setText(QString());
        MaxBtn->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
