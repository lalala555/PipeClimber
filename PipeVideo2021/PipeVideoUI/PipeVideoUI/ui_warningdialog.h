/********************************************************************************
** Form generated from reading UI file 'warningdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WARNINGDIALOG_H
#define UI_WARNINGDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_WarningDialog
{
public:
    QVBoxLayout *verticalLayout;
    QWidget *TitleWidget;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QLabel *TitleLab;
    QSpacerItem *horizontalSpacer_2;
    QWidget *BodyWidget;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer_3;
    QLabel *BodyLab;
    QSpacerItem *horizontalSpacer_4;
    QWidget *TailWidget;
    QHBoxLayout *horizontalLayout_3;
    QSpacerItem *horizontalSpacer_5;
    QPushButton *CancelBtn;
    QSpacerItem *horizontalSpacer_6;
    QPushButton *OkBtn;
    QSpacerItem *horizontalSpacer_7;

    void setupUi(QWidget *WarningDialog)
    {
        if (WarningDialog->objectName().isEmpty())
            WarningDialog->setObjectName(QString::fromUtf8("WarningDialog"));
        WarningDialog->resize(432, 320);
        WarningDialog->setWindowTitle(QString::fromUtf8(""));
        WarningDialog->setStyleSheet(QString::fromUtf8(""));
        verticalLayout = new QVBoxLayout(WarningDialog);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        TitleWidget = new QWidget(WarningDialog);
        TitleWidget->setObjectName(QString::fromUtf8("TitleWidget"));
        horizontalLayout = new QHBoxLayout(TitleWidget);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer = new QSpacerItem(24, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        TitleLab = new QLabel(TitleWidget);
        TitleLab->setObjectName(QString::fromUtf8("TitleLab"));
        TitleLab->setMinimumSize(QSize(100, 20));
        TitleLab->setSizeIncrement(QSize(200, 20));
        TitleLab->setText(QString::fromUtf8("\346\240\207\351\242\230"));

        horizontalLayout->addWidget(TitleLab);

        horizontalSpacer_2 = new QSpacerItem(267, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);

        horizontalLayout->setStretch(0, 1);
        horizontalLayout->setStretch(1, 5);
        horizontalLayout->setStretch(2, 10);

        verticalLayout->addWidget(TitleWidget);

        BodyWidget = new QWidget(WarningDialog);
        BodyWidget->setObjectName(QString::fromUtf8("BodyWidget"));
        horizontalLayout_2 = new QHBoxLayout(BodyWidget);
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer_3 = new QSpacerItem(33, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_3);

        BodyLab = new QLabel(BodyWidget);
        BodyLab->setObjectName(QString::fromUtf8("BodyLab"));
        BodyLab->setMinimumSize(QSize(300, 30));
        BodyLab->setSizeIncrement(QSize(500, 30));
        BodyLab->setText(QString::fromUtf8("\345\206\205\345\256\271"));
        BodyLab->setAlignment(Qt::AlignCenter);
        BodyLab->setWordWrap(true);

        horizontalLayout_2->addWidget(BodyLab);

        horizontalSpacer_4 = new QSpacerItem(33, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_4);

        horizontalLayout_2->setStretch(0, 1);
        horizontalLayout_2->setStretch(1, 10);
        horizontalLayout_2->setStretch(2, 1);

        verticalLayout->addWidget(BodyWidget);

        TailWidget = new QWidget(WarningDialog);
        TailWidget->setObjectName(QString::fromUtf8("TailWidget"));
        horizontalLayout_3 = new QHBoxLayout(TailWidget);
        horizontalLayout_3->setSpacing(0);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer_5 = new QSpacerItem(74, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_5);

        CancelBtn = new QPushButton(TailWidget);
        CancelBtn->setObjectName(QString::fromUtf8("CancelBtn"));
        CancelBtn->setMinimumSize(QSize(100, 30));
        CancelBtn->setMaximumSize(QSize(200, 30));

        horizontalLayout_3->addWidget(CancelBtn);

        horizontalSpacer_6 = new QSpacerItem(75, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_6);

        OkBtn = new QPushButton(TailWidget);
        OkBtn->setObjectName(QString::fromUtf8("OkBtn"));
        OkBtn->setMinimumSize(QSize(100, 30));
        OkBtn->setMaximumSize(QSize(200, 30));

        horizontalLayout_3->addWidget(OkBtn);

        horizontalSpacer_7 = new QSpacerItem(74, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_7);

        horizontalLayout_3->setStretch(0, 2);
        horizontalLayout_3->setStretch(2, 2);
        horizontalLayout_3->setStretch(4, 2);

        verticalLayout->addWidget(TailWidget);

        verticalLayout->setStretch(0, 1);
        verticalLayout->setStretch(1, 5);
        verticalLayout->setStretch(2, 1);

        retranslateUi(WarningDialog);

        QMetaObject::connectSlotsByName(WarningDialog);
    } // setupUi

    void retranslateUi(QWidget *WarningDialog)
    {
        CancelBtn->setText(QCoreApplication::translate("WarningDialog", "\345\217\226\346\266\210", nullptr));
        OkBtn->setText(QCoreApplication::translate("WarningDialog", "\347\241\256\345\256\232", nullptr));
        (void)WarningDialog;
    } // retranslateUi

};

namespace Ui {
    class WarningDialog: public Ui_WarningDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WARNINGDIALOG_H
