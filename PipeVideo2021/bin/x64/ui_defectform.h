/********************************************************************************
** Form generated from reading UI file 'defectform.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DEFECTFORM_H
#define UI_DEFECTFORM_H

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

class Ui_DefectForm
{
public:
    QWidget *DefectWidget_en;
    QLineEdit *ClockVal2;
    QGroupBox *groupBox;
    QRadioButton *MainlineBtn;
    QRadioButton *ManholeBtn;
    QRadioButton *LateralBtn;
    QRadioButton *NoBtn;
    QLabel *GroupsLab;
    QFrame *line_en;
    QLineEdit *DistanceVal_en;
    QLabel *DefectremarkLab;
    QLineEdit *ClockVal1;
    QLineEdit *TimeVal_en;
    QComboBox *DefectcodeCBox;
    QLabel *ClockSwitchLab;
    QLabel *FilepathLab;
    QComboBox *SubcodeCBox;
    QTextEdit *DefectremarkVal;
    QLabel *FilepathLab1;
    QLabel *DefectlengthLab_en;
    QLabel *DistanceLab_en;
    QLineEdit *DefectlengthVal_en;
    QLabel *ToLab_en;
    QLabel *DefectcodeLab_en;
    QLineEdit *PipesegmentVal;
    QLabel *TimeLab_en;
    QCheckBox *NodefectBtn;
    QLineEdit *DefectcodeVal;
    QLineEdit *SubcodeVal;
    QLabel *ClockLab_en;
    QLineEdit *FilenameVal_en;
    QLabel *DescriptionLab;
    QComboBox *DefectgroupsCBox;
    QLabel *IncidentLab;
    QFrame *line_2;
    QLabel *DefecttypeLab;
    QLabel *PipesegmentLab1;
    QLabel *SubcodeLab;
    QLabel *StandardLab;
    QLineEdit *FilepathVal_en;
    QLabel *FilenameLab1;
    QLabel *ClockBgLab_en;
    QComboBox *comboBox;

    void setupUi(QWidget *DefectForm)
    {
        if (DefectForm->objectName().isEmpty())
            DefectForm->setObjectName(QString::fromUtf8("DefectForm"));
        DefectForm->resize(370, 780);
        DefectForm->setWindowTitle(QString::fromUtf8(""));
        DefectForm->setStyleSheet(QString::fromUtf8(""));
        DefectWidget_en = new QWidget(DefectForm);
        DefectWidget_en->setObjectName(QString::fromUtf8("DefectWidget_en"));
        DefectWidget_en->setGeometry(QRect(0, 0, 370, 780));
        DefectWidget_en->setStyleSheet(QString::fromUtf8(""));
        ClockVal2 = new QLineEdit(DefectWidget_en);
        ClockVal2->setObjectName(QString::fromUtf8("ClockVal2"));
        ClockVal2->setGeometry(QRect(150, 597, 20, 20));
        ClockVal2->setInputMask(QString::fromUtf8(""));
        ClockVal2->setText(QString::fromUtf8(""));
        ClockVal2->setMaxLength(2);
        ClockVal2->setAlignment(Qt::AlignCenter);
        groupBox = new QGroupBox(DefectWidget_en);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        groupBox->setGeometry(QRect(20, 330, 341, 34));
        groupBox->setTitle(QString::fromUtf8(""));
        MainlineBtn = new QRadioButton(groupBox);
        MainlineBtn->setObjectName(QString::fromUtf8("MainlineBtn"));
        MainlineBtn->setGeometry(QRect(0, 0, 100, 34));
        MainlineBtn->setText(QString::fromUtf8("Mainline"));
        ManholeBtn = new QRadioButton(groupBox);
        ManholeBtn->setObjectName(QString::fromUtf8("ManholeBtn"));
        ManholeBtn->setGeometry(QRect(110, 0, 100, 34));
        ManholeBtn->setText(QString::fromUtf8("Manhole"));
        LateralBtn = new QRadioButton(groupBox);
        LateralBtn->setObjectName(QString::fromUtf8("LateralBtn"));
        LateralBtn->setGeometry(QRect(220, 0, 100, 34));
        LateralBtn->setText(QString::fromUtf8("Lateral"));
        NoBtn = new QRadioButton(groupBox);
        NoBtn->setObjectName(QString::fromUtf8("NoBtn"));
        NoBtn->setGeometry(QRect(320, 40, 10, 10));
        GroupsLab = new QLabel(DefectWidget_en);
        GroupsLab->setObjectName(QString::fromUtf8("GroupsLab"));
        GroupsLab->setGeometry(QRect(20, 370, 100, 20));
        GroupsLab->setText(QString::fromUtf8("Defect groups"));
        line_en = new QFrame(DefectWidget_en);
        line_en->setObjectName(QString::fromUtf8("line_en"));
        line_en->setGeometry(QRect(20, 165, 330, 2));
        line_en->setFrameShape(QFrame::HLine);
        line_en->setFrameShadow(QFrame::Sunken);
        DistanceVal_en = new QLineEdit(DefectWidget_en);
        DistanceVal_en->setObjectName(QString::fromUtf8("DistanceVal_en"));
        DistanceVal_en->setGeometry(QRect(20, 275, 121, 20));
        DistanceVal_en->setInputMask(QString::fromUtf8(""));
        DistanceVal_en->setText(QString::fromUtf8(""));
        DistanceVal_en->setMaxLength(12);
        DefectremarkLab = new QLabel(DefectWidget_en);
        DefectremarkLab->setObjectName(QString::fromUtf8("DefectremarkLab"));
        DefectremarkLab->setGeometry(QRect(20, 660, 130, 20));
        DefectremarkLab->setText(QString::fromUtf8("Defect remarks:"));
        ClockVal1 = new QLineEdit(DefectWidget_en);
        ClockVal1->setObjectName(QString::fromUtf8("ClockVal1"));
        ClockVal1->setGeometry(QRect(100, 597, 20, 20));
        ClockVal1->setStyleSheet(QString::fromUtf8(""));
        ClockVal1->setInputMask(QString::fromUtf8(""));
        ClockVal1->setText(QString::fromUtf8(""));
        ClockVal1->setMaxLength(2);
        ClockVal1->setAlignment(Qt::AlignCenter);
        TimeVal_en = new QLineEdit(DefectWidget_en);
        TimeVal_en->setObjectName(QString::fromUtf8("TimeVal_en"));
        TimeVal_en->setGeometry(QRect(199, 275, 121, 20));
        TimeVal_en->setInputMask(QString::fromUtf8(""));
        TimeVal_en->setText(QString::fromUtf8(""));
        TimeVal_en->setMaxLength(12);
        DefectcodeCBox = new QComboBox(DefectWidget_en);
        DefectcodeCBox->setObjectName(QString::fromUtf8("DefectcodeCBox"));
        DefectcodeCBox->setGeometry(QRect(20, 460, 220, 30));
        DefectcodeCBox->setCurrentText(QString::fromUtf8(""));
        ClockSwitchLab = new QLabel(DefectWidget_en);
        ClockSwitchLab->setObjectName(QString::fromUtf8("ClockSwitchLab"));
        ClockSwitchLab->setGeometry(QRect(310, 595, 24, 24));
        ClockSwitchLab->setStyleSheet(QString::fromUtf8(""));
        ClockSwitchLab->setText(QString::fromUtf8(""));
        FilepathLab = new QLabel(DefectWidget_en);
        FilepathLab->setObjectName(QString::fromUtf8("FilepathLab"));
        FilepathLab->setGeometry(QRect(20, 10, 80, 30));
        FilepathLab->setText(QString::fromUtf8("File path"));
        SubcodeCBox = new QComboBox(DefectWidget_en);
        SubcodeCBox->setObjectName(QString::fromUtf8("SubcodeCBox"));
        SubcodeCBox->setGeometry(QRect(20, 560, 221, 30));
        SubcodeCBox->setCurrentText(QString::fromUtf8(""));
        DefectremarkVal = new QTextEdit(DefectWidget_en);
        DefectremarkVal->setObjectName(QString::fromUtf8("DefectremarkVal"));
        DefectremarkVal->setGeometry(QRect(20, 685, 330, 80));
        DefectremarkVal->setDocumentTitle(QString::fromUtf8(""));
        DefectremarkVal->setMarkdown(QString::fromUtf8(""));
        DefectremarkVal->setHtml(QString::fromUtf8("<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'SimSun'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px; font-family:'Microsoft YaHei'; font-size:12px;\"><br /></p></body></html>"));
        DefectremarkVal->setPlaceholderText(QString::fromUtf8(""));
        FilepathLab1 = new QLabel(DefectWidget_en);
        FilepathLab1->setObjectName(QString::fromUtf8("FilepathLab1"));
        FilepathLab1->setGeometry(QRect(20, 45, 80, 20));
        FilepathLab1->setText(QString::fromUtf8("File path"));
        DefectlengthLab_en = new QLabel(DefectWidget_en);
        DefectlengthLab_en->setObjectName(QString::fromUtf8("DefectlengthLab_en"));
        DefectlengthLab_en->setGeometry(QRect(20, 630, 100, 20));
        DefectlengthLab_en->setText(QString::fromUtf8("Defect length:"));
        DistanceLab_en = new QLabel(DefectWidget_en);
        DistanceLab_en->setObjectName(QString::fromUtf8("DistanceLab_en"));
        DistanceLab_en->setGeometry(QRect(20, 250, 101, 20));
        DistanceLab_en->setText(QString::fromUtf8("Distance:"));
        DefectlengthVal_en = new QLineEdit(DefectWidget_en);
        DefectlengthVal_en->setObjectName(QString::fromUtf8("DefectlengthVal_en"));
        DefectlengthVal_en->setGeometry(QRect(130, 625, 101, 30));
        DefectlengthVal_en->setInputMask(QString::fromUtf8(""));
        DefectlengthVal_en->setText(QString::fromUtf8(""));
        DefectlengthVal_en->setMaxLength(12);
        ToLab_en = new QLabel(DefectWidget_en);
        ToLab_en->setObjectName(QString::fromUtf8("ToLab_en"));
        ToLab_en->setGeometry(QRect(125, 597, 20, 20));
        ToLab_en->setText(QString::fromUtf8("to"));
        DefectcodeLab_en = new QLabel(DefectWidget_en);
        DefectcodeLab_en->setObjectName(QString::fromUtf8("DefectcodeLab_en"));
        DefectcodeLab_en->setGeometry(QRect(20, 435, 100, 20));
        DefectcodeLab_en->setText(QString::fromUtf8("Defect code:"));
        PipesegmentVal = new QLineEdit(DefectWidget_en);
        PipesegmentVal->setObjectName(QString::fromUtf8("PipesegmentVal"));
        PipesegmentVal->setGeometry(QRect(20, 225, 330, 20));
        PipesegmentVal->setInputMask(QString::fromUtf8(""));
        PipesegmentVal->setText(QString::fromUtf8(""));
        PipesegmentVal->setMaxLength(200);
        TimeLab_en = new QLabel(DefectWidget_en);
        TimeLab_en->setObjectName(QString::fromUtf8("TimeLab_en"));
        TimeLab_en->setGeometry(QRect(230, 250, 61, 20));
        TimeLab_en->setText(QString::fromUtf8("Time(s):"));
        NodefectBtn = new QCheckBox(DefectWidget_en);
        NodefectBtn->setObjectName(QString::fromUtf8("NodefectBtn"));
        NodefectBtn->setGeometry(QRect(249, 365, 90, 30));
        NodefectBtn->setText(QString::fromUtf8("No defect"));
        DefectcodeVal = new QLineEdit(DefectWidget_en);
        DefectcodeVal->setObjectName(QString::fromUtf8("DefectcodeVal"));
        DefectcodeVal->setGeometry(QRect(250, 460, 90, 30));
        DefectcodeVal->setInputMask(QString::fromUtf8(""));
        DefectcodeVal->setText(QString::fromUtf8(""));
        DefectcodeVal->setAlignment(Qt::AlignCenter);
        DefectcodeVal->setReadOnly(true);
        SubcodeVal = new QLineEdit(DefectWidget_en);
        SubcodeVal->setObjectName(QString::fromUtf8("SubcodeVal"));
        SubcodeVal->setGeometry(QRect(250, 560, 90, 30));
        SubcodeVal->setInputMask(QString::fromUtf8(""));
        SubcodeVal->setText(QString::fromUtf8(""));
        SubcodeVal->setAlignment(Qt::AlignCenter);
        SubcodeVal->setReadOnly(true);
        ClockLab_en = new QLabel(DefectWidget_en);
        ClockLab_en->setObjectName(QString::fromUtf8("ClockLab_en"));
        ClockLab_en->setGeometry(QRect(20, 597, 75, 20));
        ClockLab_en->setText(QString::fromUtf8("Clock from"));
        FilenameVal_en = new QLineEdit(DefectWidget_en);
        FilenameVal_en->setObjectName(QString::fromUtf8("FilenameVal_en"));
        FilenameVal_en->setGeometry(QRect(20, 130, 330, 20));
        FilenameVal_en->setInputMask(QString::fromUtf8(""));
        FilenameVal_en->setText(QString::fromUtf8(""));
        FilenameVal_en->setReadOnly(true);
        DescriptionLab = new QLabel(DefectWidget_en);
        DescriptionLab->setObjectName(QString::fromUtf8("DescriptionLab"));
        DescriptionLab->setGeometry(QRect(20, 510, 170, 30));
        DescriptionLab->setText(QString::fromUtf8("Defect description"));
        DefectgroupsCBox = new QComboBox(DefectWidget_en);
        DefectgroupsCBox->setObjectName(QString::fromUtf8("DefectgroupsCBox"));
        DefectgroupsCBox->setGeometry(QRect(20, 400, 320, 30));
        DefectgroupsCBox->setCurrentText(QString::fromUtf8(""));
        IncidentLab = new QLabel(DefectWidget_en);
        IncidentLab->setObjectName(QString::fromUtf8("IncidentLab"));
        IncidentLab->setGeometry(QRect(20, 300, 121, 20));
        IncidentLab->setText(QString::fromUtf8("Incident Code:"));
        line_2 = new QFrame(DefectWidget_en);
        line_2->setObjectName(QString::fromUtf8("line_2"));
        line_2->setGeometry(QRect(20, 505, 330, 2));
        line_2->setFrameShape(QFrame::HLine);
        line_2->setFrameShadow(QFrame::Sunken);
        DefecttypeLab = new QLabel(DefectWidget_en);
        DefecttypeLab->setObjectName(QString::fromUtf8("DefecttypeLab"));
        DefecttypeLab->setGeometry(QRect(20, 170, 111, 30));
        DefecttypeLab->setText(QString::fromUtf8("Defect types"));
        PipesegmentLab1 = new QLabel(DefectWidget_en);
        PipesegmentLab1->setObjectName(QString::fromUtf8("PipesegmentLab1"));
        PipesegmentLab1->setGeometry(QRect(20, 200, 121, 20));
        PipesegmentLab1->setText(QString::fromUtf8("Pipe segment:"));
        SubcodeLab = new QLabel(DefectWidget_en);
        SubcodeLab->setObjectName(QString::fromUtf8("SubcodeLab"));
        SubcodeLab->setGeometry(QRect(20, 538, 100, 16));
        SubcodeLab->setText(QString::fromUtf8("Sub code:"));
        StandardLab = new QLabel(DefectWidget_en);
        StandardLab->setObjectName(QString::fromUtf8("StandardLab"));
        StandardLab->setGeometry(QRect(200, 10, 150, 30));
        StandardLab->setText(QString::fromUtf8("STANDARD CODE"));
        FilepathVal_en = new QLineEdit(DefectWidget_en);
        FilepathVal_en->setObjectName(QString::fromUtf8("FilepathVal_en"));
        FilepathVal_en->setGeometry(QRect(20, 70, 330, 20));
        FilepathVal_en->setInputMask(QString::fromUtf8(""));
        FilepathVal_en->setText(QString::fromUtf8(""));
        FilepathVal_en->setReadOnly(true);
        FilenameLab1 = new QLabel(DefectWidget_en);
        FilenameLab1->setObjectName(QString::fromUtf8("FilenameLab1"));
        FilenameLab1->setGeometry(QRect(20, 100, 151, 20));
        FilenameLab1->setText(QString::fromUtf8("File name:(.jpg)"));
        ClockBgLab_en = new QLabel(DefectWidget_en);
        ClockBgLab_en->setObjectName(QString::fromUtf8("ClockBgLab_en"));
        ClockBgLab_en->setGeometry(QRect(176, 595, 134, 140));
        ClockBgLab_en->setStyleSheet(QString::fromUtf8(""));
        ClockBgLab_en->setText(QString::fromUtf8(""));
        comboBox = new QComboBox(DefectWidget_en);
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->setObjectName(QString::fromUtf8("comboBox"));
        comboBox->setGeometry(QRect(244, 627, 95, 28));

        retranslateUi(DefectForm);

        QMetaObject::connectSlotsByName(DefectForm);
    } // setupUi

    void retranslateUi(QWidget *DefectForm)
    {
        NoBtn->setText(QString());
        comboBox->setItemText(0, QCoreApplication::translate("DefectForm", "ft", nullptr));
        comboBox->setItemText(1, QCoreApplication::translate("DefectForm", "mm", nullptr));

        (void)DefectForm;
    } // retranslateUi

};

namespace Ui {
    class DefectForm: public Ui_DefectForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DEFECTFORM_H
