/********************************************************************************
** Form generated from reading UI file 'remarkwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REMARKWIDGET_H
#define UI_REMARKWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_RemarkWidget
{
public:
    QTextEdit *textEdit;
    QPushButton *btn_clear;
    QPushButton *btn_cancel;
    QPushButton *btn_ok;

    void setupUi(QWidget *RemarkWidget)
    {
        if (RemarkWidget->objectName().isEmpty())
            RemarkWidget->setObjectName(QString::fromUtf8("RemarkWidget"));
        RemarkWidget->resize(520, 103);
        RemarkWidget->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"color: #ffffff;\n"
"	border: 2px solid rgba(255,255,255,30%);\n"
"	border-radius: 3px;\n"
"	background-color: rgba(0,0,0,30%);	\n"
"}\n"
"QTextEdit{\n"
"	color: #ffffff;\n"
"	border: 2px solid rgba(255,255,255,30%);\n"
"	border-radius: 3px;\n"
"	background-color: rgba(0,0,0,30%);\n"
"}"));
        textEdit = new QTextEdit(RemarkWidget);
        textEdit->setObjectName(QString::fromUtf8("textEdit"));
        textEdit->setGeometry(QRect(0, 0, 521, 51));
        btn_clear = new QPushButton(RemarkWidget);
        btn_clear->setObjectName(QString::fromUtf8("btn_clear"));
        btn_clear->setGeometry(QRect(0, 70, 80, 30));
        btn_cancel = new QPushButton(RemarkWidget);
        btn_cancel->setObjectName(QString::fromUtf8("btn_cancel"));
        btn_cancel->setGeometry(QRect(100, 70, 80, 30));
        btn_ok = new QPushButton(RemarkWidget);
        btn_ok->setObjectName(QString::fromUtf8("btn_ok"));
        btn_ok->setGeometry(QRect(200, 70, 80, 30));

        retranslateUi(RemarkWidget);

        QMetaObject::connectSlotsByName(RemarkWidget);
    } // setupUi

    void retranslateUi(QWidget *RemarkWidget)
    {
        RemarkWidget->setWindowTitle(QCoreApplication::translate("RemarkWidget", "Form", nullptr));
        btn_clear->setText(QCoreApplication::translate("RemarkWidget", "\346\270\205\351\231\244", nullptr));
        btn_cancel->setText(QCoreApplication::translate("RemarkWidget", "\345\217\226\346\266\210", nullptr));
        btn_ok->setText(QCoreApplication::translate("RemarkWidget", "\347\241\256\350\256\244", nullptr));
    } // retranslateUi

};

namespace Ui {
    class RemarkWidget: public Ui_RemarkWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REMARKWIDGET_H
