/********************************************************************************
** Form generated from reading UI file 'texteditwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TEXTEDITWIDGET_H
#define UI_TEXTEDITWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_TextEditWidget
{
public:
    QHBoxLayout *horizontalLayout;
    QLineEdit *lineEdit;

    void setupUi(QWidget *TextEditWidget)
    {
        if (TextEditWidget->objectName().isEmpty())
            TextEditWidget->setObjectName(QString::fromUtf8("TextEditWidget"));
        TextEditWidget->resize(140, 40);
        TextEditWidget->setWindowTitle(QString::fromUtf8(""));
        horizontalLayout = new QHBoxLayout(TextEditWidget);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        lineEdit = new QLineEdit(TextEditWidget);
        lineEdit->setObjectName(QString::fromUtf8("lineEdit"));
        lineEdit->setMinimumSize(QSize(0, 40));
        lineEdit->setMaximumSize(QSize(16777215, 40));
        QFont font;
        font.setPointSize(9);
        lineEdit->setFont(font);
        lineEdit->setInputMask(QString::fromUtf8(""));
        lineEdit->setText(QString::fromUtf8(""));

        horizontalLayout->addWidget(lineEdit);


        retranslateUi(TextEditWidget);

        QMetaObject::connectSlotsByName(TextEditWidget);
    } // setupUi

    void retranslateUi(QWidget *TextEditWidget)
    {
        (void)TextEditWidget;
    } // retranslateUi

};

namespace Ui {
    class TextEditWidget: public Ui_TextEditWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TEXTEDITWIDGET_H
