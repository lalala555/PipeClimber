/********************************************************************************
** Form generated from reading UI file 'registerdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REGISTERDIALOG_H
#define UI_REGISTERDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_RegisterDialog
{
public:
    QPushButton *RegisterBtn;
    QLabel *TitleLabel;
    QLabel *BodyLabel;
    QLineEdit *PhoneLEdit;
    QPushButton *VerifyBtn;
    QPushButton *CloseBtn;
    QWidget *BodyWidget;
    QVBoxLayout *verticalLayout;
    QLabel *PhoneLabel;
    QLabel *VerifyLabel;
    QLabel *PwdLabel;
    QLabel *CPwdLabel;
    QLineEdit *PwdLEdit;
    QLineEdit *CPwdLEdit;
    QLineEdit *VerifyLEdit;
    QLabel *BackgroundLabel;

    void setupUi(QDialog *RegisterDialog)
    {
        if (RegisterDialog->objectName().isEmpty())
            RegisterDialog->setObjectName(QString::fromUtf8("RegisterDialog"));
        RegisterDialog->resize(600, 444);
        RegisterDialog->setWindowTitle(QString::fromUtf8(""));
        RegisterDialog->setStyleSheet(QString::fromUtf8(""));
        RegisterBtn = new QPushButton(RegisterDialog);
        RegisterBtn->setObjectName(QString::fromUtf8("RegisterBtn"));
        RegisterBtn->setGeometry(QRect(240, 387, 120, 36));
        RegisterBtn->setStyleSheet(QString::fromUtf8(""));
        TitleLabel = new QLabel(RegisterDialog);
        TitleLabel->setObjectName(QString::fromUtf8("TitleLabel"));
        TitleLabel->setGeometry(QRect(33, 25, 200, 27));
        TitleLabel->setStyleSheet(QString::fromUtf8(""));
        BodyLabel = new QLabel(RegisterDialog);
        BodyLabel->setObjectName(QString::fromUtf8("BodyLabel"));
        BodyLabel->setGeometry(QRect(0, 65, 600, 308));
        BodyLabel->setStyleSheet(QString::fromUtf8(""));
        BodyLabel->setText(QString::fromUtf8(""));
        PhoneLEdit = new QLineEdit(RegisterDialog);
        PhoneLEdit->setObjectName(QString::fromUtf8("PhoneLEdit"));
        PhoneLEdit->setGeometry(QRect(205, 109, 280, 36));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font.setPointSize(14);
        PhoneLEdit->setFont(font);
        PhoneLEdit->setStyleSheet(QString::fromUtf8(""));
        PhoneLEdit->setText(QString::fromUtf8(""));
        PhoneLEdit->setMaxLength(20);
        VerifyBtn = new QPushButton(RegisterDialog);
        VerifyBtn->setObjectName(QString::fromUtf8("VerifyBtn"));
        VerifyBtn->setGeometry(QRect(352, 160, 136, 36));
        VerifyBtn->setStyleSheet(QString::fromUtf8(""));
        CloseBtn = new QPushButton(RegisterDialog);
        CloseBtn->setObjectName(QString::fromUtf8("CloseBtn"));
        CloseBtn->setGeometry(QRect(550, 17, 29, 29));
        CloseBtn->setStyleSheet(QString::fromUtf8(""));
        CloseBtn->setText(QString::fromUtf8(""));
        BodyWidget = new QWidget(RegisterDialog);
        BodyWidget->setObjectName(QString::fromUtf8("BodyWidget"));
        BodyWidget->setGeometry(QRect(40, 102, 156, 200));
        BodyWidget->setStyleSheet(QString::fromUtf8(""));
        verticalLayout = new QVBoxLayout(BodyWidget);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        PhoneLabel = new QLabel(BodyWidget);
        PhoneLabel->setObjectName(QString::fromUtf8("PhoneLabel"));
        PhoneLabel->setLayoutDirection(Qt::LeftToRight);
        PhoneLabel->setStyleSheet(QString::fromUtf8(""));
        PhoneLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        verticalLayout->addWidget(PhoneLabel);

        VerifyLabel = new QLabel(BodyWidget);
        VerifyLabel->setObjectName(QString::fromUtf8("VerifyLabel"));
        VerifyLabel->setStyleSheet(QString::fromUtf8(""));
        VerifyLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        verticalLayout->addWidget(VerifyLabel);

        PwdLabel = new QLabel(BodyWidget);
        PwdLabel->setObjectName(QString::fromUtf8("PwdLabel"));
        PwdLabel->setStyleSheet(QString::fromUtf8(""));
        PwdLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        verticalLayout->addWidget(PwdLabel);

        CPwdLabel = new QLabel(BodyWidget);
        CPwdLabel->setObjectName(QString::fromUtf8("CPwdLabel"));
        CPwdLabel->setStyleSheet(QString::fromUtf8(""));
        CPwdLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        verticalLayout->addWidget(CPwdLabel);

        verticalLayout->setStretch(0, 1);
        verticalLayout->setStretch(1, 1);
        verticalLayout->setStretch(2, 1);
        verticalLayout->setStretch(3, 1);
        PwdLEdit = new QLineEdit(RegisterDialog);
        PwdLEdit->setObjectName(QString::fromUtf8("PwdLEdit"));
        PwdLEdit->setGeometry(QRect(205, 210, 280, 36));
        PwdLEdit->setFont(font);
        PwdLEdit->setStyleSheet(QString::fromUtf8(""));
        PwdLEdit->setInputMask(QString::fromUtf8(""));
        PwdLEdit->setText(QString::fromUtf8(""));
        PwdLEdit->setMaxLength(20);
        PwdLEdit->setEchoMode(QLineEdit::Password);
        CPwdLEdit = new QLineEdit(RegisterDialog);
        CPwdLEdit->setObjectName(QString::fromUtf8("CPwdLEdit"));
        CPwdLEdit->setGeometry(QRect(205, 260, 280, 36));
        CPwdLEdit->setFont(font);
        CPwdLEdit->setStyleSheet(QString::fromUtf8(""));
        CPwdLEdit->setInputMask(QString::fromUtf8(""));
        CPwdLEdit->setText(QString::fromUtf8(""));
        CPwdLEdit->setMaxLength(20);
        CPwdLEdit->setEchoMode(QLineEdit::Password);
        VerifyLEdit = new QLineEdit(RegisterDialog);
        VerifyLEdit->setObjectName(QString::fromUtf8("VerifyLEdit"));
        VerifyLEdit->setGeometry(QRect(205, 160, 140, 36));
        VerifyLEdit->setFont(font);
        VerifyLEdit->setStyleSheet(QString::fromUtf8(""));
        VerifyLEdit->setInputMask(QString::fromUtf8(""));
        VerifyLEdit->setText(QString::fromUtf8(""));
        VerifyLEdit->setMaxLength(6);
        BackgroundLabel = new QLabel(RegisterDialog);
        BackgroundLabel->setObjectName(QString::fromUtf8("BackgroundLabel"));
        BackgroundLabel->setGeometry(QRect(0, 0, 600, 444));
        BackgroundLabel->setStyleSheet(QString::fromUtf8(""));
        BackgroundLabel->setText(QString::fromUtf8(""));
        BackgroundLabel->raise();
        BodyLabel->raise();
        RegisterBtn->raise();
        TitleLabel->raise();
        PhoneLEdit->raise();
        VerifyBtn->raise();
        CloseBtn->raise();
        BodyWidget->raise();
        PwdLEdit->raise();
        CPwdLEdit->raise();
        VerifyLEdit->raise();

        retranslateUi(RegisterDialog);

        QMetaObject::connectSlotsByName(RegisterDialog);
    } // setupUi

    void retranslateUi(QDialog *RegisterDialog)
    {
        RegisterBtn->setText(QCoreApplication::translate("RegisterDialog", "\346\263\250\345\206\214", nullptr));
        TitleLabel->setText(QCoreApplication::translate("RegisterDialog", "\346\263\250\345\206\214", nullptr));
        PhoneLEdit->setInputMask(QString());
        PhoneLEdit->setPlaceholderText(QCoreApplication::translate("RegisterDialog", "\350\257\267\350\276\223\345\205\245\346\211\213\346\234\272\345\217\267", nullptr));
        VerifyBtn->setText(QCoreApplication::translate("RegisterDialog", "\345\217\221\351\200\201\351\252\214\350\257\201\347\240\201", nullptr));
        PhoneLabel->setText(QCoreApplication::translate("RegisterDialog", "\346\211\213\346\234\272\345\217\267:", nullptr));
        VerifyLabel->setText(QCoreApplication::translate("RegisterDialog", "\351\252\214\350\257\201\347\240\201:", nullptr));
        PwdLabel->setText(QCoreApplication::translate("RegisterDialog", "\345\257\206\347\240\201:", nullptr));
        CPwdLabel->setText(QCoreApplication::translate("RegisterDialog", "\347\241\256\350\256\244\345\257\206\347\240\201:", nullptr));
        (void)RegisterDialog;
    } // retranslateUi

};

namespace Ui {
    class RegisterDialog: public Ui_RegisterDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REGISTERDIALOG_H
