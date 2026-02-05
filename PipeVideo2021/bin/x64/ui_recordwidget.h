/********************************************************************************
** Form generated from reading UI file 'recordwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_RECORDWIDGET_H
#define UI_RECORDWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLCDNumber>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_recordwidget
{
public:
    QHBoxLayout *horizontalLayout_2;
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLCDNumber *timer;

    void setupUi(QWidget *recordwidget)
    {
        if (recordwidget->objectName().isEmpty())
            recordwidget->setObjectName(QString::fromUtf8("recordwidget"));
        recordwidget->resize(190, 52);
        recordwidget->setStyleSheet(QString::fromUtf8(""));
        horizontalLayout_2 = new QHBoxLayout(recordwidget);
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        widget = new QWidget(recordwidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setStyleSheet(QString::fromUtf8(""));
        horizontalLayout = new QHBoxLayout(widget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(17, 8, 17, 8);
        label = new QLabel(widget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setMinimumSize(QSize(36, 36));
        label->setMaximumSize(QSize(36, 36));
        label->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout->addWidget(label);

        timer = new QLCDNumber(widget);
        timer->setObjectName(QString::fromUtf8("timer"));
        timer->setMaximumSize(QSize(100, 25));

        horizontalLayout->addWidget(timer);


        horizontalLayout_2->addWidget(widget);


        retranslateUi(recordwidget);

        QMetaObject::connectSlotsByName(recordwidget);
    } // setupUi

    void retranslateUi(QWidget *recordwidget)
    {
        recordwidget->setWindowTitle(QCoreApplication::translate("recordwidget", "Form", nullptr));
        label->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class recordwidget: public Ui_recordwidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_RECORDWIDGET_H
