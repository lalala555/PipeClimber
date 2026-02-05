/********************************************************************************
** Form generated from reading UI file 'machinecodedialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MACHINECODEDIALOG_H
#define UI_MACHINECODEDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_MachineCodeDialog
{
public:
    QLabel *BodyLabel;
    QLabel *TitleLabel;
    QPushButton *CloseBtn;
    QLabel *CodeuiLabel;
    QLabel *MachineLabel;
    QLineEdit *MachineLEdit;
    QPushButton *MachineBtn;
    QPushButton *LoginBtn;
    QLabel *BackgroundLabel;

    void setupUi(QDialog *MachineCodeDialog)
    {
        if (MachineCodeDialog->objectName().isEmpty())
            MachineCodeDialog->setObjectName(QString::fromUtf8("MachineCodeDialog"));
        MachineCodeDialog->resize(600, 444);
        MachineCodeDialog->setWindowTitle(QString::fromUtf8(""));
        MachineCodeDialog->setStyleSheet(QString::fromUtf8(""));
        BodyLabel = new QLabel(MachineCodeDialog);
        BodyLabel->setObjectName(QString::fromUtf8("BodyLabel"));
        BodyLabel->setGeometry(QRect(0, 65, 600, 308));
        BodyLabel->setStyleSheet(QString::fromUtf8(""));
        BodyLabel->setText(QString::fromUtf8(""));
        TitleLabel = new QLabel(MachineCodeDialog);
        TitleLabel->setObjectName(QString::fromUtf8("TitleLabel"));
        TitleLabel->setGeometry(QRect(33, 22, 300, 27));
        TitleLabel->setStyleSheet(QString::fromUtf8(""));
        CloseBtn = new QPushButton(MachineCodeDialog);
        CloseBtn->setObjectName(QString::fromUtf8("CloseBtn"));
        CloseBtn->setGeometry(QRect(550, 17, 29, 29));
        CloseBtn->setStyleSheet(QString::fromUtf8(""));
        CloseBtn->setText(QString::fromUtf8(""));
        CodeuiLabel = new QLabel(MachineCodeDialog);
        CodeuiLabel->setObjectName(QString::fromUtf8("CodeuiLabel"));
        CodeuiLabel->setGeometry(QRect(250, 100, 100, 100));
        CodeuiLabel->setStyleSheet(QString::fromUtf8(""));
        CodeuiLabel->setText(QString::fromUtf8(""));
        MachineLabel = new QLabel(MachineCodeDialog);
        MachineLabel->setObjectName(QString::fromUtf8("MachineLabel"));
        MachineLabel->setGeometry(QRect(23, 200, 111, 60));
        MachineLabel->setStyleSheet(QString::fromUtf8(""));
        MachineLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        MachineLabel->setWordWrap(true);
        MachineLEdit = new QLineEdit(MachineCodeDialog);
        MachineLEdit->setObjectName(QString::fromUtf8("MachineLEdit"));
        MachineLEdit->setGeometry(QRect(148, 218, 276, 36));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font.setPointSize(14);
        MachineLEdit->setFont(font);
        MachineLEdit->setStyleSheet(QString::fromUtf8(""));
        MachineLEdit->setInputMask(QString::fromUtf8(""));
        MachineLEdit->setReadOnly(true);
        MachineBtn = new QPushButton(MachineCodeDialog);
        MachineBtn->setObjectName(QString::fromUtf8("MachineBtn"));
        MachineBtn->setGeometry(QRect(432, 218, 88, 36));
        MachineBtn->setStyleSheet(QString::fromUtf8(""));
        LoginBtn = new QPushButton(MachineCodeDialog);
        LoginBtn->setObjectName(QString::fromUtf8("LoginBtn"));
        LoginBtn->setGeometry(QRect(227, 387, 146, 36));
        LoginBtn->setStyleSheet(QString::fromUtf8(""));
        BackgroundLabel = new QLabel(MachineCodeDialog);
        BackgroundLabel->setObjectName(QString::fromUtf8("BackgroundLabel"));
        BackgroundLabel->setGeometry(QRect(0, 0, 600, 444));
        BackgroundLabel->setStyleSheet(QString::fromUtf8(""));
        BackgroundLabel->setText(QString::fromUtf8(""));
        BackgroundLabel->raise();
        BodyLabel->raise();
        TitleLabel->raise();
        CloseBtn->raise();
        CodeuiLabel->raise();
        MachineLabel->raise();
        MachineLEdit->raise();
        MachineBtn->raise();
        LoginBtn->raise();

        retranslateUi(MachineCodeDialog);

        QMetaObject::connectSlotsByName(MachineCodeDialog);
    } // setupUi

    void retranslateUi(QDialog *MachineCodeDialog)
    {
        TitleLabel->setText(QCoreApplication::translate("MachineCodeDialog", "\347\241\254\344\273\266\344\270\262\347\240\201\347\231\273\345\275\225", nullptr));
        MachineLabel->setText(QCoreApplication::translate("MachineCodeDialog", "\347\241\254\344\273\266\344\270\262\347\240\201:", nullptr));
        MachineBtn->setText(QCoreApplication::translate("MachineCodeDialog", "\347\202\271\345\207\273\350\216\267\345\217\226", nullptr));
        LoginBtn->setText(QCoreApplication::translate("MachineCodeDialog", "\347\231\273\345\275\225", nullptr));
        (void)MachineCodeDialog;
    } // retranslateUi

};

namespace Ui {
    class MachineCodeDialog: public Ui_MachineCodeDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MACHINECODEDIALOG_H
