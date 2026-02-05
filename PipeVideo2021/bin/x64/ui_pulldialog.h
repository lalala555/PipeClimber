/********************************************************************************
** Form generated from reading UI file 'pulldialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PULLDIALOG_H
#define UI_PULLDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_PullDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label_15;
    QWidget *widget;
    QCheckBox *checkBox;
    QLabel *label;
    QLineEdit *lineEdit;
    QPushButton *pushButton;
    QPushButton *pushButton_2;
    QWidget *widget_2;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;
    QLabel *label_5;
    QLabel *label_6;
    QLabel *label_7;
    QLabel *label_8;
    QLabel *label_9;
    QLabel *label_10;
    QLabel *label_11;
    QLineEdit *lineEdit_2;
    QLineEdit *lineEdit_3;
    QLineEdit *lineEdit_4;
    QLineEdit *lineEdit_5;
    QLineEdit *lineEdit_6;
    QLineEdit *lineEdit_7;
    QLineEdit *lineEdit_8;
    QLineEdit *lineEdit_9;
    QLineEdit *lineEdit_10;
    QPushButton *pushButton_3;
    QPushButton *pushButton_4;
    QLineEdit *lineEdit_11;
    QLabel *label_12;
    QLabel *label_13;
    QComboBox *comboBox;
    QComboBox *comboBox_2;
    QLabel *label_14;

    void setupUi(QWidget *PullDialog)
    {
        if (PullDialog->objectName().isEmpty())
            PullDialog->setObjectName(QString::fromUtf8("PullDialog"));
        PullDialog->resize(374, 455);
        PullDialog->setStyleSheet(QString::fromUtf8("QLabel{\n"
"font-size: 11px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"line-height: 72px;\n"
"}\n"
"QComboBox{\n"
"font-size: 10px;\n"
"font-family: Microsoft YaHei;\n"
"font-weight: 400;\n"
"}\n"
"QComboBox::drop-down{\n"
"        background: #EDF1F5;\n"
"        width:20px;\n"
"        border-top-right-radius:8px;\n"
"        border-bottom-right-radius:8px;\n"
"}\n"
"QComboBox::down-arrow {\n"
"       border-image: url(:/ImageResources/setting/edit-lefticon-down-1.png);\n"
"        width: 15px;\n"
"        height: 15px;\n"
"}\n"
""));
        verticalLayout = new QVBoxLayout(PullDialog);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        label_15 = new QLabel(PullDialog);
        label_15->setObjectName(QString::fromUtf8("label_15"));
        label_15->setMaximumSize(QSize(16777215, 20));
        label_15->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(label_15);

        widget = new QWidget(PullDialog);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setMaximumSize(QSize(16777215, 80));
        checkBox = new QCheckBox(widget);
        checkBox->setObjectName(QString::fromUtf8("checkBox"));
        checkBox->setGeometry(QRect(10, 10, 251, 31));
        label = new QLabel(widget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(10, 45, 181, 21));
        lineEdit = new QLineEdit(widget);
        lineEdit->setObjectName(QString::fromUtf8("lineEdit"));
        lineEdit->setGeometry(QRect(160, 45, 45, 20));
        pushButton = new QPushButton(widget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(260, 10, 75, 23));
        pushButton_2 = new QPushButton(widget);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));
        pushButton_2->setGeometry(QRect(260, 45, 75, 23));

        verticalLayout->addWidget(widget);

        widget_2 = new QWidget(PullDialog);
        widget_2->setObjectName(QString::fromUtf8("widget_2"));
        label_2 = new QLabel(widget_2);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(10, 0, 391, 31));
        label_3 = new QLabel(widget_2);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(20, 40, 71, 21));
        label_4 = new QLabel(widget_2);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(20, 70, 71, 21));
        label_5 = new QLabel(widget_2);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(20, 100, 71, 21));
        label_6 = new QLabel(widget_2);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setGeometry(QRect(20, 160, 71, 21));
        label_7 = new QLabel(widget_2);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setGeometry(QRect(20, 130, 71, 21));
        label_8 = new QLabel(widget_2);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        label_8->setGeometry(QRect(20, 190, 71, 21));
        label_9 = new QLabel(widget_2);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        label_9->setGeometry(QRect(20, 220, 71, 21));
        label_10 = new QLabel(widget_2);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        label_10->setGeometry(QRect(20, 250, 71, 21));
        label_11 = new QLabel(widget_2);
        label_11->setObjectName(QString::fromUtf8("label_11"));
        label_11->setGeometry(QRect(20, 280, 71, 21));
        lineEdit_2 = new QLineEdit(widget_2);
        lineEdit_2->setObjectName(QString::fromUtf8("lineEdit_2"));
        lineEdit_2->setGeometry(QRect(90, 40, 70, 21));
        lineEdit_3 = new QLineEdit(widget_2);
        lineEdit_3->setObjectName(QString::fromUtf8("lineEdit_3"));
        lineEdit_3->setGeometry(QRect(90, 130, 70, 21));
        lineEdit_4 = new QLineEdit(widget_2);
        lineEdit_4->setObjectName(QString::fromUtf8("lineEdit_4"));
        lineEdit_4->setGeometry(QRect(90, 160, 70, 21));
        lineEdit_5 = new QLineEdit(widget_2);
        lineEdit_5->setObjectName(QString::fromUtf8("lineEdit_5"));
        lineEdit_5->setGeometry(QRect(90, 100, 70, 21));
        lineEdit_6 = new QLineEdit(widget_2);
        lineEdit_6->setObjectName(QString::fromUtf8("lineEdit_6"));
        lineEdit_6->setGeometry(QRect(90, 190, 70, 21));
        lineEdit_7 = new QLineEdit(widget_2);
        lineEdit_7->setObjectName(QString::fromUtf8("lineEdit_7"));
        lineEdit_7->setGeometry(QRect(90, 250, 70, 21));
        lineEdit_8 = new QLineEdit(widget_2);
        lineEdit_8->setObjectName(QString::fromUtf8("lineEdit_8"));
        lineEdit_8->setGeometry(QRect(90, 220, 70, 21));
        lineEdit_9 = new QLineEdit(widget_2);
        lineEdit_9->setObjectName(QString::fromUtf8("lineEdit_9"));
        lineEdit_9->setGeometry(QRect(90, 70, 70, 21));
        lineEdit_10 = new QLineEdit(widget_2);
        lineEdit_10->setObjectName(QString::fromUtf8("lineEdit_10"));
        lineEdit_10->setGeometry(QRect(90, 280, 70, 21));
        pushButton_3 = new QPushButton(widget_2);
        pushButton_3->setObjectName(QString::fromUtf8("pushButton_3"));
        pushButton_3->setGeometry(QRect(210, 210, 75, 23));
        pushButton_4 = new QPushButton(widget_2);
        pushButton_4->setObjectName(QString::fromUtf8("pushButton_4"));
        pushButton_4->setGeometry(QRect(210, 250, 75, 23));
        lineEdit_11 = new QLineEdit(widget_2);
        lineEdit_11->setObjectName(QString::fromUtf8("lineEdit_11"));
        lineEdit_11->setGeometry(QRect(243, 140, 91, 20));
        label_12 = new QLabel(widget_2);
        label_12->setObjectName(QString::fromUtf8("label_12"));
        label_12->setGeometry(QRect(180, 40, 61, 21));
        label_13 = new QLabel(widget_2);
        label_13->setObjectName(QString::fromUtf8("label_13"));
        label_13->setGeometry(QRect(180, 90, 61, 21));
        comboBox = new QComboBox(widget_2);
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->setObjectName(QString::fromUtf8("comboBox"));
        comboBox->setGeometry(QRect(243, 40, 91, 22));
        comboBox_2 = new QComboBox(widget_2);
        comboBox_2->addItem(QString());
        comboBox_2->addItem(QString());
        comboBox_2->addItem(QString());
        comboBox_2->addItem(QString());
        comboBox_2->setObjectName(QString::fromUtf8("comboBox_2"));
        comboBox_2->setGeometry(QRect(243, 90, 91, 22));
        label_14 = new QLabel(widget_2);
        label_14->setObjectName(QString::fromUtf8("label_14"));
        label_14->setGeometry(QRect(180, 140, 61, 21));

        verticalLayout->addWidget(widget_2);


        retranslateUi(PullDialog);

        QMetaObject::connectSlotsByName(PullDialog);
    } // setupUi

    void retranslateUi(QWidget *PullDialog)
    {
        PullDialog->setWindowTitle(QCoreApplication::translate("PullDialog", "Dialog", nullptr));
        label_15->setText(QCoreApplication::translate("PullDialog", "\350\207\252\345\212\250\346\224\266\347\272\277\345\217\202\346\225\260\350\260\203\350\212\202", nullptr));
        checkBox->setText(QCoreApplication::translate("PullDialog", "\344\275\277\347\224\250\350\276\205\345\212\251\346\224\276\347\272\277\345\212\237\350\203\275", nullptr));
        label->setText(QCoreApplication::translate("PullDialog", "\350\276\205\345\212\251\346\224\276\347\272\277\347\224\265\346\234\272\347\224\265\346\265\201(0-255):", nullptr));
        pushButton->setText(QCoreApplication::translate("PullDialog", "\350\257\273\345\217\226", nullptr));
        pushButton_2->setText(QCoreApplication::translate("PullDialog", "\345\206\231\345\205\245", nullptr));
        label_2->setText(QCoreApplication::translate("PullDialog", "\350\207\252\345\212\250\345\220\214\346\255\245\346\224\266\347\272\277\346\213\211\345\212\233\351\205\215\347\275\256\350\241\250(0-65535):", nullptr));
        label_3->setText(QCoreApplication::translate("PullDialog", "\344\270\200\346\241\243\346\213\211\345\212\233\357\274\232", nullptr));
        label_4->setText(QCoreApplication::translate("PullDialog", "\344\272\214\346\241\243\346\213\211\345\212\233\357\274\232", nullptr));
        label_5->setText(QCoreApplication::translate("PullDialog", "\344\270\211\346\241\243\346\213\211\345\212\233\357\274\232", nullptr));
        label_6->setText(QCoreApplication::translate("PullDialog", "\344\272\224\346\241\243\346\213\211\345\212\233\357\274\232", nullptr));
        label_7->setText(QCoreApplication::translate("PullDialog", "\345\233\233\346\241\243\346\213\211\345\212\233\357\274\232", nullptr));
        label_8->setText(QCoreApplication::translate("PullDialog", "\345\205\255\346\241\243\346\213\211\345\212\233\357\274\232", nullptr));
        label_9->setText(QCoreApplication::translate("PullDialog", "\344\270\203\346\241\243\346\213\211\345\212\233\357\274\232", nullptr));
        label_10->setText(QCoreApplication::translate("PullDialog", "\345\205\253\346\241\243\346\213\211\345\212\233\357\274\232", nullptr));
        label_11->setText(QCoreApplication::translate("PullDialog", "\344\271\235\346\241\243\346\213\211\345\212\233\357\274\232", nullptr));
        pushButton_3->setText(QCoreApplication::translate("PullDialog", "\350\257\273\345\217\226", nullptr));
        pushButton_4->setText(QCoreApplication::translate("PullDialog", "\345\206\231\345\205\245", nullptr));
        label_12->setText(QCoreApplication::translate("PullDialog", "\350\275\246\344\275\223\345\236\213\345\217\267\357\274\232", nullptr));
        label_13->setText(QCoreApplication::translate("PullDialog", "\350\275\256\345\276\204\357\274\232", nullptr));
        comboBox->setItemText(0, QString());
        comboBox->setItemText(1, QCoreApplication::translate("PullDialog", "S190A", nullptr));
        comboBox->setItemText(2, QCoreApplication::translate("PullDialog", "S190B", nullptr));
        comboBox->setItemText(3, QCoreApplication::translate("PullDialog", "S190C", nullptr));
        comboBox->setItemText(4, QCoreApplication::translate("PullDialog", "S150A", nullptr));
        comboBox->setItemText(5, QCoreApplication::translate("PullDialog", "S150B", nullptr));
        comboBox->setItemText(6, QCoreApplication::translate("PullDialog", "S100B", nullptr));
        comboBox->setItemText(7, QCoreApplication::translate("PullDialog", "S100C", nullptr));

        comboBox_2->setItemText(0, QCoreApplication::translate("PullDialog", "100(DN200)", nullptr));
        comboBox_2->setItemText(1, QCoreApplication::translate("PullDialog", "130(DN300)", nullptr));
        comboBox_2->setItemText(2, QCoreApplication::translate("PullDialog", "200(DN400)", nullptr));
        comboBox_2->setItemText(3, QCoreApplication::translate("PullDialog", "230(DN400)", nullptr));

        label_14->setText(QCoreApplication::translate("PullDialog", "\347\272\277\347\274\206\351\225\277\345\272\246\357\274\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class PullDialog: public Ui_PullDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PULLDIALOG_H
