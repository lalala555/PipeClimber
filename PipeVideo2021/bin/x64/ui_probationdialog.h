/********************************************************************************
** Form generated from reading UI file 'probationdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PROBATIONDIALOG_H
#define UI_PROBATIONDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ProbationDialog
{
public:
    QLabel *TitleLab;
    QLabel *BottomLab;
    QStackedWidget *stackedWidget;
    QWidget *normalpage;
    QLabel *label_2;
    QLabel *label;
    QLabel *SerialLab;
    QLineEdit *lineEdit1;
    QLineEdit *lineEdit2;
    QLineEdit *lineEdit3;
    QLineEdit *lineEdit4;
    QFrame *line;
    QFrame *line_2;
    QFrame *line_3;
    QLabel *label_4;
    QLabel *TimeLab;
    QWidget *expirepage;
    QLabel *label_3;
    QLabel *label_5;
    QLineEdit *lineEdit4_2;
    QLineEdit *lineEdit1_2;
    QFrame *line_4;
    QFrame *line_5;
    QLabel *label_7;
    QLineEdit *lineEdit3_2;
    QLabel *label_8;
    QFrame *line_6;
    QLineEdit *lineEdit2_2;
    QLabel *SerialLab_2;
    QLineEdit *label_6;
    QPushButton *SaveBtn;
    QPushButton *CancelBtn;
    QLabel *TitleText;

    void setupUi(QDialog *ProbationDialog)
    {
        if (ProbationDialog->objectName().isEmpty())
            ProbationDialog->setObjectName(QString::fromUtf8("ProbationDialog"));
        ProbationDialog->resize(600, 328);
        ProbationDialog->setStyleSheet(QString::fromUtf8(""));
        TitleLab = new QLabel(ProbationDialog);
        TitleLab->setObjectName(QString::fromUtf8("TitleLab"));
        TitleLab->setGeometry(QRect(0, 0, 600, 59));
        BottomLab = new QLabel(ProbationDialog);
        BottomLab->setObjectName(QString::fromUtf8("BottomLab"));
        BottomLab->setGeometry(QRect(0, 270, 600, 59));
        stackedWidget = new QStackedWidget(ProbationDialog);
        stackedWidget->setObjectName(QString::fromUtf8("stackedWidget"));
        stackedWidget->setGeometry(QRect(0, 59, 601, 211));
        stackedWidget->setStyleSheet(QString::fromUtf8(""));
        normalpage = new QWidget();
        normalpage->setObjectName(QString::fromUtf8("normalpage"));
        normalpage->setStyleSheet(QString::fromUtf8(""));
        label_2 = new QLabel(normalpage);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(66, 70, 101, 18));
        label = new QLabel(normalpage);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(66, 34, 82, 18));
        SerialLab = new QLabel(normalpage);
        SerialLab->setObjectName(QString::fromUtf8("SerialLab"));
        SerialLab->setGeometry(QRect(230, 30, 281, 18));
        SerialLab->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        SerialLab->setTextInteractionFlags(Qt::LinksAccessibleByMouse|Qt::TextSelectableByMouse);
        lineEdit1 = new QLineEdit(normalpage);
        lineEdit1->setObjectName(QString::fromUtf8("lineEdit1"));
        lineEdit1->setGeometry(QRect(66, 110, 80, 32));
        lineEdit1->setMaxLength(5);
        lineEdit1->setAlignment(Qt::AlignCenter);
        lineEdit2 = new QLineEdit(normalpage);
        lineEdit2->setObjectName(QString::fromUtf8("lineEdit2"));
        lineEdit2->setGeometry(QRect(189, 110, 80, 32));
        lineEdit2->setCursor(QCursor(Qt::IBeamCursor));
        lineEdit2->setMaxLength(5);
        lineEdit2->setAlignment(Qt::AlignCenter);
        lineEdit3 = new QLineEdit(normalpage);
        lineEdit3->setObjectName(QString::fromUtf8("lineEdit3"));
        lineEdit3->setGeometry(QRect(312, 110, 80, 32));
        lineEdit3->setMaxLength(5);
        lineEdit3->setAlignment(Qt::AlignCenter);
        lineEdit4 = new QLineEdit(normalpage);
        lineEdit4->setObjectName(QString::fromUtf8("lineEdit4"));
        lineEdit4->setGeometry(QRect(435, 110, 80, 32));
        lineEdit4->setMaxLength(5);
        lineEdit4->setAlignment(Qt::AlignCenter);
        line = new QFrame(normalpage);
        line->setObjectName(QString::fromUtf8("line"));
        line->setGeometry(QRect(146, 120, 43, 16));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        line_2 = new QFrame(normalpage);
        line_2->setObjectName(QString::fromUtf8("line_2"));
        line_2->setGeometry(QRect(392, 120, 43, 16));
        line_2->setFrameShape(QFrame::HLine);
        line_2->setFrameShadow(QFrame::Sunken);
        line_3 = new QFrame(normalpage);
        line_3->setObjectName(QString::fromUtf8("line_3"));
        line_3->setGeometry(QRect(269, 120, 43, 16));
        line_3->setFrameShape(QFrame::HLine);
        line_3->setFrameShadow(QFrame::Sunken);
        label_4 = new QLabel(normalpage);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(66, 170, 100, 18));
        TimeLab = new QLabel(normalpage);
        TimeLab->setObjectName(QString::fromUtf8("TimeLab"));
        TimeLab->setGeometry(QRect(380, 170, 131, 18));
        TimeLab->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        stackedWidget->addWidget(normalpage);
        expirepage = new QWidget();
        expirepage->setObjectName(QString::fromUtf8("expirepage"));
        label_3 = new QLabel(expirepage);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(67, 10, 501, 51));
        label_3->setWordWrap(true);
        label_5 = new QLabel(expirepage);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(67, 60, 71, 31));
        lineEdit4_2 = new QLineEdit(expirepage);
        lineEdit4_2->setObjectName(QString::fromUtf8("lineEdit4_2"));
        lineEdit4_2->setGeometry(QRect(435, 150, 80, 32));
        lineEdit4_2->setMaxLength(5);
        lineEdit4_2->setAlignment(Qt::AlignCenter);
        lineEdit1_2 = new QLineEdit(expirepage);
        lineEdit1_2->setObjectName(QString::fromUtf8("lineEdit1_2"));
        lineEdit1_2->setGeometry(QRect(66, 150, 80, 32));
        lineEdit1_2->setMaxLength(5);
        lineEdit1_2->setAlignment(Qt::AlignCenter);
        line_4 = new QFrame(expirepage);
        line_4->setObjectName(QString::fromUtf8("line_4"));
        line_4->setGeometry(QRect(146, 160, 43, 16));
        line_4->setFrameShape(QFrame::HLine);
        line_4->setFrameShadow(QFrame::Sunken);
        line_5 = new QFrame(expirepage);
        line_5->setObjectName(QString::fromUtf8("line_5"));
        line_5->setGeometry(QRect(392, 160, 43, 16));
        line_5->setFrameShape(QFrame::HLine);
        line_5->setFrameShadow(QFrame::Sunken);
        label_7 = new QLabel(expirepage);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setGeometry(QRect(67, 130, 101, 18));
        lineEdit3_2 = new QLineEdit(expirepage);
        lineEdit3_2->setObjectName(QString::fromUtf8("lineEdit3_2"));
        lineEdit3_2->setGeometry(QRect(312, 150, 80, 32));
        lineEdit3_2->setMaxLength(5);
        lineEdit3_2->setAlignment(Qt::AlignCenter);
        label_8 = new QLabel(expirepage);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        label_8->setGeometry(QRect(67, 100, 82, 18));
        line_6 = new QFrame(expirepage);
        line_6->setObjectName(QString::fromUtf8("line_6"));
        line_6->setGeometry(QRect(269, 160, 43, 16));
        line_6->setFrameShape(QFrame::HLine);
        line_6->setFrameShadow(QFrame::Sunken);
        lineEdit2_2 = new QLineEdit(expirepage);
        lineEdit2_2->setObjectName(QString::fromUtf8("lineEdit2_2"));
        lineEdit2_2->setGeometry(QRect(189, 150, 80, 32));
        lineEdit2_2->setMaxLength(5);
        lineEdit2_2->setAlignment(Qt::AlignCenter);
        SerialLab_2 = new QLabel(expirepage);
        SerialLab_2->setObjectName(QString::fromUtf8("SerialLab_2"));
        SerialLab_2->setGeometry(QRect(230, 100, 281, 18));
        SerialLab_2->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        SerialLab_2->setTextInteractionFlags(Qt::LinksAccessibleByMouse|Qt::TextSelectableByMouse);
        label_6 = new QLineEdit(expirepage);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setGeometry(QRect(160, 65, 141, 25));
        label_6->setMaxLength(11);
        stackedWidget->addWidget(expirepage);
        SaveBtn = new QPushButton(ProbationDialog);
        SaveBtn->setObjectName(QString::fromUtf8("SaveBtn"));
        SaveBtn->setGeometry(QRect(330, 283, 95, 32));
        SaveBtn->setFocusPolicy(Qt::NoFocus);
        CancelBtn = new QPushButton(ProbationDialog);
        CancelBtn->setObjectName(QString::fromUtf8("CancelBtn"));
        CancelBtn->setGeometry(QRect(155, 283, 95, 32));
        CancelBtn->setFocusPolicy(Qt::NoFocus);
        TitleText = new QLabel(ProbationDialog);
        TitleText->setObjectName(QString::fromUtf8("TitleText"));
        TitleText->setGeometry(QRect(30, 13, 191, 31));

        retranslateUi(ProbationDialog);

        stackedWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(ProbationDialog);
    } // setupUi

    void retranslateUi(QDialog *ProbationDialog)
    {
        ProbationDialog->setWindowTitle(QCoreApplication::translate("ProbationDialog", "Dialog", nullptr));
        TitleLab->setText(QString());
        BottomLab->setText(QString());
        label_2->setText(QCoreApplication::translate("ProbationDialog", "\350\256\276\345\244\207\346\277\200\346\264\273\347\240\201\357\274\232", nullptr));
        label->setText(QCoreApplication::translate("ProbationDialog", "\350\256\276\345\244\207\345\272\217\345\210\227\345\217\267\357\274\232", nullptr));
        SerialLab->setText(QString());
        label_4->setText(QCoreApplication::translate("ProbationDialog", "\350\256\276\345\244\207\345\210\260\346\234\237\346\227\266\351\227\264\357\274\232", nullptr));
        TimeLab->setText(QString());
        label_3->setText(QCoreApplication::translate("ProbationDialog", "<html><head/><body><p>\350\275\257\344\273\266\345\267\262\350\242\253\351\224\201\345\256\232\357\274\214\350\257\267\350\201\224\347\263\273\351\224\200\345\224\256\344\272\272\345\221\230\345\257\271\350\256\276\345\244\207\350\277\233\350\241\214\347\273\255\350\264\271\345\273\266\346\234\237\343\200\202</p></body></html>", nullptr));
        label_5->setText(QCoreApplication::translate("ProbationDialog", "\350\201\224\347\263\273\344\272\272\347\224\265\350\257\235\357\274\232", nullptr));
        label_7->setText(QCoreApplication::translate("ProbationDialog", "\350\256\276\345\244\207\346\277\200\346\264\273\347\240\201\357\274\232", nullptr));
        label_8->setText(QCoreApplication::translate("ProbationDialog", "\350\256\276\345\244\207\345\272\217\345\210\227\345\217\267\357\274\232", nullptr));
        SerialLab_2->setText(QString());
        SaveBtn->setText(QCoreApplication::translate("ProbationDialog", "\344\277\235\345\255\230", nullptr));
        CancelBtn->setText(QCoreApplication::translate("ProbationDialog", "\351\200\200\345\207\272", nullptr));
        TitleText->setText(QCoreApplication::translate("ProbationDialog", "\346\277\200\346\264\273\347\240\201", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ProbationDialog: public Ui_ProbationDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PROBATIONDIALOG_H
