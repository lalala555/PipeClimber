/********************************************************************************
** Form generated from reading UI file 'paintreport.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PAINTREPORT_H
#define UI_PAINTREPORT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_PaintReport
{
public:

    void setupUi(QWidget *PaintReport)
    {
        if (PaintReport->objectName().isEmpty())
            PaintReport->setObjectName(QString::fromUtf8("PaintReport"));
        PaintReport->resize(400, 300);

        retranslateUi(PaintReport);

        QMetaObject::connectSlotsByName(PaintReport);
    } // setupUi

    void retranslateUi(QWidget *PaintReport)
    {
        PaintReport->setWindowTitle(QCoreApplication::translate("PaintReport", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class PaintReport: public Ui_PaintReport {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PAINTREPORT_H
