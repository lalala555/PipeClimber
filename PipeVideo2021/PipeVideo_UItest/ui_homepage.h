/********************************************************************************
** Form generated from reading UI file 'homepage.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HOMEPAGE_H
#define UI_HOMEPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_HomePage
{
public:
    QWidget *TitleWidget;
    QWidget *LeftWidget;
    QPushButton *OpnefileBtn;
    QLabel *OpenfileLabel;
    QPushButton *OpenfileTopBtn;
    QWidget *RightWidget;
    QLabel *PlatformLabel;
    QWidget *BottomWidget;
    QPushButton *PowerBtn;
    QSlider *MainLightSlider;
    QPushButton *pushButton;
    QWidget *VideoWidget;
    QWidget *PtzCtrlWidget;

    void setupUi(QWidget *HomePage)
    {
        if (HomePage->objectName().isEmpty())
            HomePage->setObjectName(QString::fromUtf8("HomePage"));
        HomePage->resize(1920, 1080);
        HomePage->setStyleSheet(QString::fromUtf8("#HomePage{\n"
"border-image: url(:/resource/homepage_dark/home-bg2.png);\n"
"}"));
        TitleWidget = new QWidget(HomePage);
        TitleWidget->setObjectName(QString::fromUtf8("TitleWidget"));
        TitleWidget->setGeometry(QRect(0, 0, 1920, 70));
        TitleWidget->setStyleSheet(QString::fromUtf8(""));
        LeftWidget = new QWidget(HomePage);
        LeftWidget->setObjectName(QString::fromUtf8("LeftWidget"));
        LeftWidget->setGeometry(QRect(0, 70, 170, 771));
        LeftWidget->setStyleSheet(QString::fromUtf8(""));
        OpnefileBtn = new QPushButton(LeftWidget);
        OpnefileBtn->setObjectName(QString::fromUtf8("OpnefileBtn"));
        OpnefileBtn->setGeometry(QRect(50, 20, 60, 60));
        OpnefileBtn->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"	border-image: url(:/resource/homepage_dark/home-lefticon1-1.png);\n"
"}\n"
"QPushButton:Pressed{\n"
"	border-image: url(:/resource/homepage_dark/home-lefticon1-2.png);\n"
"}"));
        OpnefileBtn->setIconSize(QSize(100, 100));
        OpnefileBtn->setFlat(false);
        OpenfileLabel = new QLabel(LeftWidget);
        OpenfileLabel->setObjectName(QString::fromUtf8("OpenfileLabel"));
        OpenfileLabel->setGeometry(QRect(50, 82, 51, 20));
        OpenfileLabel->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));
        OpenfileTopBtn = new QPushButton(LeftWidget);
        OpenfileTopBtn->setObjectName(QString::fromUtf8("OpenfileTopBtn"));
        OpenfileTopBtn->setGeometry(QRect(40, 20, 75, 81));
        OpenfileTopBtn->setFocusPolicy(Qt::StrongFocus);
        OpenfileTopBtn->setStyleSheet(QString::fromUtf8("border: none;"));
        OpenfileTopBtn->setFlat(true);
        RightWidget = new QWidget(HomePage);
        RightWidget->setObjectName(QString::fromUtf8("RightWidget"));
        RightWidget->setGeometry(QRect(1750, 70, 170, 771));
        RightWidget->setStyleSheet(QString::fromUtf8(""));
        PlatformLabel = new QLabel(RightWidget);
        PlatformLabel->setObjectName(QString::fromUtf8("PlatformLabel"));
        PlatformLabel->setGeometry(QRect(50, 30, 70, 60));
        PlatformLabel->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/homepage_dark/homeright-jiqi.png);"));
        BottomWidget = new QWidget(HomePage);
        BottomWidget->setObjectName(QString::fromUtf8("BottomWidget"));
        BottomWidget->setGeometry(QRect(270, 920, 1161, 160));
        BottomWidget->setStyleSheet(QString::fromUtf8(""));
        PowerBtn = new QPushButton(BottomWidget);
        PowerBtn->setObjectName(QString::fromUtf8("PowerBtn"));
        PowerBtn->setGeometry(QRect(560, 20, 81, 81));
        PowerBtn->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/homepage_dark/home-foot-duan2.png);"));
        MainLightSlider = new QSlider(BottomWidget);
        MainLightSlider->setObjectName(QString::fromUtf8("MainLightSlider"));
        MainLightSlider->setGeometry(QRect(330, 30, 160, 22));
        MainLightSlider->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/homepage_dark/home-footdang-bg2.png);\n"
"QSlider::groove:horizontal{                           \n"
"	background-image: url(:/resource/homepage_dark/home-footdang-bg2.png);\n"
"border-width: 5px;\n"
"border-color: color: rgb(255, 255, 255);\n"
"}\n"
"QSlider::handle:horizontal{\n"
"	border-image: url(:/resource/homepage_dark/home-footdang-bg1.png);\n"
"}\n"
"QSlider::sub-page:horizontal{\n"
"	background-image: url(:/resource/homepage_dark/home-footdang-bg2.png);\n"
"	background-color: rgb(255, 255, 0);\n"
"}\n"
"QSlider::add-page:horizontal{\n"
"	background-image: url(:/resource/homepage_dark/home-footdang-bg3.png);\n"
"	color: rgb(255, 255, 255);\n"
"}"));
        MainLightSlider->setMaximum(10);
        MainLightSlider->setPageStep(1);
        MainLightSlider->setOrientation(Qt::Horizontal);
        pushButton = new QPushButton(BottomWidget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(40, 20, 61, 50));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font.setPointSize(8);
        pushButton->setFont(font);
        pushButton->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"	border-image: url(:/resource/homepage_dark/home-footleft-icon1-1.png);\n"
"color: rgb(255, 255, 255);\n"
"text-align: center;\n"
"text-align: bottom;\n"
"}\n"
"QPushButton:pressed{\n"
"	border-image: url(:/resource/homepage_dark/home-footleft-icon1-2.png);\n"
"	color: rgb(0, 170, 255);\n"
"}"));
        VideoWidget = new QWidget(HomePage);
        VideoWidget->setObjectName(QString::fromUtf8("VideoWidget"));
        VideoWidget->setGeometry(QRect(170, 70, 1580, 850));
        VideoWidget->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/homepage_dark/home-video-bg.png);"));
        PtzCtrlWidget = new QWidget(HomePage);
        PtzCtrlWidget->setObjectName(QString::fromUtf8("PtzCtrlWidget"));
        PtzCtrlWidget->setGeometry(QRect(14, 893, 180, 180));
        PtzCtrlWidget->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/homepage_dark/home-footleft-yuanbg1.png);"));

        retranslateUi(HomePage);

        QMetaObject::connectSlotsByName(HomePage);
    } // setupUi

    void retranslateUi(QWidget *HomePage)
    {
        HomePage->setWindowTitle(QCoreApplication::translate("HomePage", "Form", nullptr));
        OpnefileBtn->setText(QString());
        OpenfileLabel->setText(QCoreApplication::translate("HomePage", "\345\252\222\344\275\223\347\256\241\347\220\206", nullptr));
        OpenfileTopBtn->setText(QString());
        PlatformLabel->setText(QString());
        PowerBtn->setText(QString());
        pushButton->setText(QCoreApplication::translate("HomePage", "\344\270\200\351\224\25690\345\272\246", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HomePage: public Ui_HomePage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HOMEPAGE_H
