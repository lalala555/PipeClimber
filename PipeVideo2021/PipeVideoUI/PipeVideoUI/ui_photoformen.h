/********************************************************************************
** Form generated from reading UI file 'photoformen.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PHOTOFORMEN_H
#define UI_PHOTOFORMEN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_PhotoFormEn
{
public:
    QWidget *DefectWidgetEn;
    QFrame *line_3;
    QFrame *line_4;
    QFrame *line_5;
    QFrame *line_6;
    QFrame *line_7;
    QFrame *line_8;
    QFrame *line_9;
    QLabel *DistanceLabEn;
    QLineEdit *DistanceValEn;
    QLabel *RefLabEn;
    QTextEdit *RefValueEn;
    QLabel *CodeLabEn;
    QLineEdit *CodeValEn;
    QLabel *ModifierLabEn;
    QComboBox *ModifierCBoxEn;
    QLabel *ContinuousLabEn;
    QComboBox *ContinuousCBoxEn;
    QLabel *ValueLabEn;
    QComboBox *ValueCBoxEn;
    QLabel *JointLabEn;
    QLineEdit *JointValEn;
    QLabel *LocationLabEn;
    QLineEdit *LocationValEn1;
    QLabel *ToLabEn;
    QLineEdit *LocationValEn2;
    QLabel *RemarkLabEn;
    QLabel *SizeLabEn;
    QLabel *InchesLabEn;
    QLabel *PercentLabEn;
    QLabel *FirstLabEn;
    QLabel *SecondLabEn;
    QLineEdit *FirstValEn;
    QLineEdit *SecondValEn;
    QLineEdit *PercentValEn;
    QTextEdit *RemarksValEn;

    void setupUi(QWidget *PhotoFormEn)
    {
        if (PhotoFormEn->objectName().isEmpty())
            PhotoFormEn->setObjectName(QString::fromUtf8("PhotoFormEn"));
        PhotoFormEn->resize(1210, 154);
        PhotoFormEn->setWindowTitle(QString::fromUtf8(""));
        PhotoFormEn->setStyleSheet(QString::fromUtf8(""));
        DefectWidgetEn = new QWidget(PhotoFormEn);
        DefectWidgetEn->setObjectName(QString::fromUtf8("DefectWidgetEn"));
        DefectWidgetEn->setGeometry(QRect(0, 0, 1210, 154));
        DefectWidgetEn->setStyleSheet(QString::fromUtf8(""));
        line_3 = new QFrame(DefectWidgetEn);
        line_3->setObjectName(QString::fromUtf8("line_3"));
        line_3->setGeometry(QRect(78, 10, 1, 134));
        line_3->setStyleSheet(QString::fromUtf8(""));
        line_3->setFrameShape(QFrame::VLine);
        line_3->setFrameShadow(QFrame::Sunken);
        line_4 = new QFrame(DefectWidgetEn);
        line_4->setObjectName(QString::fromUtf8("line_4"));
        line_4->setGeometry(QRect(163, 10, 1, 134));
        line_4->setFrameShape(QFrame::VLine);
        line_4->setFrameShadow(QFrame::Sunken);
        line_5 = new QFrame(DefectWidgetEn);
        line_5->setObjectName(QString::fromUtf8("line_5"));
        line_5->setGeometry(QRect(318, 10, 1, 134));
        line_5->setFrameShape(QFrame::VLine);
        line_5->setFrameShadow(QFrame::Sunken);
        line_6 = new QFrame(DefectWidgetEn);
        line_6->setObjectName(QString::fromUtf8("line_6"));
        line_6->setGeometry(QRect(471, 10, 1, 134));
        line_6->setFrameShape(QFrame::VLine);
        line_6->setFrameShadow(QFrame::Sunken);
        line_7 = new QFrame(DefectWidgetEn);
        line_7->setObjectName(QString::fromUtf8("line_7"));
        line_7->setGeometry(QRect(773, 10, 1, 134));
        line_7->setFrameShape(QFrame::VLine);
        line_7->setFrameShadow(QFrame::Sunken);
        line_8 = new QFrame(DefectWidgetEn);
        line_8->setObjectName(QString::fromUtf8("line_8"));
        line_8->setGeometry(QRect(827, 10, 1, 134));
        line_8->setFrameShape(QFrame::VLine);
        line_8->setFrameShadow(QFrame::Sunken);
        line_9 = new QFrame(DefectWidgetEn);
        line_9->setObjectName(QString::fromUtf8("line_9"));
        line_9->setGeometry(QRect(948, 10, 1, 134));
        line_9->setFrameShape(QFrame::VLine);
        line_9->setFrameShadow(QFrame::Sunken);
        DistanceLabEn = new QLabel(DefectWidgetEn);
        DistanceLabEn->setObjectName(QString::fromUtf8("DistanceLabEn"));
        DistanceLabEn->setGeometry(QRect(10, 5, 65, 40));
        DistanceLabEn->setStyleSheet(QString::fromUtf8(""));
        DistanceLabEn->setText(QString::fromUtf8("Distance:"));
        DistanceLabEn->setWordWrap(false);
        DistanceValEn = new QLineEdit(DefectWidgetEn);
        DistanceValEn->setObjectName(QString::fromUtf8("DistanceValEn"));
        DistanceValEn->setGeometry(QRect(5, 70, 68, 30));
        DistanceValEn->setStyleSheet(QString::fromUtf8(""));
        DistanceValEn->setInputMask(QString::fromUtf8(""));
        DistanceValEn->setText(QString::fromUtf8(""));
        DistanceValEn->setMaxLength(12);
        DistanceValEn->setAlignment(Qt::AlignCenter);
        DistanceValEn->setReadOnly(true);
        RefLabEn = new QLabel(DefectWidgetEn);
        RefLabEn->setObjectName(QString::fromUtf8("RefLabEn"));
        RefLabEn->setGeometry(QRect(87, 5, 70, 20));
        RefLabEn->setStyleSheet(QString::fromUtf8(""));
        RefLabEn->setText(QString::fromUtf8("Video Ref:"));
        RefLabEn->setWordWrap(false);
        RefValueEn = new QTextEdit(DefectWidgetEn);
        RefValueEn->setObjectName(QString::fromUtf8("RefValueEn"));
        RefValueEn->setGeometry(QRect(85, 50, 72, 80));
        RefValueEn->setStyleSheet(QString::fromUtf8(""));
        RefValueEn->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        RefValueEn->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        RefValueEn->setDocumentTitle(QString::fromUtf8(""));
        RefValueEn->setMarkdown(QString::fromUtf8(""));
        RefValueEn->setHtml(QString::fromUtf8("<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'SimSun'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px; font-family:'Microsoft YaHei'; font-size:12px;\"><br /></p></body></html>"));
        RefValueEn->setPlaceholderText(QString::fromUtf8(""));
        CodeLabEn = new QLabel(DefectWidgetEn);
        CodeLabEn->setObjectName(QString::fromUtf8("CodeLabEn"));
        CodeLabEn->setGeometry(QRect(170, 5, 141, 38));
        CodeLabEn->setStyleSheet(QString::fromUtf8(""));
        CodeLabEn->setText(QString::fromUtf8("Code\n"
"Group/Description"));
        CodeLabEn->setAlignment(Qt::AlignCenter);
        CodeLabEn->setWordWrap(false);
        CodeValEn = new QLineEdit(DefectWidgetEn);
        CodeValEn->setObjectName(QString::fromUtf8("CodeValEn"));
        CodeValEn->setGeometry(QRect(170, 50, 141, 28));
        CodeValEn->setStyleSheet(QString::fromUtf8(""));
        CodeValEn->setInputMask(QString::fromUtf8(""));
        CodeValEn->setText(QString::fromUtf8(""));
        CodeValEn->setMaxLength(20);
        CodeValEn->setAlignment(Qt::AlignCenter);
        CodeValEn->setReadOnly(true);
        ModifierLabEn = new QLabel(DefectWidgetEn);
        ModifierLabEn->setObjectName(QString::fromUtf8("ModifierLabEn"));
        ModifierLabEn->setGeometry(QRect(180, 80, 121, 20));
        ModifierLabEn->setStyleSheet(QString::fromUtf8(""));
        ModifierLabEn->setText(QString::fromUtf8("Modifier/Severity"));
        ModifierLabEn->setWordWrap(false);
        ModifierCBoxEn = new QComboBox(DefectWidgetEn);
        ModifierCBoxEn->addItem(QString::fromUtf8("Most significant"));
        ModifierCBoxEn->addItem(QString::fromUtf8("Significant"));
        ModifierCBoxEn->addItem(QString::fromUtf8("Moderate"));
        ModifierCBoxEn->addItem(QString::fromUtf8("Minor to Moderate"));
        ModifierCBoxEn->addItem(QString::fromUtf8("Minor"));
        ModifierCBoxEn->addItem(QString::fromUtf8("None"));
        ModifierCBoxEn->setObjectName(QString::fromUtf8("ModifierCBoxEn"));
        ModifierCBoxEn->setGeometry(QRect(175, 110, 130, 32));
        ModifierCBoxEn->setCurrentText(QString::fromUtf8("Most significant"));
        ContinuousLabEn = new QLabel(DefectWidgetEn);
        ContinuousLabEn->setObjectName(QString::fromUtf8("ContinuousLabEn"));
        ContinuousLabEn->setGeometry(QRect(355, 5, 81, 38));
        ContinuousLabEn->setStyleSheet(QString::fromUtf8(""));
        ContinuousLabEn->setText(QString::fromUtf8("Continuous \n"
"Defect\357\274\232"));
        ContinuousCBoxEn = new QComboBox(DefectWidgetEn);
        ContinuousCBoxEn->addItem(QString::fromUtf8("TRULY"));
        ContinuousCBoxEn->addItem(QString::fromUtf8("REPEATED"));
        ContinuousCBoxEn->setObjectName(QString::fromUtf8("ContinuousCBoxEn"));
        ContinuousCBoxEn->setGeometry(QRect(330, 110, 130, 32));
        ContinuousCBoxEn->setCurrentText(QString::fromUtf8("TRULY"));
        ValueLabEn = new QLabel(DefectWidgetEn);
        ValueLabEn->setObjectName(QString::fromUtf8("ValueLabEn"));
        ValueLabEn->setGeometry(QRect(590, 5, 101, 20));
        ValueLabEn->setStyleSheet(QString::fromUtf8(""));
        ValueLabEn->setText(QString::fromUtf8("Defect Value:"));
        ValueLabEn->setWordWrap(false);
        ValueCBoxEn = new QComboBox(DefectWidgetEn);
        ValueCBoxEn->addItem(QString::fromUtf8("S"));
        ValueCBoxEn->addItem(QString::fromUtf8("M"));
        ValueCBoxEn->addItem(QString::fromUtf8("L"));
        ValueCBoxEn->setObjectName(QString::fromUtf8("ValueCBoxEn"));
        ValueCBoxEn->setGeometry(QRect(485, 110, 100, 32));
        ValueCBoxEn->setCurrentText(QString::fromUtf8("S"));
        JointLabEn = new QLabel(DefectWidgetEn);
        JointLabEn->setObjectName(QString::fromUtf8("JointLabEn"));
        JointLabEn->setGeometry(QRect(783, 5, 36, 20));
        JointLabEn->setStyleSheet(QString::fromUtf8(""));
        JointLabEn->setText(QString::fromUtf8("Joint"));
        JointLabEn->setWordWrap(false);
        JointValEn = new QLineEdit(DefectWidgetEn);
        JointValEn->setObjectName(QString::fromUtf8("JointValEn"));
        JointValEn->setGeometry(QRect(780, 70, 41, 31));
        JointValEn->setStyleSheet(QString::fromUtf8(""));
        JointValEn->setInputMask(QString::fromUtf8(""));
        JointValEn->setText(QString::fromUtf8(""));
        JointValEn->setMaxLength(12);
        JointValEn->setAlignment(Qt::AlignCenter);
        LocationLabEn = new QLabel(DefectWidgetEn);
        LocationLabEn->setObjectName(QString::fromUtf8("LocationLabEn"));
        LocationLabEn->setGeometry(QRect(835, 5, 110, 61));
        LocationLabEn->setStyleSheet(QString::fromUtf8(""));
        LocationLabEn->setText(QString::fromUtf8("Circumferential \n"
"      Location\n"
"      At/from"));
        LocationValEn1 = new QLineEdit(DefectWidgetEn);
        LocationValEn1->setObjectName(QString::fromUtf8("LocationValEn1"));
        LocationValEn1->setGeometry(QRect(840, 70, 100, 24));
        LocationValEn1->setStyleSheet(QString::fromUtf8(""));
        LocationValEn1->setInputMask(QString::fromUtf8(""));
        LocationValEn1->setText(QString::fromUtf8(""));
        LocationValEn1->setMaxLength(20);
        LocationValEn1->setAlignment(Qt::AlignCenter);
        ToLabEn = new QLabel(DefectWidgetEn);
        ToLabEn->setObjectName(QString::fromUtf8("ToLabEn"));
        ToLabEn->setGeometry(QRect(870, 100, 54, 12));
        ToLabEn->setStyleSheet(QString::fromUtf8(""));
        ToLabEn->setText(QString::fromUtf8("To"));
        ToLabEn->setTextInteractionFlags(Qt::LinksAccessibleByMouse);
        LocationValEn2 = new QLineEdit(DefectWidgetEn);
        LocationValEn2->setObjectName(QString::fromUtf8("LocationValEn2"));
        LocationValEn2->setGeometry(QRect(840, 115, 100, 24));
        LocationValEn2->setStyleSheet(QString::fromUtf8(""));
        LocationValEn2->setInputMask(QString::fromUtf8(""));
        LocationValEn2->setText(QString::fromUtf8(""));
        LocationValEn2->setMaxLength(20);
        LocationValEn2->setAlignment(Qt::AlignCenter);
        RemarkLabEn = new QLabel(DefectWidgetEn);
        RemarkLabEn->setObjectName(QString::fromUtf8("RemarkLabEn"));
        RemarkLabEn->setGeometry(QRect(960, 5, 70, 20));
        RemarkLabEn->setStyleSheet(QString::fromUtf8(""));
        RemarkLabEn->setText(QString::fromUtf8("Remarks"));
        RemarkLabEn->setWordWrap(false);
        SizeLabEn = new QLabel(DefectWidgetEn);
        SizeLabEn->setObjectName(QString::fromUtf8("SizeLabEn"));
        SizeLabEn->setGeometry(QRect(515, 40, 51, 20));
        SizeLabEn->setStyleSheet(QString::fromUtf8(""));
        SizeLabEn->setText(QString::fromUtf8("S/M/L"));
        SizeLabEn->setWordWrap(false);
        InchesLabEn = new QLabel(DefectWidgetEn);
        InchesLabEn->setObjectName(QString::fromUtf8("InchesLabEn"));
        InchesLabEn->setGeometry(QRect(620, 40, 51, 20));
        InchesLabEn->setStyleSheet(QString::fromUtf8(""));
        InchesLabEn->setText(QString::fromUtf8("Inches"));
        InchesLabEn->setWordWrap(false);
        PercentLabEn = new QLabel(DefectWidgetEn);
        PercentLabEn->setObjectName(QString::fromUtf8("PercentLabEn"));
        PercentLabEn->setGeometry(QRect(740, 40, 21, 20));
        PercentLabEn->setStyleSheet(QString::fromUtf8(""));
        PercentLabEn->setText(QString::fromUtf8("%"));
        PercentLabEn->setWordWrap(false);
        FirstLabEn = new QLabel(DefectWidgetEn);
        FirstLabEn->setObjectName(QString::fromUtf8("FirstLabEn"));
        FirstLabEn->setGeometry(QRect(590, 70, 31, 20));
        FirstLabEn->setStyleSheet(QString::fromUtf8(""));
        FirstLabEn->setText(QString::fromUtf8("1st"));
        FirstLabEn->setWordWrap(false);
        SecondLabEn = new QLabel(DefectWidgetEn);
        SecondLabEn->setObjectName(QString::fromUtf8("SecondLabEn"));
        SecondLabEn->setGeometry(QRect(660, 70, 31, 20));
        SecondLabEn->setStyleSheet(QString::fromUtf8(""));
        SecondLabEn->setText(QString::fromUtf8("2nd"));
        SecondLabEn->setWordWrap(false);
        FirstValEn = new QLineEdit(DefectWidgetEn);
        FirstValEn->setObjectName(QString::fromUtf8("FirstValEn"));
        FirstValEn->setGeometry(QRect(590, 110, 50, 30));
        FirstValEn->setStyleSheet(QString::fromUtf8(""));
        FirstValEn->setInputMask(QString::fromUtf8(""));
        FirstValEn->setText(QString::fromUtf8(""));
        FirstValEn->setMaxLength(12);
        FirstValEn->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        SecondValEn = new QLineEdit(DefectWidgetEn);
        SecondValEn->setObjectName(QString::fromUtf8("SecondValEn"));
        SecondValEn->setGeometry(QRect(660, 110, 50, 30));
        SecondValEn->setStyleSheet(QString::fromUtf8(""));
        SecondValEn->setInputMask(QString::fromUtf8(""));
        SecondValEn->setText(QString::fromUtf8(""));
        SecondValEn->setMaxLength(12);
        SecondValEn->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        PercentValEn = new QLineEdit(DefectWidgetEn);
        PercentValEn->setObjectName(QString::fromUtf8("PercentValEn"));
        PercentValEn->setGeometry(QRect(720, 110, 41, 30));
        PercentValEn->setStyleSheet(QString::fromUtf8(""));
        PercentValEn->setInputMask(QString::fromUtf8(""));
        PercentValEn->setText(QString::fromUtf8(""));
        PercentValEn->setMaxLength(3);
        PercentValEn->setAlignment(Qt::AlignCenter);
        RemarksValEn = new QTextEdit(DefectWidgetEn);
        RemarksValEn->setObjectName(QString::fromUtf8("RemarksValEn"));
        RemarksValEn->setGeometry(QRect(970, 30, 221, 111));
        RemarksValEn->setStyleSheet(QString::fromUtf8(""));
        RemarksValEn->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        RemarksValEn->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        RemarksValEn->setDocumentTitle(QString::fromUtf8(""));
        RemarksValEn->setMarkdown(QString::fromUtf8(""));
        RemarksValEn->setHtml(QString::fromUtf8("<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'SimSun'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px; font-family:'Microsoft YaHei'; font-size:12px;\"><br /></p></body></html>"));
        RemarksValEn->setPlaceholderText(QString::fromUtf8(""));

        retranslateUi(PhotoFormEn);

        QMetaObject::connectSlotsByName(PhotoFormEn);
    } // setupUi

    void retranslateUi(QWidget *PhotoFormEn)
    {



        (void)PhotoFormEn;
    } // retranslateUi

};

namespace Ui {
    class PhotoFormEn: public Ui_PhotoFormEn {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PHOTOFORMEN_H
