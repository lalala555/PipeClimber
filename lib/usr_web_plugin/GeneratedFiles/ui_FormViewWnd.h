/********************************************************************************
** Form generated from reading UI file 'FormViewWnd.ui'
**
** Created by: Qt User Interface Compiler version 4.8.7
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FORMVIEWWND_H
#define UI_FORMVIEWWND_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QApplication>
#include <QtGui/QButtonGroup>
#include <QtGui/QFrame>
#include <QtGui/QHBoxLayout>
#include <QtGui/QHeaderView>
#include <QtGui/QWidget>

QT_BEGIN_NAMESPACE

class Ui_FormViewWnd
{
public:
    QHBoxLayout *horizontalLayout;
    QWidget *widget;

    void setupUi(QFrame *FormViewWnd)
    {
        if (FormViewWnd->objectName().isEmpty())
            FormViewWnd->setObjectName(QString::fromUtf8("FormViewWnd"));
        FormViewWnd->resize(400, 300);
        horizontalLayout = new QHBoxLayout(FormViewWnd);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setContentsMargins(1, 1, 1, 1);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        widget = new QWidget(FormViewWnd);
        widget->setObjectName(QString::fromUtf8("widget"));

        horizontalLayout->addWidget(widget);


        retranslateUi(FormViewWnd);

        QMetaObject::connectSlotsByName(FormViewWnd);
    } // setupUi

    void retranslateUi(QFrame *FormViewWnd)
    {
        FormViewWnd->setWindowTitle(QApplication::translate("FormViewWnd", "FormViewWnd", 0, QApplication::UnicodeUTF8));
    } // retranslateUi

};

namespace Ui {
    class FormViewWnd: public Ui_FormViewWnd {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FORMVIEWWND_H
