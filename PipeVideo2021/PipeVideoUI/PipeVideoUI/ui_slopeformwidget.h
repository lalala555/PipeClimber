/********************************************************************************
** Form generated from reading UI file 'slopeformwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SLOPEFORMWIDGET_H
#define UI_SLOPEFORMWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>
#include "qchartview.h"

QT_BEGIN_NAMESPACE

class Ui_SlopeFormWidget
{
public:
    QHBoxLayout *horizontalLayout;
    QWidget *widget_2;
    QLineEdit *lineEdit_10;
    QLineEdit *lineEdit_4;
    QLineEdit *lineEdit;
    QLineEdit *lineEdit_9;
    QLineEdit *lineEdit_7;
    QLineEdit *lineEdit_19;
    QChartView *SlopeWidget;
    QLineEdit *lineEdit_11;
    QLineEdit *lineEdit_5;
    QLineEdit *lineEdit_8;
    QLineEdit *lineEdit_18;
    QLineEdit *lineEdit_2;
    QLineEdit *lineEdit_20;
    QLineEdit *lineEdit_14;
    QLineEdit *lineEdit_12;
    QLineEdit *lineEdit_3;
    QLineEdit *lineEdit_17;
    QLabel *label;
    QTableWidget *tableWidget1;
    QLineEdit *lineEdit_21;
    QLineEdit *lineEdit_22;
    QLineEdit *lineEdit_23;
    QLineEdit *lineEdit_24;
    QLineEdit *lineEdit_25;
    QLineEdit *lineEdit_13;
    QLineEdit *lineEdit_15;
    QLineEdit *lineEdit_16;
    QLineEdit *lineEdit_26;
    QLineEdit *lineEdit_27;
    QTableWidget *tableWidget2;
    QTableWidget *tableWidget3;
    QPushButton *SaveBtn;
    QPushButton *AdjustBtn;
    QPushButton *CancelBtn;

    void setupUi(QWidget *SlopeFormWidget)
    {
        if (SlopeFormWidget->objectName().isEmpty())
            SlopeFormWidget->setObjectName(QString::fromUtf8("SlopeFormWidget"));
        SlopeFormWidget->resize(1000, 1300);
        SlopeFormWidget->setStyleSheet(QString::fromUtf8("#widget_2{\n"
"border: 1px solid black;\n"
"}\n"
"#tableWidget1,#tableWidget2,#tableWidget3{\n"
"border:none;\n"
"}\n"
"#AdjustBtn{\n"
"        border-image: url(:/ImageResources/media/beautify1.png);\n"
"}\n"
"#AdjustBtn:pressed{\n"
"        border-image: url(:/ImageResources/media/beautify2.png);\n"
"}\n"
"#CancelBtn{\n"
"        border-image: url(:/ImageResources/media/return1.png);\n"
"}\n"
"#CancelBtn:pressed{\n"
"        border-image: url(:/ImageResources/media/return2.png);\n"
"}\n"
"#SaveBtn{\n"
"        border-image: url(:/ImageResources/media/save1.png);\n"
"}\n"
"#SaveBtn:pressed{\n"
"        border-image: url(:/ImageResources/media/save2.png);\n"
"}"));
        horizontalLayout = new QHBoxLayout(SlopeFormWidget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        widget_2 = new QWidget(SlopeFormWidget);
        widget_2->setObjectName(QString::fromUtf8("widget_2"));
        lineEdit_10 = new QLineEdit(widget_2);
        lineEdit_10->setObjectName(QString::fromUtf8("lineEdit_10"));
        lineEdit_10->setGeometry(QRect(170, 170, 161, 31));
        lineEdit_10->setReadOnly(true);
        lineEdit_4 = new QLineEdit(widget_2);
        lineEdit_4->setObjectName(QString::fromUtf8("lineEdit_4"));
        lineEdit_4->setGeometry(QRect(10, 170, 161, 31));
        lineEdit_4->setReadOnly(true);
        lineEdit = new QLineEdit(widget_2);
        lineEdit->setObjectName(QString::fromUtf8("lineEdit"));
        lineEdit->setGeometry(QRect(10, 80, 161, 31));
        lineEdit->setReadOnly(true);
        lineEdit_9 = new QLineEdit(widget_2);
        lineEdit_9->setObjectName(QString::fromUtf8("lineEdit_9"));
        lineEdit_9->setGeometry(QRect(170, 140, 161, 31));
        lineEdit_9->setReadOnly(true);
        lineEdit_7 = new QLineEdit(widget_2);
        lineEdit_7->setObjectName(QString::fromUtf8("lineEdit_7"));
        lineEdit_7->setGeometry(QRect(170, 80, 491, 31));
        lineEdit_7->setReadOnly(true);
        lineEdit_19 = new QLineEdit(widget_2);
        lineEdit_19->setObjectName(QString::fromUtf8("lineEdit_19"));
        lineEdit_19->setGeometry(QRect(830, 200, 141, 31));
        lineEdit_19->setReadOnly(true);
        SlopeWidget = new QChartView(widget_2);
        SlopeWidget->setObjectName(QString::fromUtf8("SlopeWidget"));
        SlopeWidget->setGeometry(QRect(10, 231, 961, 461));
        QFont font;
        font.setPointSize(11);
        SlopeWidget->setFont(font);
        lineEdit_11 = new QLineEdit(widget_2);
        lineEdit_11->setObjectName(QString::fromUtf8("lineEdit_11"));
        lineEdit_11->setGeometry(QRect(170, 200, 161, 31));
        lineEdit_5 = new QLineEdit(widget_2);
        lineEdit_5->setObjectName(QString::fromUtf8("lineEdit_5"));
        lineEdit_5->setGeometry(QRect(10, 200, 161, 31));
        lineEdit_8 = new QLineEdit(widget_2);
        lineEdit_8->setObjectName(QString::fromUtf8("lineEdit_8"));
        lineEdit_8->setGeometry(QRect(170, 110, 491, 31));
        lineEdit_8->setReadOnly(true);
        lineEdit_18 = new QLineEdit(widget_2);
        lineEdit_18->setObjectName(QString::fromUtf8("lineEdit_18"));
        lineEdit_18->setGeometry(QRect(830, 170, 141, 31));
        lineEdit_18->setReadOnly(true);
        lineEdit_2 = new QLineEdit(widget_2);
        lineEdit_2->setObjectName(QString::fromUtf8("lineEdit_2"));
        lineEdit_2->setGeometry(QRect(10, 110, 161, 31));
        lineEdit_2->setReadOnly(true);
        lineEdit_20 = new QLineEdit(widget_2);
        lineEdit_20->setObjectName(QString::fromUtf8("lineEdit_20"));
        lineEdit_20->setGeometry(QRect(830, 80, 141, 31));
        lineEdit_20->setReadOnly(true);
        lineEdit_14 = new QLineEdit(widget_2);
        lineEdit_14->setObjectName(QString::fromUtf8("lineEdit_14"));
        lineEdit_14->setGeometry(QRect(490, 200, 171, 31));
        lineEdit_12 = new QLineEdit(widget_2);
        lineEdit_12->setObjectName(QString::fromUtf8("lineEdit_12"));
        lineEdit_12->setGeometry(QRect(830, 110, 141, 31));
        lineEdit_12->setReadOnly(true);
        lineEdit_3 = new QLineEdit(widget_2);
        lineEdit_3->setObjectName(QString::fromUtf8("lineEdit_3"));
        lineEdit_3->setGeometry(QRect(10, 140, 161, 31));
        lineEdit_3->setReadOnly(true);
        lineEdit_17 = new QLineEdit(widget_2);
        lineEdit_17->setObjectName(QString::fromUtf8("lineEdit_17"));
        lineEdit_17->setGeometry(QRect(830, 140, 141, 31));
        lineEdit_17->setReadOnly(true);
        label = new QLabel(widget_2);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(110, 20, 721, 51));
        QFont font1;
        font1.setPointSize(22);
        label->setFont(font1);
        label->setAlignment(Qt::AlignCenter);
        tableWidget1 = new QTableWidget(widget_2);
        tableWidget1->setObjectName(QString::fromUtf8("tableWidget1"));
        tableWidget1->setGeometry(QRect(10, 690, 323, 571));
        lineEdit_21 = new QLineEdit(widget_2);
        lineEdit_21->setObjectName(QString::fromUtf8("lineEdit_21"));
        lineEdit_21->setGeometry(QRect(660, 140, 171, 31));
        lineEdit_21->setReadOnly(true);
        lineEdit_22 = new QLineEdit(widget_2);
        lineEdit_22->setObjectName(QString::fromUtf8("lineEdit_22"));
        lineEdit_22->setGeometry(QRect(660, 170, 171, 31));
        lineEdit_22->setReadOnly(true);
        lineEdit_23 = new QLineEdit(widget_2);
        lineEdit_23->setObjectName(QString::fromUtf8("lineEdit_23"));
        lineEdit_23->setGeometry(QRect(660, 200, 171, 31));
        lineEdit_23->setReadOnly(true);
        lineEdit_24 = new QLineEdit(widget_2);
        lineEdit_24->setObjectName(QString::fromUtf8("lineEdit_24"));
        lineEdit_24->setGeometry(QRect(660, 110, 171, 31));
        lineEdit_24->setReadOnly(true);
        lineEdit_25 = new QLineEdit(widget_2);
        lineEdit_25->setObjectName(QString::fromUtf8("lineEdit_25"));
        lineEdit_25->setGeometry(QRect(660, 80, 171, 31));
        lineEdit_25->setReadOnly(true);
        lineEdit_13 = new QLineEdit(widget_2);
        lineEdit_13->setObjectName(QString::fromUtf8("lineEdit_13"));
        lineEdit_13->setGeometry(QRect(330, 140, 161, 31));
        lineEdit_15 = new QLineEdit(widget_2);
        lineEdit_15->setObjectName(QString::fromUtf8("lineEdit_15"));
        lineEdit_15->setGeometry(QRect(490, 140, 171, 31));
        lineEdit_15->setReadOnly(true);
        lineEdit_16 = new QLineEdit(widget_2);
        lineEdit_16->setObjectName(QString::fromUtf8("lineEdit_16"));
        lineEdit_16->setGeometry(QRect(490, 170, 171, 31));
        lineEdit_16->setReadOnly(true);
        lineEdit_26 = new QLineEdit(widget_2);
        lineEdit_26->setObjectName(QString::fromUtf8("lineEdit_26"));
        lineEdit_26->setGeometry(QRect(330, 170, 161, 31));
        lineEdit_26->setReadOnly(true);
        lineEdit_27 = new QLineEdit(widget_2);
        lineEdit_27->setObjectName(QString::fromUtf8("lineEdit_27"));
        lineEdit_27->setGeometry(QRect(330, 200, 161, 31));
        tableWidget2 = new QTableWidget(widget_2);
        tableWidget2->setObjectName(QString::fromUtf8("tableWidget2"));
        tableWidget2->setGeometry(QRect(333, 690, 323, 571));
        tableWidget3 = new QTableWidget(widget_2);
        tableWidget3->setObjectName(QString::fromUtf8("tableWidget3"));
        tableWidget3->setGeometry(QRect(656, 690, 313, 571));
        SaveBtn = new QPushButton(widget_2);
        SaveBtn->setObjectName(QString::fromUtf8("SaveBtn"));
        SaveBtn->setGeometry(QRect(930, 20, 40, 40));
        SaveBtn->setFocusPolicy(Qt::NoFocus);
        SaveBtn->setCheckable(false);
        AdjustBtn = new QPushButton(widget_2);
        AdjustBtn->setObjectName(QString::fromUtf8("AdjustBtn"));
        AdjustBtn->setGeometry(QRect(870, 20, 40, 40));
        AdjustBtn->setFocusPolicy(Qt::NoFocus);
        CancelBtn = new QPushButton(widget_2);
        CancelBtn->setObjectName(QString::fromUtf8("CancelBtn"));
        CancelBtn->setGeometry(QRect(10, 25, 18, 28));
        CancelBtn->setFocusPolicy(Qt::NoFocus);

        horizontalLayout->addWidget(widget_2);


        retranslateUi(SlopeFormWidget);

        QMetaObject::connectSlotsByName(SlopeFormWidget);
    } // setupUi

    void retranslateUi(QWidget *SlopeFormWidget)
    {
        SlopeFormWidget->setWindowTitle(QCoreApplication::translate("SlopeFormWidget", "Form", nullptr));
        lineEdit_10->setText(QCoreApplication::translate("SlopeFormWidget", "\345\235\241\345\272\246\350\256\276\350\256\241\345\200\274(%)", nullptr));
        lineEdit_4->setText(QCoreApplication::translate("SlopeFormWidget", "\351\231\220\345\256\232\351\253\230\345\272\246(mm)", nullptr));
        lineEdit->setText(QCoreApplication::translate("SlopeFormWidget", "\346\243\200\346\265\213\345\215\225\344\275\215", nullptr));
        lineEdit_9->setText(QString());
        lineEdit_7->setText(QString());
        lineEdit_11->setText(QString());
        lineEdit_5->setText(QString());
        lineEdit_8->setText(QString());
        lineEdit_18->setText(QString());
        lineEdit_2->setText(QCoreApplication::translate("SlopeFormWidget", "\346\243\200\346\265\213\345\234\260\347\202\271", nullptr));
        lineEdit_14->setText(QString());
        lineEdit_12->setText(QString());
        lineEdit_3->setText(QCoreApplication::translate("SlopeFormWidget", "\344\272\225\345\217\267", nullptr));
        lineEdit_17->setText(QString());
        label->setText(QCoreApplication::translate("SlopeFormWidget", "\345\235\241\345\272\246\346\243\200\346\265\213\350\241\250", nullptr));
        lineEdit_21->setText(QCoreApplication::translate("SlopeFormWidget", "\347\256\241\346\235\220", nullptr));
        lineEdit_22->setText(QCoreApplication::translate("SlopeFormWidget", "\346\265\213\351\207\217\351\225\277\345\272\246", nullptr));
        lineEdit_23->setText(QString());
        lineEdit_24->setText(QCoreApplication::translate("SlopeFormWidget", "\347\256\241\345\276\204(mm)", nullptr));
        lineEdit_25->setText(QCoreApplication::translate("SlopeFormWidget", "\346\243\200\346\265\213\346\227\245\346\234\237", nullptr));
        lineEdit_13->setText(QCoreApplication::translate("SlopeFormWidget", "\346\243\200\346\265\213\346\226\271\345\220\221", nullptr));
        lineEdit_15->setText(QString());
        lineEdit_16->setText(QCoreApplication::translate("SlopeFormWidget", "\346\265\213\351\207\217\345\271\263\345\235\207\345\200\274", nullptr));
        lineEdit_26->setText(QCoreApplication::translate("SlopeFormWidget", "\347\256\241\351\201\223\345\235\241\345\272\246(%)", nullptr));
        lineEdit_27->setText(QString());
        SaveBtn->setText(QString());
        AdjustBtn->setText(QString());
        CancelBtn->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class SlopeFormWidget: public Ui_SlopeFormWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SLOPEFORMWIDGET_H
