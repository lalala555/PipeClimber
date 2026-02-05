/********************************************************************************
** Form generated from reading UI file 'checkwidgetitem.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHECKWIDGETITEM_H
#define UI_CHECKWIDGETITEM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CheckWidgetItem
{
public:
    QLabel *label;
    QLabel *TextLab;
    QLabel *DiscribeLab;
    QWidget *widget;

    void setupUi(QWidget *CheckWidgetItem)
    {
        if (CheckWidgetItem->objectName().isEmpty())
            CheckWidgetItem->setObjectName(QString::fromUtf8("CheckWidgetItem"));
        CheckWidgetItem->resize(900, 80);
        CheckWidgetItem->setStyleSheet(QString::fromUtf8(""));
        label = new QLabel(CheckWidgetItem);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(30, 10, 31, 31));
        TextLab = new QLabel(CheckWidgetItem);
        TextLab->setObjectName(QString::fromUtf8("TextLab"));
        TextLab->setGeometry(QRect(80, 10, 401, 31));
        DiscribeLab = new QLabel(CheckWidgetItem);
        DiscribeLab->setObjectName(QString::fromUtf8("DiscribeLab"));
        DiscribeLab->setGeometry(QRect(30, 51, 671, 21));
        widget = new QWidget(CheckWidgetItem);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(0, 0, 900, 81));
        widget->raise();
        label->raise();
        TextLab->raise();
        DiscribeLab->raise();

        retranslateUi(CheckWidgetItem);

        QMetaObject::connectSlotsByName(CheckWidgetItem);
    } // setupUi

    void retranslateUi(QWidget *CheckWidgetItem)
    {
        CheckWidgetItem->setWindowTitle(QCoreApplication::translate("CheckWidgetItem", "Form", nullptr));
        label->setText(QString());
        TextLab->setText(QString());
        DiscribeLab->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class CheckWidgetItem: public Ui_CheckWidgetItem {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHECKWIDGETITEM_H
