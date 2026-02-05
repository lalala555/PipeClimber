/********************************************************************************
** Form generated from reading UI file 'playerdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PLAYERDIALOG_H
#define UI_PLAYERDIALOG_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>
#include <myslider.h>

QT_BEGIN_NAMESPACE

class Ui_PlayerDialog
{
public:
    QLabel *BottomLabel;
    QLabel *TitleLabel;
    QWidget *BodyWidget;
    QWidget *RightWidget;
    QLabel *VideoListLab;
    QLabel *PackupIcon;
    QPushButton *PackupBtn;
    QListWidget *VideoListWidget;
    QFrame *line;
    QPushButton *ListBtn;
    QLabel *VideoLab;
    QWidget *widget;
    QWidget *VideoCtrlWidget;
    QPushButton *PlayBtn;
    MySlider *VideoSlider;
    QPushButton *SpeedBtn;
    QPushButton *CropBtn;
    QPushButton *FullBtn;
    QPushButton *StopBtn;
    QPushButton *CloseBtn;
    QLabel *DialogNameLab;
    QLabel *CurrVideoLab;
    QLabel *CurrVideoValue;
    QLineEdit *CurrTime;
    QPushButton *ReportBtn;
    QPushButton *SlopeBtn;
    QPushButton *TestBtn;

    void setupUi(QDialog *PlayerDialog)
    {
        if (PlayerDialog->objectName().isEmpty())
            PlayerDialog->setObjectName(QString::fromUtf8("PlayerDialog"));
        PlayerDialog->resize(1630, 940);
        PlayerDialog->setWindowTitle(QString::fromUtf8(""));
        PlayerDialog->setStyleSheet(QString::fromUtf8(""));
        BottomLabel = new QLabel(PlayerDialog);
        BottomLabel->setObjectName(QString::fromUtf8("BottomLabel"));
        BottomLabel->setGeometry(QRect(0, 886, 1630, 55));
        BottomLabel->setStyleSheet(QString::fromUtf8(""));
        TitleLabel = new QLabel(PlayerDialog);
        TitleLabel->setObjectName(QString::fromUtf8("TitleLabel"));
        TitleLabel->setGeometry(QRect(0, 0, 1630, 64));
        TitleLabel->setStyleSheet(QString::fromUtf8(""));
        BodyWidget = new QWidget(PlayerDialog);
        BodyWidget->setObjectName(QString::fromUtf8("BodyWidget"));
        BodyWidget->setGeometry(QRect(0, 0, 1630, 940));
        RightWidget = new QWidget(BodyWidget);
        RightWidget->setObjectName(QString::fromUtf8("RightWidget"));
        RightWidget->setGeometry(QRect(1263, 84, 340, 790));
        RightWidget->setStyleSheet(QString::fromUtf8("\n"
"QListView::item:hover{\n"
"        background: #1C9BD9;\n"
"}\n"
"\n"
"QScrollBar:vertical\n"
"{\n"
"    width:6px;\n"
"    background:rgba(0,0,0,0%);\n"
"    margin:0px,0px,0px,0px;\n"
"}\n"
"QScrollBar::handle:vertical\n"
"{\n"
"    width:6px;\n"
"    background:rgba(0,0,0,25%);\n"
"    border-radius:3px;\n"
"    min-height:15;\n"
"}\n"
"QScrollBar::handle:vertical:hover\n"
"{\n"
"        width:6px;\n"
"    background:rgba(0,0,0,50%);\n"
"        border-radius:3px;\n"
"    min-height:15;\n"
"}\n"
"QScrollBar::add-line:vertical\n"
"{\n"
"        background-color: rgba(255, 255, 255, 0);\n"
"    height:6px;width:6px;\n"
"    subcontrol-position:bottom;\n"
"}\n"
"QScrollBar::sub-line:vertical\n"
"{\n"
"        background-color: rgba(255, 255, 255, 0);\n"
"    height:6px;width:6px;\n"
"    subcontrol-position:top;\n"
"}\n"
"/*\345\275\223\346\273\232\345\212\250\346\235\241\346\273\232\345\212\250\347\232\204\346\227\266\345\200\231\357\274\214\344\270\212\351\235\242\347\232\204\351\203\250\345\210\206\345"
                        "\222\214\344\270\213\351\235\242\347\232\204\351\203\250\345\210\206*/\n"
"QScrollBar::add-page:vertical,\n"
"QScrollBar::sub-page:vertical\n"
"{\n"
"    background:rgba(0,0,0,10%);\n"
"    border-radius:3px;\n"
"}\n"
"\n"
"QScrollBar:horizontal\n"
"{\n"
"    height:6px;\n"
"    background:rgba(0,0,0,0%);\n"
"    margin:0px,0px,0px,0px;\n"
"}\n"
"QScrollBar::handle:horizontal\n"
"{\n"
"    height:6px;\n"
"    background:rgba(0,0,0,25%);\n"
"    border-radius:3px;\n"
"    min-width:20px;\n"
"}\n"
"QScrollBar::handle:horizontal:hover\n"
"{\n"
"        height:6px;\n"
"    background:rgba(0,0,0,50%);\n"
"        border-radius:3px;\n"
"    min-width:20px;\n"
"}\n"
"QScrollBar::add-line:horizontal\n"
"{\n"
"        background-color: rgba(255, 255, 255, 0);\n"
"    height:6px;width:6px;\n"
"    subcontrol-position:right;\n"
"}\n"
"QScrollBar::sub-line:horizontal\n"
"{\n"
"        background-color: rgba(255, 255, 255, 0);\n"
"    height:6px;width:6px;\n"
"    subcontrol-position:left;\n"
"}\n"
"QScrollBar::add-page:ho"
                        "rizontal,\n"
"QScrollBar::sub-page:horizontal\n"
"{\n"
"    background:rgba(0,0,0,10%);\n"
"    border-radius:3px;\n"
"}\n"
"\n"
"#PackupIcon{\n"
"border-image: url(:/ImageResources/media/shipin-footicon5-2.png);\n"
"}\n"
"\n"
""));
        VideoListLab = new QLabel(RightWidget);
        VideoListLab->setObjectName(QString::fromUtf8("VideoListLab"));
        VideoListLab->setGeometry(QRect(30, 10, 151, 30));
        PackupIcon = new QLabel(RightWidget);
        PackupIcon->setObjectName(QString::fromUtf8("PackupIcon"));
        PackupIcon->setGeometry(QRect(290, 11, 30, 30));
        PackupIcon->setStyleSheet(QString::fromUtf8(""));
        PackupIcon->setText(QString::fromUtf8(""));
        PackupBtn = new QPushButton(RightWidget);
        PackupBtn->setObjectName(QString::fromUtf8("PackupBtn"));
        PackupBtn->setGeometry(QRect(200, 10, 115, 30));
        PackupBtn->setFlat(true);
        VideoListWidget = new QListWidget(RightWidget);
        VideoListWidget->setObjectName(QString::fromUtf8("VideoListWidget"));
        VideoListWidget->setGeometry(QRect(0, 60, 340, 700));
        VideoListWidget->setStyleSheet(QString::fromUtf8(""));
        line = new QFrame(RightWidget);
        line->setObjectName(QString::fromUtf8("line"));
        line->setGeometry(QRect(20, 45, 300, 4));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        VideoListLab->raise();
        PackupIcon->raise();
        PackupBtn->raise();
        line->raise();
        VideoListWidget->raise();
        ListBtn = new QPushButton(BodyWidget);
        ListBtn->setObjectName(QString::fromUtf8("ListBtn"));
        ListBtn->setGeometry(QRect(1604, 400, 24, 50));
        ListBtn->setStyleSheet(QString::fromUtf8(""));
        ListBtn->setText(QString::fromUtf8(""));
        ListBtn->setCheckable(true);
        VideoLab = new QLabel(BodyWidget);
        VideoLab->setObjectName(QString::fromUtf8("VideoLab"));
        VideoLab->setGeometry(QRect(40, 84, 1200, 675));
        VideoLab->setStyleSheet(QString::fromUtf8(""));
        VideoLab->setText(QString::fromUtf8(""));
        widget = new QWidget(BodyWidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(0, 764, 1630, 176));
        VideoCtrlWidget = new QWidget(widget);
        VideoCtrlWidget->setObjectName(QString::fromUtf8("VideoCtrlWidget"));
        VideoCtrlWidget->setGeometry(QRect(40, 65, 1200, 44));
        VideoCtrlWidget->setStyleSheet(QString::fromUtf8("#SoundBtn{\n"
"        border-image: url(:/ImageResources/media/shipin-footicon1-1.png);\n"
"}\n"
"#SoundBtn::pressed{\n"
"        border-image: url(:/ImageResources/media/shipin-footicon1-2.png);\n"
"}\n"
"\n"
"#SpeedBtn{\n"
"        border-image: url(:/ImageResources/media/shipin-footicon2-1.png);\n"
"}\n"
"#SpeedBtn::pressed{\n"
"        border-image: url(:/ImageResources/media/shipin-footicon2-2.png);\n"
"}\n"
"\n"
"\n"
"#FullBtn{\n"
"        border-image: url(:/ImageResources/media/shipin-footicon4-1.png);\n"
"}\n"
"#FullBtn::pressed{\n"
"        border-image: url(:/ImageResources/media/shipin-footicon4-2.png);\n"
"}\n"
"#CropBtn{\n"
"	border-image: url(:/ImageResources/media/shipin-footicon3-1.png);\n"
"}\n"
"#CropBtn::pressed{\n"
"	border-image: url(:/ImageResources/media/shipin-footicon3-2.png);\n"
"}"));
        PlayBtn = new QPushButton(VideoCtrlWidget);
        PlayBtn->setObjectName(QString::fromUtf8("PlayBtn"));
        PlayBtn->setGeometry(QRect(10, 7, 30, 30));
        PlayBtn->setText(QString::fromUtf8(""));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/ImageResources/media/shipin-footicon5-1.png"), QSize(), QIcon::Normal, QIcon::Off);
        icon.addFile(QString::fromUtf8(":/ImageResources/media/shipin-footicon6-2.png"), QSize(), QIcon::Normal, QIcon::On);
        PlayBtn->setIcon(icon);
        PlayBtn->setIconSize(QSize(32, 32));
        PlayBtn->setCheckable(true);
        VideoSlider = new MySlider(VideoCtrlWidget);
        VideoSlider->setObjectName(QString::fromUtf8("VideoSlider"));
        VideoSlider->setGeometry(QRect(50, 10, 871, 26));
        VideoSlider->setMaximum(1000);
        VideoSlider->setSingleStep(2);
        VideoSlider->setPageStep(100);
        VideoSlider->setTracking(false);
        VideoSlider->setOrientation(Qt::Horizontal);
        SpeedBtn = new QPushButton(VideoCtrlWidget);
        SpeedBtn->setObjectName(QString::fromUtf8("SpeedBtn"));
        SpeedBtn->setGeometry(QRect(1010, 7, 44, 30));
        SpeedBtn->setText(QString::fromUtf8(""));
        CropBtn = new QPushButton(VideoCtrlWidget);
        CropBtn->setObjectName(QString::fromUtf8("CropBtn"));
        CropBtn->setGeometry(QRect(1070, 7, 44, 30));
        CropBtn->setText(QString::fromUtf8(""));
        FullBtn = new QPushButton(VideoCtrlWidget);
        FullBtn->setObjectName(QString::fromUtf8("FullBtn"));
        FullBtn->setGeometry(QRect(1130, 7, 44, 30));
        FullBtn->setText(QString::fromUtf8(""));
        FullBtn->setCheckable(true);
        StopBtn = new QPushButton(VideoCtrlWidget);
        StopBtn->setObjectName(QString::fromUtf8("StopBtn"));
        StopBtn->setGeometry(QRect(930, 7, 41, 30));
        ListBtn->raise();
        widget->raise();
        RightWidget->raise();
        VideoLab->raise();
        CloseBtn = new QPushButton(PlayerDialog);
        CloseBtn->setObjectName(QString::fromUtf8("CloseBtn"));
        CloseBtn->setGeometry(QRect(1568, 17, 30, 30));
        CloseBtn->setText(QString::fromUtf8(""));
        DialogNameLab = new QLabel(PlayerDialog);
        DialogNameLab->setObjectName(QString::fromUtf8("DialogNameLab"));
        DialogNameLab->setGeometry(QRect(33, 22, 180, 30));
        CurrVideoLab = new QLabel(PlayerDialog);
        CurrVideoLab->setObjectName(QString::fromUtf8("CurrVideoLab"));
        CurrVideoLab->setGeometry(QRect(20, 900, 141, 30));
        CurrVideoLab->setStyleSheet(QString::fromUtf8(""));
        CurrVideoLab->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        CurrVideoValue = new QLabel(PlayerDialog);
        CurrVideoValue->setObjectName(QString::fromUtf8("CurrVideoValue"));
        CurrVideoValue->setGeometry(QRect(180, 900, 421, 30));
        CurrVideoValue->setText(QString::fromUtf8(""));
        CurrTime = new QLineEdit(PlayerDialog);
        CurrTime->setObjectName(QString::fromUtf8("CurrTime"));
        CurrTime->setEnabled(false);
        CurrTime->setGeometry(QRect(630, 896, 200, 38));
        CurrTime->setStyleSheet(QString::fromUtf8("font-size:28px;"));
        CurrTime->setInputMask(QString::fromUtf8(""));
        CurrTime->setText(QString::fromUtf8(""));
        CurrTime->setAlignment(Qt::AlignCenter);
        CurrTime->setReadOnly(true);
        ReportBtn = new QPushButton(PlayerDialog);
        ReportBtn->setObjectName(QString::fromUtf8("ReportBtn"));
        ReportBtn->setGeometry(QRect(1464, 900, 111, 30));
        SlopeBtn = new QPushButton(PlayerDialog);
        SlopeBtn->setObjectName(QString::fromUtf8("SlopeBtn"));
        SlopeBtn->setGeometry(QRect(1310, 900, 110, 30));
        TestBtn = new QPushButton(PlayerDialog);
        TestBtn->setObjectName(QString::fromUtf8("TestBtn"));
        TestBtn->setGeometry(QRect(420, 900, 75, 23));
        BodyWidget->raise();
        TitleLabel->raise();
        DialogNameLab->raise();
        CloseBtn->raise();
        BottomLabel->raise();
        CurrTime->raise();
        CurrVideoLab->raise();
        CurrVideoValue->raise();
        ReportBtn->raise();
        SlopeBtn->raise();
        TestBtn->raise();

        retranslateUi(PlayerDialog);

        QMetaObject::connectSlotsByName(PlayerDialog);
    } // setupUi

    void retranslateUi(QDialog *PlayerDialog)
    {
        BottomLabel->setText(QString());
        TitleLabel->setText(QString());
        VideoListLab->setText(QCoreApplication::translate("PlayerDialog", "\350\247\206\351\242\221\345\210\227\350\241\250", nullptr));
        PackupBtn->setText(QCoreApplication::translate("PlayerDialog", "\346\224\266\350\265\267", nullptr));
        StopBtn->setText(QCoreApplication::translate("PlayerDialog", "stop", nullptr));
        DialogNameLab->setText(QCoreApplication::translate("PlayerDialog", "\350\247\206\351\242\221\345\233\236\346\224\276", nullptr));
        CurrVideoLab->setText(QCoreApplication::translate("PlayerDialog", "\345\275\223\345\211\215\350\247\206\351\242\221:", nullptr));
        ReportBtn->setText(QCoreApplication::translate("PlayerDialog", "\347\224\237\346\210\220\346\212\245\345\221\212", nullptr));
        SlopeBtn->setText(QCoreApplication::translate("PlayerDialog", "\345\235\241\345\272\246\350\241\250", nullptr));
        TestBtn->setText(QCoreApplication::translate("PlayerDialog", "PushButton", nullptr));
        (void)PlayerDialog;
    } // retranslateUi

};

namespace Ui {
    class PlayerDialog: public Ui_PlayerDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PLAYERDIALOG_H
