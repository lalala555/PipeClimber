/********************************************************************************
** Form generated from reading UI file 'usr_web_plugin.ui'
**
** Created by: Qt User Interface Compiler version 4.8.7
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_USR_WEB_PLUGIN_H
#define UI_USR_WEB_PLUGIN_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QApplication>
#include <QtGui/QButtonGroup>
#include <QtGui/QGridLayout>
#include <QtGui/QHBoxLayout>
#include <QtGui/QHeaderView>
#include <QtGui/QPushButton>
#include <QtGui/QSpacerItem>
#include <QtGui/QVBoxLayout>
#include <QtGui/QWidget>

QT_BEGIN_NAMESPACE

class Ui_usr_web_pluginClass
{
public:
    QVBoxLayout *verticalLayout;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout;
    QPushButton *btnPlay;
    QPushButton *btnStop;
    QPushButton *btnSnapshot;
    QPushButton *btnLocalSetting;
    QSpacerItem *horizontalSpacer;
    QPushButton *btnLayout1Wnd;
    QPushButton *btnLayout3Wnd;
    QPushButton *btnLayout4Wnd;
    QPushButton *btnStretch;

    void setupUi(QWidget *usr_web_pluginClass)
    {
        if (usr_web_pluginClass->objectName().isEmpty())
            usr_web_pluginClass->setObjectName(QString::fromUtf8("usr_web_pluginClass"));
        usr_web_pluginClass->setWindowModality(Qt::NonModal);
        usr_web_pluginClass->resize(600, 482);
        verticalLayout = new QVBoxLayout(usr_web_pluginClass);
        verticalLayout->setSpacing(2);
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        gridLayout = new QGridLayout();
        gridLayout->setSpacing(0);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));

        verticalLayout->addLayout(gridLayout);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        btnPlay = new QPushButton(usr_web_pluginClass);
        btnPlay->setObjectName(QString::fromUtf8("btnPlay"));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(btnPlay->sizePolicy().hasHeightForWidth());
        btnPlay->setSizePolicy(sizePolicy);
        btnPlay->setMaximumSize(QSize(30, 24));

        horizontalLayout->addWidget(btnPlay);

        btnStop = new QPushButton(usr_web_pluginClass);
        btnStop->setObjectName(QString::fromUtf8("btnStop"));
        sizePolicy.setHeightForWidth(btnStop->sizePolicy().hasHeightForWidth());
        btnStop->setSizePolicy(sizePolicy);
        btnStop->setMaximumSize(QSize(30, 24));

        horizontalLayout->addWidget(btnStop);

        btnSnapshot = new QPushButton(usr_web_pluginClass);
        btnSnapshot->setObjectName(QString::fromUtf8("btnSnapshot"));
        sizePolicy.setHeightForWidth(btnSnapshot->sizePolicy().hasHeightForWidth());
        btnSnapshot->setSizePolicy(sizePolicy);
        btnSnapshot->setMaximumSize(QSize(30, 24));

        horizontalLayout->addWidget(btnSnapshot);

        btnLocalSetting = new QPushButton(usr_web_pluginClass);
        btnLocalSetting->setObjectName(QString::fromUtf8("btnLocalSetting"));
        sizePolicy.setHeightForWidth(btnLocalSetting->sizePolicy().hasHeightForWidth());
        btnLocalSetting->setSizePolicy(sizePolicy);
        btnLocalSetting->setMaximumSize(QSize(30, 24));

        horizontalLayout->addWidget(btnLocalSetting);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        btnLayout1Wnd = new QPushButton(usr_web_pluginClass);
        btnLayout1Wnd->setObjectName(QString::fromUtf8("btnLayout1Wnd"));
        sizePolicy.setHeightForWidth(btnLayout1Wnd->sizePolicy().hasHeightForWidth());
        btnLayout1Wnd->setSizePolicy(sizePolicy);
        btnLayout1Wnd->setMaximumSize(QSize(22, 21));

        horizontalLayout->addWidget(btnLayout1Wnd);

        btnLayout3Wnd = new QPushButton(usr_web_pluginClass);
        btnLayout3Wnd->setObjectName(QString::fromUtf8("btnLayout3Wnd"));
        sizePolicy.setHeightForWidth(btnLayout3Wnd->sizePolicy().hasHeightForWidth());
        btnLayout3Wnd->setSizePolicy(sizePolicy);
        btnLayout3Wnd->setMaximumSize(QSize(22, 21));

        horizontalLayout->addWidget(btnLayout3Wnd);

        btnLayout4Wnd = new QPushButton(usr_web_pluginClass);
        btnLayout4Wnd->setObjectName(QString::fromUtf8("btnLayout4Wnd"));
        sizePolicy.setHeightForWidth(btnLayout4Wnd->sizePolicy().hasHeightForWidth());
        btnLayout4Wnd->setSizePolicy(sizePolicy);
        btnLayout4Wnd->setMaximumSize(QSize(22, 21));

        horizontalLayout->addWidget(btnLayout4Wnd);

        btnStretch = new QPushButton(usr_web_pluginClass);
        btnStretch->setObjectName(QString::fromUtf8("btnStretch"));
        sizePolicy.setHeightForWidth(btnStretch->sizePolicy().hasHeightForWidth());
        btnStretch->setSizePolicy(sizePolicy);
        btnStretch->setMaximumSize(QSize(42, 26));

        horizontalLayout->addWidget(btnStretch);


        verticalLayout->addLayout(horizontalLayout);

        verticalLayout->setStretch(1, 1);

        retranslateUi(usr_web_pluginClass);

        QMetaObject::connectSlotsByName(usr_web_pluginClass);
    } // setupUi

    void retranslateUi(QWidget *usr_web_pluginClass)
    {
        usr_web_pluginClass->setWindowTitle(QApplication::translate("usr_web_pluginClass", "usr_web_plugin", 0, QApplication::UnicodeUTF8));
        btnPlay->setText(QString());
        btnStop->setText(QString());
        btnSnapshot->setText(QString());
        btnLocalSetting->setText(QString());
        btnLayout1Wnd->setText(QString());
        btnLayout3Wnd->setText(QString());
        btnLayout4Wnd->setText(QString());
        btnStretch->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class usr_web_pluginClass: public Ui_usr_web_pluginClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_USR_WEB_PLUGIN_H
