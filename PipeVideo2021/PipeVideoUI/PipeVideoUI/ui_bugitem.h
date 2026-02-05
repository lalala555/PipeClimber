/********************************************************************************
** Form generated from reading UI file 'bugitem.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BUGITEM_H
#define UI_BUGITEM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_BugItem
{
public:
    QLabel *ToLab_en;
    QLabel *TimeLab_en;
    QLabel *ClockLab_en;
    QLabel *label;
    QTextEdit *DefectremarkVal;
    QLineEdit *FilepathVal_en;
    QLabel *PipesegmentLab1;
    QLineEdit *SubcodeVal;
    QLineEdit *FilenameVal_en;
    QLabel *DescriptionLab;
    QLabel *DefectremarkLab;
    QLineEdit *ClockVal1;
    QLabel *SubcodeLab;
    QLabel *DistanceLab_en;
    QFrame *line_en;
    QGroupBox *groupBox;
    QRadioButton *MainlineBtn;
    QRadioButton *ManholeBtn;
    QRadioButton *LateralBtn;
    QRadioButton *NoBtn;
    QComboBox *DefectgroupsCBox;
    QCheckBox *HeadBox;
    QLabel *GroupsLab;
    QLabel *FilenameLab1;
    QCheckBox *NodefectBtn;
    QLabel *StandardLab;
    QLineEdit *TimeVal_en;
    QLineEdit *ClockVal2;
    QLineEdit *DefectlengthVal_en;
    QLabel *IncidentLab;
    QLabel *DefectlengthLab_en;
    QLineEdit *PipesegmentVal;
    QLabel *FilepathLab1;
    QLabel *DefecttypeLab;
    QLineEdit *DistanceVal_en;
    QLabel *FilepathLab;
    QComboBox *SubcodeCBox;
    QLineEdit *DefectcodeVal;
    QLabel *DefectcodeLab_en;
    QComboBox *DefectcodeCBox;
    QLabel *ClockBgLab_en;
    QLabel *ClockSwitchLab;

    void setupUi(QWidget *BugItem)
    {
        if (BugItem->objectName().isEmpty())
            BugItem->setObjectName(QString::fromUtf8("BugItem"));
        BugItem->resize(1575, 450);
        BugItem->setStyleSheet(QString::fromUtf8("font-size:14px;"));
        ToLab_en = new QLabel(BugItem);
        ToLab_en->setObjectName(QString::fromUtf8("ToLab_en"));
        ToLab_en->setGeometry(QRect(1270, 260, 20, 20));
        ToLab_en->setText(QString::fromUtf8("to"));
        TimeLab_en = new QLabel(BugItem);
        TimeLab_en->setObjectName(QString::fromUtf8("TimeLab_en"));
        TimeLab_en->setGeometry(QRect(961, 190, 61, 20));
        TimeLab_en->setText(QString::fromUtf8("Time(s):"));
        ClockLab_en = new QLabel(BugItem);
        ClockLab_en->setObjectName(QString::fromUtf8("ClockLab_en"));
        ClockLab_en->setGeometry(QRect(1150, 260, 81, 20));
        ClockLab_en->setText(QString::fromUtf8("Clock from"));
        label = new QLabel(BugItem);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(177, 110, 400, 225));
        DefectremarkVal = new QTextEdit(BugItem);
        DefectremarkVal->setObjectName(QString::fromUtf8("DefectremarkVal"));
        DefectremarkVal->setGeometry(QRect(1150, 348, 330, 80));
        DefectremarkVal->setDocumentTitle(QString::fromUtf8(""));
        DefectremarkVal->setMarkdown(QString::fromUtf8(""));
        DefectremarkVal->setHtml(QString::fromUtf8("<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'SimSun'; font-size:14px; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px; font-family:'Microsoft YaHei'; font-size:9pt;\"><br /></p></body></html>"));
        DefectremarkVal->setPlaceholderText(QString::fromUtf8(""));
        FilepathVal_en = new QLineEdit(BugItem);
        FilepathVal_en->setObjectName(QString::fromUtf8("FilepathVal_en"));
        FilepathVal_en->setGeometry(QRect(750, 50, 761, 21));
        FilepathVal_en->setInputMask(QString::fromUtf8(""));
        FilepathVal_en->setText(QString::fromUtf8(""));
        FilepathVal_en->setReadOnly(true);
        PipesegmentLab1 = new QLabel(BugItem);
        PipesegmentLab1->setObjectName(QString::fromUtf8("PipesegmentLab1"));
        PipesegmentLab1->setGeometry(QRect(751, 150, 121, 20));
        PipesegmentLab1->setText(QString::fromUtf8("Pipe segment:"));
        SubcodeVal = new QLineEdit(BugItem);
        SubcodeVal->setObjectName(QString::fromUtf8("SubcodeVal"));
        SubcodeVal->setGeometry(QRect(1380, 223, 90, 30));
        SubcodeVal->setInputMask(QString::fromUtf8(""));
        SubcodeVal->setText(QString::fromUtf8(""));
        SubcodeVal->setAlignment(Qt::AlignCenter);
        SubcodeVal->setReadOnly(true);
        FilenameVal_en = new QLineEdit(BugItem);
        FilenameVal_en->setObjectName(QString::fromUtf8("FilenameVal_en"));
        FilenameVal_en->setGeometry(QRect(750, 100, 741, 20));
        FilenameVal_en->setInputMask(QString::fromUtf8(""));
        FilenameVal_en->setText(QString::fromUtf8(""));
        FilenameVal_en->setReadOnly(true);
        DescriptionLab = new QLabel(BugItem);
        DescriptionLab->setObjectName(QString::fromUtf8("DescriptionLab"));
        DescriptionLab->setGeometry(QRect(1150, 173, 170, 30));
        DescriptionLab->setText(QString::fromUtf8("Defect description"));
        DefectremarkLab = new QLabel(BugItem);
        DefectremarkLab->setObjectName(QString::fromUtf8("DefectremarkLab"));
        DefectremarkLab->setGeometry(QRect(1150, 323, 130, 20));
        DefectremarkLab->setText(QString::fromUtf8("Defect remarks:"));
        ClockVal1 = new QLineEdit(BugItem);
        ClockVal1->setObjectName(QString::fromUtf8("ClockVal1"));
        ClockVal1->setGeometry(QRect(1240, 260, 30, 20));
        ClockVal1->setStyleSheet(QString::fromUtf8(""));
        ClockVal1->setInputMask(QString::fromUtf8(""));
        ClockVal1->setText(QString::fromUtf8(""));
        ClockVal1->setMaxLength(2);
        ClockVal1->setAlignment(Qt::AlignCenter);
        SubcodeLab = new QLabel(BugItem);
        SubcodeLab->setObjectName(QString::fromUtf8("SubcodeLab"));
        SubcodeLab->setGeometry(QRect(1150, 201, 100, 16));
        SubcodeLab->setText(QString::fromUtf8("Sub code:"));
        DistanceLab_en = new QLabel(BugItem);
        DistanceLab_en->setObjectName(QString::fromUtf8("DistanceLab_en"));
        DistanceLab_en->setGeometry(QRect(751, 190, 101, 20));
        DistanceLab_en->setText(QString::fromUtf8("Distance:"));
        line_en = new QFrame(BugItem);
        line_en->setObjectName(QString::fromUtf8("line_en"));
        line_en->setGeometry(QRect(750, 122, 800, 2));
        line_en->setFrameShape(QFrame::HLine);
        line_en->setFrameShadow(QFrame::Sunken);
        groupBox = new QGroupBox(BugItem);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        groupBox->setGeometry(QRect(751, 260, 341, 41));
        groupBox->setTitle(QString::fromUtf8(""));
        MainlineBtn = new QRadioButton(groupBox);
        MainlineBtn->setObjectName(QString::fromUtf8("MainlineBtn"));
        MainlineBtn->setGeometry(QRect(0, 5, 100, 30));
        MainlineBtn->setText(QString::fromUtf8("Mainline"));
        ManholeBtn = new QRadioButton(groupBox);
        ManholeBtn->setObjectName(QString::fromUtf8("ManholeBtn"));
        ManholeBtn->setGeometry(QRect(110, 5, 100, 30));
        ManholeBtn->setText(QString::fromUtf8("Manhole"));
        LateralBtn = new QRadioButton(groupBox);
        LateralBtn->setObjectName(QString::fromUtf8("LateralBtn"));
        LateralBtn->setEnabled(true);
        LateralBtn->setGeometry(QRect(220, 5, 100, 30));
        LateralBtn->setText(QString::fromUtf8("Lateral"));
        NoBtn = new QRadioButton(groupBox);
        NoBtn->setObjectName(QString::fromUtf8("NoBtn"));
        NoBtn->setEnabled(false);
        NoBtn->setGeometry(QRect(320, 40, 10, 10));
        DefectgroupsCBox = new QComboBox(BugItem);
        DefectgroupsCBox->setObjectName(QString::fromUtf8("DefectgroupsCBox"));
        DefectgroupsCBox->setGeometry(QRect(751, 340, 320, 30));
        DefectgroupsCBox->setCurrentText(QString::fromUtf8(""));
        HeadBox = new QCheckBox(BugItem);
        HeadBox->setObjectName(QString::fromUtf8("HeadBox"));
        HeadBox->setGeometry(QRect(77, 190, 20, 20));
        GroupsLab = new QLabel(BugItem);
        GroupsLab->setObjectName(QString::fromUtf8("GroupsLab"));
        GroupsLab->setGeometry(QRect(751, 310, 100, 20));
        GroupsLab->setText(QString::fromUtf8("Defect groups"));
        FilenameLab1 = new QLabel(BugItem);
        FilenameLab1->setObjectName(QString::fromUtf8("FilenameLab1"));
        FilenameLab1->setGeometry(QRect(750, 80, 151, 20));
        FilenameLab1->setText(QString::fromUtf8("File name:(.jpg)"));
        NodefectBtn = new QCheckBox(BugItem);
        NodefectBtn->setObjectName(QString::fromUtf8("NodefectBtn"));
        NodefectBtn->setGeometry(QRect(969, 304, 111, 31));
        NodefectBtn->setText(QString::fromUtf8("No defect"));
        NodefectBtn->setCheckable(true);
        StandardLab = new QLabel(BugItem);
        StandardLab->setObjectName(QString::fromUtf8("StandardLab"));
        StandardLab->setGeometry(QRect(930, 0, 150, 30));
        StandardLab->setText(QString::fromUtf8("STANDARD CODE"));
        TimeVal_en = new QLineEdit(BugItem);
        TimeVal_en->setObjectName(QString::fromUtf8("TimeVal_en"));
        TimeVal_en->setGeometry(QRect(950, 210, 101, 20));
        TimeVal_en->setInputMask(QString::fromUtf8(""));
        TimeVal_en->setText(QString::fromUtf8(""));
        TimeVal_en->setMaxLength(12);
        ClockVal2 = new QLineEdit(BugItem);
        ClockVal2->setObjectName(QString::fromUtf8("ClockVal2"));
        ClockVal2->setGeometry(QRect(1290, 260, 30, 20));
        ClockVal2->setInputMask(QString::fromUtf8(""));
        ClockVal2->setText(QString::fromUtf8(""));
        ClockVal2->setMaxLength(2);
        ClockVal2->setAlignment(Qt::AlignCenter);
        DefectlengthVal_en = new QLineEdit(BugItem);
        DefectlengthVal_en->setObjectName(QString::fromUtf8("DefectlengthVal_en"));
        DefectlengthVal_en->setGeometry(QRect(1260, 288, 210, 30));
        DefectlengthVal_en->setInputMask(QString::fromUtf8(""));
        DefectlengthVal_en->setText(QString::fromUtf8(""));
        DefectlengthVal_en->setMaxLength(12);
        IncidentLab = new QLabel(BugItem);
        IncidentLab->setObjectName(QString::fromUtf8("IncidentLab"));
        IncidentLab->setGeometry(QRect(751, 230, 121, 20));
        IncidentLab->setText(QString::fromUtf8("Incident Code:"));
        DefectlengthLab_en = new QLabel(BugItem);
        DefectlengthLab_en->setObjectName(QString::fromUtf8("DefectlengthLab_en"));
        DefectlengthLab_en->setGeometry(QRect(1150, 293, 100, 20));
        DefectlengthLab_en->setText(QString::fromUtf8("Defect length:"));
        PipesegmentVal = new QLineEdit(BugItem);
        PipesegmentVal->setObjectName(QString::fromUtf8("PipesegmentVal"));
        PipesegmentVal->setGeometry(QRect(751, 170, 330, 20));
        PipesegmentVal->setInputMask(QString::fromUtf8(""));
        PipesegmentVal->setText(QString::fromUtf8(""));
        PipesegmentVal->setMaxLength(200);
        FilepathLab1 = new QLabel(BugItem);
        FilepathLab1->setObjectName(QString::fromUtf8("FilepathLab1"));
        FilepathLab1->setGeometry(QRect(750, 30, 80, 20));
        FilepathLab1->setText(QString::fromUtf8("File path"));
        DefecttypeLab = new QLabel(BugItem);
        DefecttypeLab->setObjectName(QString::fromUtf8("DefecttypeLab"));
        DefecttypeLab->setGeometry(QRect(751, 125, 111, 30));
        DefecttypeLab->setText(QString::fromUtf8("Defect types"));
        DistanceVal_en = new QLineEdit(BugItem);
        DistanceVal_en->setObjectName(QString::fromUtf8("DistanceVal_en"));
        DistanceVal_en->setGeometry(QRect(751, 210, 121, 20));
        DistanceVal_en->setInputMask(QString::fromUtf8(""));
        DistanceVal_en->setText(QString::fromUtf8(""));
        DistanceVal_en->setMaxLength(12);
        FilepathLab = new QLabel(BugItem);
        FilepathLab->setObjectName(QString::fromUtf8("FilepathLab"));
        FilepathLab->setGeometry(QRect(750, 3, 80, 30));
        FilepathLab->setText(QString::fromUtf8("File path"));
        SubcodeCBox = new QComboBox(BugItem);
        SubcodeCBox->setObjectName(QString::fromUtf8("SubcodeCBox"));
        SubcodeCBox->setGeometry(QRect(1150, 223, 220, 30));
        SubcodeCBox->setCurrentText(QString::fromUtf8(""));
        DefectcodeVal = new QLineEdit(BugItem);
        DefectcodeVal->setObjectName(QString::fromUtf8("DefectcodeVal"));
        DefectcodeVal->setGeometry(QRect(980, 400, 90, 30));
        DefectcodeVal->setInputMask(QString::fromUtf8(""));
        DefectcodeVal->setText(QString::fromUtf8(""));
        DefectcodeVal->setAlignment(Qt::AlignCenter);
        DefectcodeVal->setReadOnly(true);
        DefectcodeLab_en = new QLabel(BugItem);
        DefectcodeLab_en->setObjectName(QString::fromUtf8("DefectcodeLab_en"));
        DefectcodeLab_en->setGeometry(QRect(751, 380, 100, 20));
        DefectcodeLab_en->setText(QString::fromUtf8("Defect code:"));
        DefectcodeCBox = new QComboBox(BugItem);
        DefectcodeCBox->setObjectName(QString::fromUtf8("DefectcodeCBox"));
        DefectcodeCBox->setGeometry(QRect(751, 400, 220, 30));
        DefectcodeCBox->setCurrentText(QString::fromUtf8(""));
        ClockBgLab_en = new QLabel(BugItem);
        ClockBgLab_en->setObjectName(QString::fromUtf8("ClockBgLab_en"));
        ClockBgLab_en->setGeometry(QRect(1300, 280, 134, 140));
        ClockBgLab_en->setStyleSheet(QString::fromUtf8(""));
        ClockBgLab_en->setText(QString::fromUtf8(""));
        ClockSwitchLab = new QLabel(BugItem);
        ClockSwitchLab->setObjectName(QString::fromUtf8("ClockSwitchLab"));
        ClockSwitchLab->setGeometry(QRect(1440, 260, 24, 24));
        ClockSwitchLab->setStyleSheet(QString::fromUtf8(""));
        ClockSwitchLab->setText(QString::fromUtf8(""));

        retranslateUi(BugItem);

        QMetaObject::connectSlotsByName(BugItem);
    } // setupUi

    void retranslateUi(QWidget *BugItem)
    {
        BugItem->setWindowTitle(QCoreApplication::translate("BugItem", "Form", nullptr));
        label->setText(QString());
        NoBtn->setText(QString());
        HeadBox->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class BugItem: public Ui_BugItem {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BUGITEM_H
