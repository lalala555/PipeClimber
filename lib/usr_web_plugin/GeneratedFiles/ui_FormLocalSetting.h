/********************************************************************************
** Form generated from reading UI file 'FormLocalSetting.ui'
**
** Created by: Qt User Interface Compiler version 4.8.7
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FORMLOCALSETTING_H
#define UI_FORMLOCALSETTING_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QApplication>
#include <QtGui/QButtonGroup>
#include <QtGui/QCheckBox>
#include <QtGui/QHBoxLayout>
#include <QtGui/QHeaderView>
#include <QtGui/QLabel>
#include <QtGui/QLineEdit>
#include <QtGui/QPushButton>
#include <QtGui/QSpacerItem>
#include <QtGui/QVBoxLayout>
#include <QtGui/QWidget>

QT_BEGIN_NAMESPACE

class Ui_FormLocalSetting
{
public:
    QVBoxLayout *verticalLayout_2;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *editSnapshotPath;
    QPushButton *btnBrowse;
    QHBoxLayout *horizontalLayout_2;
    QCheckBox *ckbSnapshotOpen;
    QSpacerItem *horizontalSpacer_2;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *horizontalLayout_3;
    QSpacerItem *horizontalSpacer;
    QPushButton *btnSave;
    QPushButton *btnCancel;

    void setupUi(QWidget *FormLocalSetting)
    {
        if (FormLocalSetting->objectName().isEmpty())
            FormLocalSetting->setObjectName(QString::fromUtf8("FormLocalSetting"));
        FormLocalSetting->setWindowModality(Qt::ApplicationModal);
        FormLocalSetting->resize(529, 139);
        verticalLayout_2 = new QVBoxLayout(FormLocalSetting);
        verticalLayout_2->setSpacing(6);
        verticalLayout_2->setContentsMargins(11, 11, 11, 11);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setSpacing(6);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(FormLocalSetting);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        editSnapshotPath = new QLineEdit(FormLocalSetting);
        editSnapshotPath->setObjectName(QString::fromUtf8("editSnapshotPath"));

        horizontalLayout->addWidget(editSnapshotPath);

        btnBrowse = new QPushButton(FormLocalSetting);
        btnBrowse->setObjectName(QString::fromUtf8("btnBrowse"));

        horizontalLayout->addWidget(btnBrowse);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        ckbSnapshotOpen = new QCheckBox(FormLocalSetting);
        ckbSnapshotOpen->setObjectName(QString::fromUtf8("ckbSnapshotOpen"));

        horizontalLayout_2->addWidget(ckbSnapshotOpen);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(horizontalLayout_2);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        verticalLayout_2->addLayout(verticalLayout);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer);

        btnSave = new QPushButton(FormLocalSetting);
        btnSave->setObjectName(QString::fromUtf8("btnSave"));

        horizontalLayout_3->addWidget(btnSave);

        btnCancel = new QPushButton(FormLocalSetting);
        btnCancel->setObjectName(QString::fromUtf8("btnCancel"));

        horizontalLayout_3->addWidget(btnCancel);


        verticalLayout_2->addLayout(horizontalLayout_3);


        retranslateUi(FormLocalSetting);

        QMetaObject::connectSlotsByName(FormLocalSetting);
    } // setupUi

    void retranslateUi(QWidget *FormLocalSetting)
    {
        FormLocalSetting->setWindowTitle(QApplication::translate("FormLocalSetting", "\346\234\254\345\234\260\350\256\276\347\275\256", 0, QApplication::UnicodeUTF8));
        label->setText(QApplication::translate("FormLocalSetting", "\346\234\254\345\234\260\346\212\223\346\213\215\350\267\257\345\276\204", 0, QApplication::UnicodeUTF8));
        btnBrowse->setText(QApplication::translate("FormLocalSetting", "\346\265\217\350\247\210", 0, QApplication::UnicodeUTF8));
        ckbSnapshotOpen->setText(QApplication::translate("FormLocalSetting", "\346\212\223\346\213\215\345\220\216\346\211\223\345\274\200\345\233\276\347\211\207", 0, QApplication::UnicodeUTF8));
        btnSave->setText(QApplication::translate("FormLocalSetting", "\344\277\235\345\255\230", 0, QApplication::UnicodeUTF8));
        btnCancel->setText(QApplication::translate("FormLocalSetting", "\345\217\226\346\266\210", 0, QApplication::UnicodeUTF8));
    } // retranslateUi

};

namespace Ui {
    class FormLocalSetting: public Ui_FormLocalSetting {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FORMLOCALSETTING_H
