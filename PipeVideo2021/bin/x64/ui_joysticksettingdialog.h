/********************************************************************************
** Form generated from reading UI file 'joysticksettingdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_JOYSTICKSETTINGDIALOG_H
#define UI_JOYSTICKSETTINGDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_JoystickSettingDialog
{
public:
    QWidget *centralWidget;
    QLabel *ltLabel;
    QLabel *testXLabel;
    QLabel *testGuideRightLabel;
    QLabel *guideDownLabel;
    QLabel *testLTLabel;
    QLabel *guideUpLabel;
    QLineEdit *pidLineEdit;
    QComboBox *rightStickCenterComboBox;
    QWidget *buttonWidget;
    QPushButton *cancelButton;
    QPushButton *okButton;
    QLabel *leftStickCenterLabel;
    QComboBox *guideLeftComboBox;
    QLabel *testRBLabel;
    QLabel *startLabel;
    QPushButton *searchDevButton;
    QComboBox *leftStickComboBox;
    QComboBox *lbComboBox;
    QLabel *backLabel;
    QLabel *yLabel;
    QComboBox *guideRightComboBox;
    QLabel *testBLabel;
    QComboBox *guideDownComboBox;
    QLabel *testLSCLabel;
    QLabel *testRSLabel;
    QLabel *rightStickCenterLabel;
    QLabel *pidLabel;
    QComboBox *leftStickCenterComboBox;
    QComboBox *backComboBox;
    QLabel *rbLabel;
    QLabel *testALabel;
    QComboBox *ltComboBox;
    QLabel *testStartLabel;
    QLabel *testGuideLeftLabel;
    QComboBox *bComboBox;
    QComboBox *devsComboBox;
    QLabel *testYLabel;
    QLabel *testBackLabel;
    QLabel *vidLabel;
    QLabel *testLBLabel;
    QComboBox *rtComboBox;
    QPushButton *testDevButton;
    QLabel *sidePicLabel;
    QComboBox *guideUpComboBox;
    QLabel *rtLabel;
    QLabel *xLabel;
    QComboBox *rightStickComboBox;
    QComboBox *startComboBox;
    QComboBox *rbComboBox;
    QLabel *frontPicLabel;
    QLineEdit *vidLineEdit;
    QLabel *lbLabel;
    QLabel *leftStickLabel;
    QLabel *testRSCLabel;
    QLabel *testGuideUpLabel;
    QComboBox *yComboBox;
    QLabel *testGuideDownLabel;
    QWidget *titleWidget;
    QPushButton *closeButton;
    QLabel *titleLabel;
    QLabel *testLSLabel;
    QLabel *guideRightLabel;
    QPushButton *setDefaultButton;
    QComboBox *aComboBox;
    QLabel *guideLeftLabel;
    QLabel *testRTLabel;
    QComboBox *xComboBox;
    QLabel *aLabel;
    QLabel *rightStickLabel;
    QLabel *bLabel;
    QWidget *bodywidget;

    void setupUi(QDialog *JoystickSettingDialog)
    {
        if (JoystickSettingDialog->objectName().isEmpty())
            JoystickSettingDialog->setObjectName(QString::fromUtf8("JoystickSettingDialog"));
        JoystickSettingDialog->resize(1650, 1029);
        JoystickSettingDialog->setStyleSheet(QString::fromUtf8(""));
        centralWidget = new QWidget(JoystickSettingDialog);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        centralWidget->setGeometry(QRect(0, 0, 1650, 1031));
        centralWidget->setStyleSheet(QString::fromUtf8("QLabel{\n"
"font-size: 18px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #1C90D5;\n"
"line-height: 72px;\n"
"}\n"
"\n"
"QLineEdit{\n"
"background: rgba(28,144,213,0.1000);\n"
"border: 1px solid #1C90D5;\n"
"border-radius: 6px;\n"
"font-size: 16px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #000000;\n"
"line-height: 72px;\n"
"}\n"
"\n"
"#bodywidget{\n"
"background:#FFFFFF;\n"
"}\n"
"\n"
"#titleLabel {\n"
"    font-size: 20px;\n"
"    font-family: Microsoft YaHei;\n"
"    font-weight: bold;\n"
"    color: #FEFEFE;\n"
"    line-height: 72px;\n"
"}\n"
"\n"
"#closeButton{\n"
"        background-color: rgba(255, 255, 255, 0);\n"
"        border-image: url(:/ImageResources/media/set-lefticon-del1.png);\n"
"}\n"
"#closeButton:pressed {\n"
"        background-color: rgba(255, 255, 255, 0);\n"
"    border-image: url(:/ImageResources/media/set-lefticon-del2.png);\n"
"}\n"
"\n"
"#titleWidget{\n"
"background: #1C90D5;\n"
"border-top-left-radius: 13px;\n"
"border-top-right-radi"
                        "us: 13px;\n"
"}\n"
"\n"
"#buttonWidget{\n"
"background: #1C90D5;\n"
"border-bottom-left-radius: 13px;\n"
"border-bottom-right-radius: 13px;\n"
"}\n"
"\n"
"QPushButton{\n"
"background: #1DB9E5;\n"
"border-radius: 6px;\n"
"font-size: 14px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #FEFEFE;\n"
"line-height: 72px;\n"
"}\n"
"\n"
"QPushButton:pressed{\n"
"color: #1C9BD9;\n"
"background: #FFFFFF;\n"
"}\n"
"#Btn1,\n"
"#Btn2,\n"
"#Btn3,\n"
"#Btn4,\n"
"#Btn5,\n"
"#Btn6,\n"
"#Btn7,\n"
"#Btn8{\n"
"        border-image: url(:/ImageResources/joystick/btn3.png);\n"
"}\n"
"\n"
"\n"
"#SearchBtn{\n"
"        background-color: rgba(255, 255, 255, 0);\n"
"        border-image: url(:/ImageResources/joystick/btn1.png);\n"
"}\n"
"#SearchBtn:pressed{\n"
"        border-image: url(:/ImageResources/joystick/btn2.png);\n"
"}\n"
"\n"
"#TestBtn{\n"
"        background-color: rgba(255, 255, 255, 0);\n"
"        border-image: url(:/ImageResources/joystick/btn1.png);\n"
"}\n"
"#TestBtn:checked{\n"
"        border-ima"
                        "ge: url(:/ImageResources/joystick/btn2.png);\n"
"}\n"
"\n"
"#okBtn,\n"
"#cancelBtn{\n"
"background: #1DB9E5;\n"
"border-radius: 6px;\n"
"font-size: 14px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #FEFEFE;\n"
"line-height: 72px;\n"
"}\n"
"#okBtn:pressed,\n"
"#cancelBtn:pressed{\n"
"color: #1C9BD9;\n"
"background: #FFFFFF;\n"
"}\n"
"\n"
"QComboBox{\n"
"background: rgba(28,144,213,0.1000);\n"
"border: 2px solid #1C90D5;\n"
"border-radius: 10px;\n"
"font-size: 18px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"color: #1DB9E5;\n"
"line-height: 72px;\n"
"}\n"
"#sidePicLabel\n"
"{\n"
"border-image: url(:/ImageResources/joystick/\346\211\213\346\237\204-\344\276\247\351\235\242.back.png);\n"
"}\n"
"#frontPicLabel\n"
"{\n"
"border-image: url(:/ImageResources/joystick/\346\211\213\346\237\204-\346\255\243\351\235\242.back.png);\n"
"}\n"
"\n"
"\n"
""));
        ltLabel = new QLabel(centralWidget);
        ltLabel->setObjectName(QString::fromUtf8("ltLabel"));
        ltLabel->setGeometry(QRect(1470, 200, 171, 50));
        testXLabel = new QLabel(centralWidget);
        testXLabel->setObjectName(QString::fromUtf8("testXLabel"));
        testXLabel->setGeometry(QRect(927, 480, 40, 40));
        testXLabel->setStyleSheet(QString::fromUtf8(""));
        testXLabel->setPixmap(QPixmap(QString::fromUtf8(":/main_1080/resources/main_1080/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testXLabel->setScaledContents(true);
        testGuideRightLabel = new QLabel(centralWidget);
        testGuideRightLabel->setObjectName(QString::fromUtf8("testGuideRightLabel"));
        testGuideRightLabel->setGeometry(QRect(738, 598, 25, 25));
        testGuideRightLabel->setStyleSheet(QString::fromUtf8(""));
        testGuideRightLabel->setPixmap(QPixmap(QString::fromUtf8(":/main_1080/resources/main_1080/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testGuideRightLabel->setScaledContents(true);
        guideDownLabel = new QLabel(centralWidget);
        guideDownLabel->setObjectName(QString::fromUtf8("guideDownLabel"));
        guideDownLabel->setGeometry(QRect(9, 660, 161, 50));
        guideDownLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        testLTLabel = new QLabel(centralWidget);
        testLTLabel->setObjectName(QString::fromUtf8("testLTLabel"));
        testLTLabel->setGeometry(QRect(1005, 270, 35, 25));
        testLTLabel->setStyleSheet(QString::fromUtf8(""));
        testLTLabel->setPixmap(QPixmap(QString::fromUtf8(":/main_1080/resources/main_1080/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testLTLabel->setScaledContents(true);
        guideUpLabel = new QLabel(centralWidget);
        guideUpLabel->setObjectName(QString::fromUtf8("guideUpLabel"));
        guideUpLabel->setGeometry(QRect(9, 520, 161, 50));
        guideUpLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        pidLineEdit = new QLineEdit(centralWidget);
        pidLineEdit->setObjectName(QString::fromUtf8("pidLineEdit"));
        pidLineEdit->setGeometry(QRect(890, 890, 91, 40));
        QFont font;
        font.setFamily(QString::fromUtf8("Microsoft YaHei"));
        font.setBold(false);
        font.setWeight(50);
        pidLineEdit->setFont(font);
        pidLineEdit->setStyleSheet(QString::fromUtf8(""));
        pidLineEdit->setInputMask(QString::fromUtf8(""));
        pidLineEdit->setText(QString::fromUtf8("0000"));
        pidLineEdit->setAlignment(Qt::AlignCenter);
        pidLineEdit->setReadOnly(true);
        rightStickCenterComboBox = new QComboBox(centralWidget);
        rightStickCenterComboBox->setObjectName(QString::fromUtf8("rightStickCenterComboBox"));
        rightStickCenterComboBox->setEnabled(false);
        rightStickCenterComboBox->setGeometry(QRect(1200, 730, 250, 50));
        buttonWidget = new QWidget(centralWidget);
        buttonWidget->setObjectName(QString::fromUtf8("buttonWidget"));
        buttonWidget->setGeometry(QRect(0, 970, 1650, 60));
        buttonWidget->setStyleSheet(QString::fromUtf8(""));
        cancelButton = new QPushButton(buttonWidget);
        cancelButton->setObjectName(QString::fromUtf8("cancelButton"));
        cancelButton->setGeometry(QRect(670, 16, 110, 32));
        cancelButton->setMaximumSize(QSize(16777215, 32));
        cancelButton->setFont(font);
        cancelButton->setStyleSheet(QString::fromUtf8(""));
        okButton = new QPushButton(buttonWidget);
        okButton->setObjectName(QString::fromUtf8("okButton"));
        okButton->setGeometry(QRect(875, 16, 110, 32));
        okButton->setMaximumSize(QSize(16777215, 32));
        okButton->setFont(font);
        okButton->setStyleSheet(QString::fromUtf8(""));
        leftStickCenterLabel = new QLabel(centralWidget);
        leftStickCenterLabel->setObjectName(QString::fromUtf8("leftStickCenterLabel"));
        leftStickCenterLabel->setGeometry(QRect(9, 380, 161, 50));
        leftStickCenterLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        guideLeftComboBox = new QComboBox(centralWidget);
        guideLeftComboBox->setObjectName(QString::fromUtf8("guideLeftComboBox"));
        guideLeftComboBox->setEnabled(true);
        guideLeftComboBox->setGeometry(QRect(190, 590, 250, 50));
        testRBLabel = new QLabel(centralWidget);
        testRBLabel->setObjectName(QString::fromUtf8("testRBLabel"));
        testRBLabel->setGeometry(QRect(605, 220, 35, 25));
        testRBLabel->setStyleSheet(QString::fromUtf8(""));
        testRBLabel->setPixmap(QPixmap(QString::fromUtf8(":/main_1080/resources/main_1080/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testRBLabel->setScaledContents(true);
        startLabel = new QLabel(centralWidget);
        startLabel->setObjectName(QString::fromUtf8("startLabel"));
        startLabel->setGeometry(QRect(1470, 310, 171, 50));
        searchDevButton = new QPushButton(centralWidget);
        searchDevButton->setObjectName(QString::fromUtf8("searchDevButton"));
        searchDevButton->setGeometry(QRect(550, 830, 100, 100));
        searchDevButton->setFont(font);
        searchDevButton->setStyleSheet(QString::fromUtf8("#searchDevButton{\n"
"	border-image: url(:/main_1080/resources/main_1080/joystick/\347\202\271\345\207\273_\351\273\230\350\256\244.png);\n"
"	color: rgba(255,255,255,255);\n"
"}\n"
"#searchDevButton::pressed{\n"
"	border-image: url(:/main_1080/resources/main_1080/joystick/\347\202\271\345\207\273_\346\214\211\344\270\213.png);\n"
"	color: rgba(255,255,255,128);\n"
"}"));
        leftStickComboBox = new QComboBox(centralWidget);
        leftStickComboBox->setObjectName(QString::fromUtf8("leftStickComboBox"));
        leftStickComboBox->setEnabled(false);
        leftStickComboBox->setGeometry(QRect(190, 310, 250, 50));
        lbComboBox = new QComboBox(centralWidget);
        lbComboBox->setObjectName(QString::fromUtf8("lbComboBox"));
        lbComboBox->setEnabled(true);
        lbComboBox->setGeometry(QRect(1200, 130, 250, 50));
        backLabel = new QLabel(centralWidget);
        backLabel->setObjectName(QString::fromUtf8("backLabel"));
        backLabel->setGeometry(QRect(9, 450, 161, 50));
        backLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        yLabel = new QLabel(centralWidget);
        yLabel->setObjectName(QString::fromUtf8("yLabel"));
        yLabel->setGeometry(QRect(1470, 380, 171, 50));
        guideRightComboBox = new QComboBox(centralWidget);
        guideRightComboBox->setObjectName(QString::fromUtf8("guideRightComboBox"));
        guideRightComboBox->setEnabled(true);
        guideRightComboBox->setGeometry(QRect(190, 730, 250, 50));
        testBLabel = new QLabel(centralWidget);
        testBLabel->setObjectName(QString::fromUtf8("testBLabel"));
        testBLabel->setGeometry(QRect(1025, 480, 40, 40));
        testBLabel->setStyleSheet(QString::fromUtf8(""));
        testBLabel->setPixmap(QPixmap(QString::fromUtf8(":/main_1080/resources/main_1080/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testBLabel->setScaledContents(true);
        guideDownComboBox = new QComboBox(centralWidget);
        guideDownComboBox->setObjectName(QString::fromUtf8("guideDownComboBox"));
        guideDownComboBox->setEnabled(true);
        guideDownComboBox->setGeometry(QRect(190, 660, 250, 50));
        testLSCLabel = new QLabel(centralWidget);
        testLSCLabel->setObjectName(QString::fromUtf8("testLSCLabel"));
        testLSCLabel->setGeometry(QRect(598, 484, 24, 24));
        testLSCLabel->setStyleSheet(QString::fromUtf8(""));
        testLSCLabel->setPixmap(QPixmap(QString::fromUtf8(":/ImageResources/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testLSCLabel->setScaledContents(true);
        testRSLabel = new QLabel(centralWidget);
        testRSLabel->setObjectName(QString::fromUtf8("testRSLabel"));
        testRSLabel->setGeometry(QRect(890, 603, 20, 20));
        testRSLabel->setStyleSheet(QString::fromUtf8(""));
        testRSLabel->setPixmap(QPixmap(QString::fromUtf8(":/ImageResources/joystick/\346\221\207\346\235\206.png")));
        testRSLabel->setScaledContents(true);
        rightStickCenterLabel = new QLabel(centralWidget);
        rightStickCenterLabel->setObjectName(QString::fromUtf8("rightStickCenterLabel"));
        rightStickCenterLabel->setGeometry(QRect(1470, 730, 171, 50));
        pidLabel = new QLabel(centralWidget);
        pidLabel->setObjectName(QString::fromUtf8("pidLabel"));
        pidLabel->setGeometry(QRect(840, 890, 50, 40));
        pidLabel->setText(QString::fromUtf8("PID:"));
        leftStickCenterComboBox = new QComboBox(centralWidget);
        leftStickCenterComboBox->setObjectName(QString::fromUtf8("leftStickCenterComboBox"));
        leftStickCenterComboBox->setEnabled(false);
        leftStickCenterComboBox->setGeometry(QRect(190, 380, 250, 50));
        backComboBox = new QComboBox(centralWidget);
        backComboBox->setObjectName(QString::fromUtf8("backComboBox"));
        backComboBox->setEnabled(true);
        backComboBox->setGeometry(QRect(190, 450, 250, 50));
        rbLabel = new QLabel(centralWidget);
        rbLabel->setObjectName(QString::fromUtf8("rbLabel"));
        rbLabel->setGeometry(QRect(9, 130, 161, 50));
        rbLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        testALabel = new QLabel(centralWidget);
        testALabel->setObjectName(QString::fromUtf8("testALabel"));
        testALabel->setGeometry(QRect(977, 530, 40, 40));
        testALabel->setStyleSheet(QString::fromUtf8(""));
        testALabel->setPixmap(QPixmap(QString::fromUtf8(":/main_1080/resources/main_1080/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testALabel->setScaledContents(true);
        ltComboBox = new QComboBox(centralWidget);
        ltComboBox->setObjectName(QString::fromUtf8("ltComboBox"));
        ltComboBox->setEnabled(true);
        ltComboBox->setGeometry(QRect(1200, 200, 250, 50));
        testStartLabel = new QLabel(centralWidget);
        testStartLabel->setObjectName(QString::fromUtf8("testStartLabel"));
        testStartLabel->setGeometry(QRect(861, 492, 25, 25));
        testStartLabel->setStyleSheet(QString::fromUtf8(""));
        testStartLabel->setPixmap(QPixmap(QString::fromUtf8(":/main_1080/resources/main_1080/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testStartLabel->setScaledContents(true);
        testGuideLeftLabel = new QLabel(centralWidget);
        testGuideLeftLabel->setObjectName(QString::fromUtf8("testGuideLeftLabel"));
        testGuideLeftLabel->setGeometry(QRect(667, 600, 25, 25));
        testGuideLeftLabel->setStyleSheet(QString::fromUtf8(""));
        testGuideLeftLabel->setPixmap(QPixmap(QString::fromUtf8(":/main_1080/resources/main_1080/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testGuideLeftLabel->setScaledContents(true);
        bComboBox = new QComboBox(centralWidget);
        bComboBox->setObjectName(QString::fromUtf8("bComboBox"));
        bComboBox->setEnabled(true);
        bComboBox->setGeometry(QRect(1200, 590, 250, 50));
        devsComboBox = new QComboBox(centralWidget);
        devsComboBox->setObjectName(QString::fromUtf8("devsComboBox"));
        devsComboBox->setGeometry(QRect(670, 830, 311, 50));
        devsComboBox->setCurrentText(QString::fromUtf8(""));
        testYLabel = new QLabel(centralWidget);
        testYLabel->setObjectName(QString::fromUtf8("testYLabel"));
        testYLabel->setGeometry(QRect(976, 430, 40, 40));
        testYLabel->setStyleSheet(QString::fromUtf8(""));
        testYLabel->setPixmap(QPixmap(QString::fromUtf8(":/main_1080/resources/main_1080/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testYLabel->setScaledContents(true);
        testBackLabel = new QLabel(centralWidget);
        testBackLabel->setObjectName(QString::fromUtf8("testBackLabel"));
        testBackLabel->setGeometry(QRect(739, 493, 25, 25));
        testBackLabel->setStyleSheet(QString::fromUtf8(""));
        testBackLabel->setPixmap(QPixmap(QString::fromUtf8(":/main_1080/resources/main_1080/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testBackLabel->setScaledContents(true);
        vidLabel = new QLabel(centralWidget);
        vidLabel->setObjectName(QString::fromUtf8("vidLabel"));
        vidLabel->setGeometry(QRect(670, 890, 50, 40));
        vidLabel->setText(QString::fromUtf8("VID:"));
        testLBLabel = new QLabel(centralWidget);
        testLBLabel->setObjectName(QString::fromUtf8("testLBLabel"));
        testLBLabel->setGeometry(QRect(990, 223, 35, 25));
        testLBLabel->setStyleSheet(QString::fromUtf8(""));
        testLBLabel->setPixmap(QPixmap(QString::fromUtf8(":/main_1080/resources/main_1080/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testLBLabel->setScaledContents(true);
        rtComboBox = new QComboBox(centralWidget);
        rtComboBox->setObjectName(QString::fromUtf8("rtComboBox"));
        rtComboBox->setEnabled(true);
        rtComboBox->setGeometry(QRect(190, 200, 250, 50));
        testDevButton = new QPushButton(centralWidget);
        testDevButton->setObjectName(QString::fromUtf8("testDevButton"));
        testDevButton->setGeometry(QRect(1000, 830, 100, 100));
        testDevButton->setFont(font);
        testDevButton->setStyleSheet(QString::fromUtf8("#testDevButton{\n"
"	border-image: url(:/main_1080/resources/main_1080/joystick/\347\202\271\345\207\273_\351\273\230\350\256\244.png);\n"
"	color: rgba(255,255,255,255);\n"
"}\n"
"#testDevButton::checked{\n"
"	border-image: url(:/main_1080/resources/main_1080/joystick/\347\202\271\345\207\273_\346\214\211\344\270\213.png);\n"
"	color: rgba(255,255,255,128);\n"
"}"));
        testDevButton->setCheckable(true);
        sidePicLabel = new QLabel(centralWidget);
        sidePicLabel->setObjectName(QString::fromUtf8("sidePicLabel"));
        sidePicLabel->setGeometry(QRect(520, 80, 600, 300));
        sidePicLabel->setStyleSheet(QString::fromUtf8(""));
        guideUpComboBox = new QComboBox(centralWidget);
        guideUpComboBox->setObjectName(QString::fromUtf8("guideUpComboBox"));
        guideUpComboBox->setEnabled(true);
        guideUpComboBox->setGeometry(QRect(190, 520, 250, 50));
        rtLabel = new QLabel(centralWidget);
        rtLabel->setObjectName(QString::fromUtf8("rtLabel"));
        rtLabel->setGeometry(QRect(9, 200, 161, 50));
        rtLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        xLabel = new QLabel(centralWidget);
        xLabel->setObjectName(QString::fromUtf8("xLabel"));
        xLabel->setGeometry(QRect(1470, 450, 171, 50));
        rightStickComboBox = new QComboBox(centralWidget);
        rightStickComboBox->setObjectName(QString::fromUtf8("rightStickComboBox"));
        rightStickComboBox->setEnabled(false);
        rightStickComboBox->setGeometry(QRect(1200, 660, 250, 50));
        startComboBox = new QComboBox(centralWidget);
        startComboBox->setObjectName(QString::fromUtf8("startComboBox"));
        startComboBox->setEnabled(true);
        startComboBox->setGeometry(QRect(1200, 310, 250, 50));
        rbComboBox = new QComboBox(centralWidget);
        rbComboBox->setObjectName(QString::fromUtf8("rbComboBox"));
        rbComboBox->setEnabled(true);
        rbComboBox->setGeometry(QRect(190, 130, 250, 50));
        frontPicLabel = new QLabel(centralWidget);
        frontPicLabel->setObjectName(QString::fromUtf8("frontPicLabel"));
        frontPicLabel->setGeometry(QRect(521, 383, 600, 418));
        frontPicLabel->setStyleSheet(QString::fromUtf8(""));
        vidLineEdit = new QLineEdit(centralWidget);
        vidLineEdit->setObjectName(QString::fromUtf8("vidLineEdit"));
        vidLineEdit->setGeometry(QRect(720, 890, 91, 40));
        vidLineEdit->setFont(font);
        vidLineEdit->setStyleSheet(QString::fromUtf8(""));
        vidLineEdit->setInputMask(QString::fromUtf8(""));
        vidLineEdit->setText(QString::fromUtf8("0000"));
        vidLineEdit->setAlignment(Qt::AlignCenter);
        vidLineEdit->setReadOnly(true);
        lbLabel = new QLabel(centralWidget);
        lbLabel->setObjectName(QString::fromUtf8("lbLabel"));
        lbLabel->setGeometry(QRect(1470, 130, 171, 50));
        leftStickLabel = new QLabel(centralWidget);
        leftStickLabel->setObjectName(QString::fromUtf8("leftStickLabel"));
        leftStickLabel->setGeometry(QRect(9, 310, 161, 50));
        leftStickLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        testRSCLabel = new QLabel(centralWidget);
        testRSCLabel->setObjectName(QString::fromUtf8("testRSCLabel"));
        testRSCLabel->setGeometry(QRect(888, 601, 24, 24));
        testRSCLabel->setStyleSheet(QString::fromUtf8(""));
        testRSCLabel->setPixmap(QPixmap(QString::fromUtf8(":/ImageResources/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testRSCLabel->setScaledContents(true);
        testGuideUpLabel = new QLabel(centralWidget);
        testGuideUpLabel->setObjectName(QString::fromUtf8("testGuideUpLabel"));
        testGuideUpLabel->setGeometry(QRect(702, 567, 25, 25));
        testGuideUpLabel->setStyleSheet(QString::fromUtf8(""));
        testGuideUpLabel->setPixmap(QPixmap(QString::fromUtf8(":/main_1080/resources/main_1080/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testGuideUpLabel->setScaledContents(true);
        yComboBox = new QComboBox(centralWidget);
        yComboBox->setObjectName(QString::fromUtf8("yComboBox"));
        yComboBox->setEnabled(true);
        yComboBox->setGeometry(QRect(1200, 380, 250, 50));
        testGuideDownLabel = new QLabel(centralWidget);
        testGuideDownLabel->setObjectName(QString::fromUtf8("testGuideDownLabel"));
        testGuideDownLabel->setGeometry(QRect(701, 634, 25, 25));
        testGuideDownLabel->setStyleSheet(QString::fromUtf8(""));
        testGuideDownLabel->setPixmap(QPixmap(QString::fromUtf8(":/main_1080/resources/main_1080/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testGuideDownLabel->setScaledContents(true);
        titleWidget = new QWidget(centralWidget);
        titleWidget->setObjectName(QString::fromUtf8("titleWidget"));
        titleWidget->setGeometry(QRect(0, 0, 1650, 60));
        titleWidget->setStyleSheet(QString::fromUtf8(""));
        closeButton = new QPushButton(titleWidget);
        closeButton->setObjectName(QString::fromUtf8("closeButton"));
        closeButton->setGeometry(QRect(1600, 15, 30, 30));
        closeButton->setStyleSheet(QString::fromUtf8(""));
        closeButton->setFlat(false);
        titleLabel = new QLabel(titleWidget);
        titleLabel->setObjectName(QString::fromUtf8("titleLabel"));
        titleLabel->setGeometry(QRect(30, 13, 300, 30));
        QFont font1;
        font1.setFamily(QString::fromUtf8("Microsoft YaHei"));
        font1.setBold(true);
        font1.setItalic(false);
        font1.setWeight(75);
        titleLabel->setFont(font1);
        titleLabel->setStyleSheet(QString::fromUtf8("color: #ffffff;\n"
"image: url(\"\");"));
        testLSLabel = new QLabel(centralWidget);
        testLSLabel->setObjectName(QString::fromUtf8("testLSLabel"));
        testLSLabel->setGeometry(QRect(600, 486, 20, 20));
        testLSLabel->setStyleSheet(QString::fromUtf8(""));
        testLSLabel->setPixmap(QPixmap(QString::fromUtf8(":/ImageResources/joystick/\346\221\207\346\235\206.png")));
        testLSLabel->setScaledContents(true);
        guideRightLabel = new QLabel(centralWidget);
        guideRightLabel->setObjectName(QString::fromUtf8("guideRightLabel"));
        guideRightLabel->setGeometry(QRect(9, 730, 161, 50));
        guideRightLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        setDefaultButton = new QPushButton(centralWidget);
        setDefaultButton->setObjectName(QString::fromUtf8("setDefaultButton"));
        setDefaultButton->setGeometry(QRect(750, 750, 150, 50));
        setDefaultButton->setFont(font);
        setDefaultButton->setStyleSheet(QString::fromUtf8("#setDefaultButton{\n"
"	border: 0px;\n"
"	color: #ffffff;\n"
"	border-image: url(:/main_1080/resources/main_1080/btn/btn_control.png);\n"
"}\n"
"#setDefaultButton:pressed{\n"
"	border-image: url(:/main_1080/resources/main_1080/btn/btn_control_pre.png);\n"
"}"));
        aComboBox = new QComboBox(centralWidget);
        aComboBox->setObjectName(QString::fromUtf8("aComboBox"));
        aComboBox->setEnabled(true);
        aComboBox->setGeometry(QRect(1200, 520, 250, 50));
        guideLeftLabel = new QLabel(centralWidget);
        guideLeftLabel->setObjectName(QString::fromUtf8("guideLeftLabel"));
        guideLeftLabel->setGeometry(QRect(9, 590, 161, 50));
        guideLeftLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        testRTLabel = new QLabel(centralWidget);
        testRTLabel->setObjectName(QString::fromUtf8("testRTLabel"));
        testRTLabel->setGeometry(QRect(592, 267, 35, 25));
        testRTLabel->setStyleSheet(QString::fromUtf8(""));
        testRTLabel->setPixmap(QPixmap(QString::fromUtf8(":/main_1080/resources/main_1080/joystick/\346\265\213\350\257\225\351\224\256.png")));
        testRTLabel->setScaledContents(true);
        xComboBox = new QComboBox(centralWidget);
        xComboBox->setObjectName(QString::fromUtf8("xComboBox"));
        xComboBox->setEnabled(true);
        xComboBox->setGeometry(QRect(1200, 450, 250, 50));
        aLabel = new QLabel(centralWidget);
        aLabel->setObjectName(QString::fromUtf8("aLabel"));
        aLabel->setGeometry(QRect(1470, 520, 171, 50));
        rightStickLabel = new QLabel(centralWidget);
        rightStickLabel->setObjectName(QString::fromUtf8("rightStickLabel"));
        rightStickLabel->setGeometry(QRect(1470, 660, 171, 50));
        bLabel = new QLabel(centralWidget);
        bLabel->setObjectName(QString::fromUtf8("bLabel"));
        bLabel->setGeometry(QRect(1470, 590, 171, 50));
        bodywidget = new QWidget(centralWidget);
        bodywidget->setObjectName(QString::fromUtf8("bodywidget"));
        bodywidget->setGeometry(QRect(0, 59, 1650, 911));
        bodywidget->setStyleSheet(QString::fromUtf8(""));
        bodywidget->raise();
        ltLabel->raise();
        guideDownLabel->raise();
        guideUpLabel->raise();
        pidLineEdit->raise();
        rightStickCenterComboBox->raise();
        buttonWidget->raise();
        leftStickCenterLabel->raise();
        guideLeftComboBox->raise();
        searchDevButton->raise();
        leftStickComboBox->raise();
        lbComboBox->raise();
        backLabel->raise();
        yLabel->raise();
        guideRightComboBox->raise();
        guideDownComboBox->raise();
        rightStickCenterLabel->raise();
        pidLabel->raise();
        leftStickCenterComboBox->raise();
        backComboBox->raise();
        rbLabel->raise();
        ltComboBox->raise();
        bComboBox->raise();
        devsComboBox->raise();
        vidLabel->raise();
        rtComboBox->raise();
        testDevButton->raise();
        sidePicLabel->raise();
        guideUpComboBox->raise();
        rtLabel->raise();
        xLabel->raise();
        rightStickComboBox->raise();
        startComboBox->raise();
        rbComboBox->raise();
        frontPicLabel->raise();
        vidLineEdit->raise();
        lbLabel->raise();
        leftStickLabel->raise();
        testGuideUpLabel->raise();
        yComboBox->raise();
        testGuideDownLabel->raise();
        titleWidget->raise();
        testLSLabel->raise();
        guideRightLabel->raise();
        setDefaultButton->raise();
        aComboBox->raise();
        guideLeftLabel->raise();
        testRTLabel->raise();
        xComboBox->raise();
        aLabel->raise();
        rightStickLabel->raise();
        bLabel->raise();
        testLTLabel->raise();
        testLBLabel->raise();
        testGuideRightLabel->raise();
        testGuideLeftLabel->raise();
        testBackLabel->raise();
        testBLabel->raise();
        testALabel->raise();
        startLabel->raise();
        testStartLabel->raise();
        testXLabel->raise();
        testYLabel->raise();
        testLSCLabel->raise();
        testRSLabel->raise();
        testRSCLabel->raise();
        testRBLabel->raise();

        retranslateUi(JoystickSettingDialog);

        closeButton->setDefault(false);


        QMetaObject::connectSlotsByName(JoystickSettingDialog);
    } // setupUi

    void retranslateUi(QDialog *JoystickSettingDialog)
    {
        JoystickSettingDialog->setWindowTitle(QCoreApplication::translate("JoystickSettingDialog", "Dialog", nullptr));
        ltLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\346\214\211\351\224\256-LT", nullptr));
        testXLabel->setText(QString());
        testGuideRightLabel->setText(QString());
        guideDownLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\345\257\274\350\210\252\351\224\256-\344\270\213", nullptr));
        testLTLabel->setText(QString());
        guideUpLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\345\257\274\350\210\252\351\224\256-\344\270\212", nullptr));
        cancelButton->setText(QCoreApplication::translate("JoystickSettingDialog", "\345\217\226\346\266\210", nullptr));
        okButton->setText(QCoreApplication::translate("JoystickSettingDialog", "\347\241\256\350\256\244", nullptr));
        leftStickCenterLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\345\267\246\346\221\207\346\235\206\346\214\211\351\224\256", nullptr));
        testRBLabel->setText(QString());
        startLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\346\214\211\351\224\256-Start", nullptr));
        searchDevButton->setText(QCoreApplication::translate("JoystickSettingDialog", "\346\220\234 \347\264\242", nullptr));
        backLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\346\214\211\351\224\256-Back", nullptr));
        yLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\346\214\211\351\224\256-Y", nullptr));
        testBLabel->setText(QString());
        testLSCLabel->setText(QString());
        testRSLabel->setText(QString());
        rightStickCenterLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\345\217\263\346\221\207\346\235\206\346\214\211\351\224\256", nullptr));
        rbLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\346\214\211\351\224\256-RB", nullptr));
        testALabel->setText(QString());
        testStartLabel->setText(QString());
        testGuideLeftLabel->setText(QString());
        testYLabel->setText(QString());
        testBackLabel->setText(QString());
        testLBLabel->setText(QString());
        testDevButton->setText(QCoreApplication::translate("JoystickSettingDialog", "\346\265\213 \350\257\225", nullptr));
        sidePicLabel->setText(QString());
        rtLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\346\214\211\351\224\256-RT", nullptr));
        xLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\346\214\211\351\224\256-X", nullptr));
        frontPicLabel->setText(QString());
        lbLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\346\214\211\351\224\256-LB", nullptr));
        leftStickLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\345\267\246\346\221\207\346\235\206", nullptr));
        testRSCLabel->setText(QString());
        testGuideUpLabel->setText(QString());
        testGuideDownLabel->setText(QString());
        titleLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\351\201\245\346\216\247\345\231\250\351\205\215\347\275\256", nullptr));
        testLSLabel->setText(QString());
        guideRightLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\345\257\274\350\210\252\351\224\256-\345\217\263", nullptr));
        setDefaultButton->setText(QCoreApplication::translate("JoystickSettingDialog", "\351\273\230\350\256\244\345\200\274", nullptr));
        guideLeftLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\345\257\274\350\210\252\351\224\256-\345\267\246", nullptr));
        testRTLabel->setText(QString());
        aLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\346\214\211\351\224\256-A", nullptr));
        rightStickLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\345\217\263\346\221\207\346\235\206", nullptr));
        bLabel->setText(QCoreApplication::translate("JoystickSettingDialog", "\346\214\211\351\224\256-B", nullptr));
    } // retranslateUi

};

namespace Ui {
    class JoystickSettingDialog: public Ui_JoystickSettingDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_JOYSTICKSETTINGDIALOG_H
