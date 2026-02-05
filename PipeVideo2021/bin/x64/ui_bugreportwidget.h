/********************************************************************************
** Form generated from reading UI file 'bugreportwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BUGREPORTWIDGET_H
#define UI_BUGREPORTWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_BugReportWidget
{
public:
    QLabel *TitleLab;
    QLabel *DialogNameLab;
    QPushButton *CloseBtn;
    QLabel *BottomLab;
    QPushButton *SaveBtn;
    QPushButton *CancelBtn;
    QWidget *BodyWidget;
    QWidget *InfoWidget;
    QLabel *ImageLab;
    QLabel *label_8;
    QLabel *NameLab;
    QLabel *label;
    QLabel *PathLab;
    QLabel *label_2;
    QLabel *LengthLab;
    QLabel *label_7;
    QLabel *RadiusLab;
    QLabel *label_5;
    QLabel *MaterialLab;
    QLabel *label_6;
    QLabel *PipeSlicerLab;
    QLabel *label_9;
    QLabel *PosLab;
    QLabel *label_10;
    QLabel *label_11;
    QLabel *label_12;
    QLabel *TopNumLab;
    QLabel *BomNumLab;
    QLabel *DirectionLab;
    QListWidget *listWidget;
    QWidget *TableHead;
    QCheckBox *AllCheck;
    QFrame *line;

    void setupUi(QWidget *BugReportWidget)
    {
        if (BugReportWidget->objectName().isEmpty())
            BugReportWidget->setObjectName(QString::fromUtf8("BugReportWidget"));
        BugReportWidget->resize(1630, 941);
        BugReportWidget->setStyleSheet(QString::fromUtf8(""));
        TitleLab = new QLabel(BugReportWidget);
        TitleLab->setObjectName(QString::fromUtf8("TitleLab"));
        TitleLab->setGeometry(QRect(0, 0, 1630, 64));
        DialogNameLab = new QLabel(BugReportWidget);
        DialogNameLab->setObjectName(QString::fromUtf8("DialogNameLab"));
        DialogNameLab->setGeometry(QRect(33, 18, 200, 30));
        CloseBtn = new QPushButton(BugReportWidget);
        CloseBtn->setObjectName(QString::fromUtf8("CloseBtn"));
        CloseBtn->setGeometry(QRect(1580, 20, 30, 30));
        BottomLab = new QLabel(BugReportWidget);
        BottomLab->setObjectName(QString::fromUtf8("BottomLab"));
        BottomLab->setGeometry(QRect(0, 877, 1630, 64));
        SaveBtn = new QPushButton(BugReportWidget);
        SaveBtn->setObjectName(QString::fromUtf8("SaveBtn"));
        SaveBtn->setGeometry(QRect(830, 890, 110, 32));
        SaveBtn->setStyleSheet(QString::fromUtf8(""));
        CancelBtn = new QPushButton(BugReportWidget);
        CancelBtn->setObjectName(QString::fromUtf8("CancelBtn"));
        CancelBtn->setGeometry(QRect(640, 890, 110, 32));
        CancelBtn->setStyleSheet(QString::fromUtf8(""));
        BodyWidget = new QWidget(BugReportWidget);
        BodyWidget->setObjectName(QString::fromUtf8("BodyWidget"));
        BodyWidget->setGeometry(QRect(0, 64, 1630, 813));
        InfoWidget = new QWidget(BodyWidget);
        InfoWidget->setObjectName(QString::fromUtf8("InfoWidget"));
        InfoWidget->setGeometry(QRect(28, 14, 1575, 297));
        ImageLab = new QLabel(InfoWidget);
        ImageLab->setObjectName(QString::fromUtf8("ImageLab"));
        ImageLab->setGeometry(QRect(177, 30, 400, 225));
        label_8 = new QLabel(InfoWidget);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        label_8->setGeometry(QRect(747, 20, 170, 30));
        NameLab = new QLabel(InfoWidget);
        NameLab->setObjectName(QString::fromUtf8("NameLab"));
        NameLab->setGeometry(QRect(920, 20, 571, 30));
        label = new QLabel(InfoWidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(747, 60, 170, 30));
        PathLab = new QLabel(InfoWidget);
        PathLab->setObjectName(QString::fromUtf8("PathLab"));
        PathLab->setGeometry(QRect(920, 60, 600, 30));
        label_2 = new QLabel(InfoWidget);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(747, 100, 170, 30));
        LengthLab = new QLabel(InfoWidget);
        LengthLab->setObjectName(QString::fromUtf8("LengthLab"));
        LengthLab->setGeometry(QRect(920, 100, 200, 30));
        label_7 = new QLabel(InfoWidget);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setGeometry(QRect(747, 140, 170, 30));
        RadiusLab = new QLabel(InfoWidget);
        RadiusLab->setObjectName(QString::fromUtf8("RadiusLab"));
        RadiusLab->setGeometry(QRect(920, 140, 200, 30));
        label_5 = new QLabel(InfoWidget);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(747, 180, 170, 30));
        MaterialLab = new QLabel(InfoWidget);
        MaterialLab->setObjectName(QString::fromUtf8("MaterialLab"));
        MaterialLab->setGeometry(QRect(920, 180, 200, 30));
        label_6 = new QLabel(InfoWidget);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setGeometry(QRect(747, 220, 170, 30));
        PipeSlicerLab = new QLabel(InfoWidget);
        PipeSlicerLab->setObjectName(QString::fromUtf8("PipeSlicerLab"));
        PipeSlicerLab->setGeometry(QRect(920, 220, 200, 30));
        label_9 = new QLabel(InfoWidget);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        label_9->setGeometry(QRect(747, 260, 170, 30));
        PosLab = new QLabel(InfoWidget);
        PosLab->setObjectName(QString::fromUtf8("PosLab"));
        PosLab->setGeometry(QRect(920, 260, 200, 30));
        label_10 = new QLabel(InfoWidget);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        label_10->setGeometry(QRect(1141, 90, 170, 30));
        label_11 = new QLabel(InfoWidget);
        label_11->setObjectName(QString::fromUtf8("label_11"));
        label_11->setGeometry(QRect(1141, 150, 170, 30));
        label_12 = new QLabel(InfoWidget);
        label_12->setObjectName(QString::fromUtf8("label_12"));
        label_12->setGeometry(QRect(1141, 210, 170, 30));
        TopNumLab = new QLabel(InfoWidget);
        TopNumLab->setObjectName(QString::fromUtf8("TopNumLab"));
        TopNumLab->setGeometry(QRect(1311, 90, 101, 30));
        BomNumLab = new QLabel(InfoWidget);
        BomNumLab->setObjectName(QString::fromUtf8("BomNumLab"));
        BomNumLab->setGeometry(QRect(1311, 150, 101, 30));
        DirectionLab = new QLabel(InfoWidget);
        DirectionLab->setObjectName(QString::fromUtf8("DirectionLab"));
        DirectionLab->setGeometry(QRect(1311, 210, 101, 30));
        listWidget = new QListWidget(BodyWidget);
        listWidget->setObjectName(QString::fromUtf8("listWidget"));
        listWidget->setGeometry(QRect(28, 350, 1575, 450));
        TableHead = new QWidget(BodyWidget);
        TableHead->setObjectName(QString::fromUtf8("TableHead"));
        TableHead->setGeometry(QRect(28, 310, 1575, 41));
        AllCheck = new QCheckBox(TableHead);
        AllCheck->setObjectName(QString::fromUtf8("AllCheck"));
        AllCheck->setGeometry(QRect(77, 10, 20, 20));
        AllCheck->setMinimumSize(QSize(15, 15));
        AllCheck->setFocusPolicy(Qt::NoFocus);
        AllCheck->setStyleSheet(QString::fromUtf8(""));
        AllCheck->setText(QString::fromUtf8(""));
        line = new QFrame(TableHead);
        line->setObjectName(QString::fromUtf8("line"));
        line->setGeometry(QRect(0, -7, 1575, 16));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);

        retranslateUi(BugReportWidget);

        QMetaObject::connectSlotsByName(BugReportWidget);
    } // setupUi

    void retranslateUi(QWidget *BugReportWidget)
    {
        BugReportWidget->setWindowTitle(QCoreApplication::translate("BugReportWidget", "Form", nullptr));
        TitleLab->setText(QString());
        DialogNameLab->setText(QCoreApplication::translate("BugReportWidget", "\347\224\237\346\210\220\347\256\200\346\230\223\346\212\245\345\221\212", nullptr));
        CloseBtn->setText(QString());
        BottomLab->setText(QString());
        SaveBtn->setText(QCoreApplication::translate("BugReportWidget", "\347\241\256\345\256\232", nullptr));
        CancelBtn->setText(QCoreApplication::translate("BugReportWidget", "\345\217\226\346\266\210", nullptr));
        ImageLab->setText(QString());
        label_8->setText(QCoreApplication::translate("BugReportWidget", "\350\247\206\351\242\221\345\220\215\347\247\260\357\274\232", nullptr));
        NameLab->setText(QString());
        label->setText(QCoreApplication::translate("BugReportWidget", "\346\226\207\344\273\266\344\275\215\347\275\256\357\274\232", nullptr));
        PathLab->setText(QString());
        label_2->setText(QCoreApplication::translate("BugReportWidget", "\346\243\200\346\265\213\351\225\277\345\272\246\357\274\232", nullptr));
        LengthLab->setText(QString());
        label_7->setText(QCoreApplication::translate("BugReportWidget", "\347\256\241\351\201\223\347\233\264\345\276\204\357\274\232", nullptr));
        RadiusLab->setText(QString());
        label_5->setText(QCoreApplication::translate("BugReportWidget", "\347\256\241\351\201\223\346\235\220\346\226\231\357\274\232", nullptr));
        MaterialLab->setText(QString());
        label_6->setText(QCoreApplication::translate("BugReportWidget", "\347\256\241\346\256\265\357\274\232", nullptr));
        PipeSlicerLab->setText(QString());
        label_9->setText(QCoreApplication::translate("BugReportWidget", "\346\243\200\346\265\213\345\234\260\347\202\271\357\274\232", nullptr));
        PosLab->setText(QString());
        label_10->setText(QCoreApplication::translate("BugReportWidget", "\344\270\212\346\270\270\344\272\225\345\217\267\357\274\232", nullptr));
        label_11->setText(QCoreApplication::translate("BugReportWidget", "\344\270\213\346\270\270\344\272\225\345\217\267\357\274\232", nullptr));
        label_12->setText(QCoreApplication::translate("BugReportWidget", "\346\243\200\346\265\213\346\226\271\345\220\221\357\274\232", nullptr));
        TopNumLab->setText(QString());
        BomNumLab->setText(QString());
        DirectionLab->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class BugReportWidget: public Ui_BugReportWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BUGREPORTWIDGET_H
