/********************************************************************************
** Form generated from reading UI file 'filedialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FILEDIALOG_H
#define UI_FILEDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCalendarWidget>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_FileDialog
{
public:
    QWidget *TitleWidget;
    QPushButton *CloseBtn;
    QWidget *BottomWidget;
    QTableWidget *FileTableWidget;
    QWidget *FileOperateWidget;
    QLabel *label;
    QPushButton *FileVideoBtn;
    QPushButton *FileImageBtn;
    QLineEdit *FileSearchLineedit;
    QPushButton *FileSearchBtn;
    QPushButton *CalendarBtn;
    QCalendarWidget *CalendarWidget;

    void setupUi(QDialog *FileDialog)
    {
        if (FileDialog->objectName().isEmpty())
            FileDialog->setObjectName(QString::fromUtf8("FileDialog"));
        FileDialog->resize(1600, 900);
        FileDialog->setStyleSheet(QString::fromUtf8("#FileDialog{\n"
"background-color: rgb(0, 0, 108);\n"
"}\n"
""));
        TitleWidget = new QWidget(FileDialog);
        TitleWidget->setObjectName(QString::fromUtf8("TitleWidget"));
        TitleWidget->setGeometry(QRect(0, 0, 1600, 80));
        TitleWidget->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/secondarypage_dark/meiti-listicon-listbg2.png);"));
        CloseBtn = new QPushButton(TitleWidget);
        CloseBtn->setObjectName(QString::fromUtf8("CloseBtn"));
        CloseBtn->setGeometry(QRect(1550, 27, 30, 30));
        CloseBtn->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/secondarypage_dark/set-lefticon-del2.png);"));
        CloseBtn->setFlat(true);
        BottomWidget = new QWidget(FileDialog);
        BottomWidget->setObjectName(QString::fromUtf8("BottomWidget"));
        BottomWidget->setGeometry(QRect(0, 820, 1600, 80));
        BottomWidget->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/secondarypage_dark/set-mainlist-bg1.png);"));
        FileTableWidget = new QTableWidget(FileDialog);
        if (FileTableWidget->columnCount() < 8)
            FileTableWidget->setColumnCount(8);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        FileTableWidget->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        FileTableWidget->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        FileTableWidget->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        FileTableWidget->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        FileTableWidget->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        FileTableWidget->setHorizontalHeaderItem(5, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        FileTableWidget->setHorizontalHeaderItem(6, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        FileTableWidget->setHorizontalHeaderItem(7, __qtablewidgetitem7);
        if (FileTableWidget->rowCount() < 1)
            FileTableWidget->setRowCount(1);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        __qtablewidgetitem8->setTextAlignment(Qt::AlignCenter);
        FileTableWidget->setVerticalHeaderItem(0, __qtablewidgetitem8);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        __qtablewidgetitem9->setTextAlignment(Qt::AlignCenter);
        FileTableWidget->setItem(0, 0, __qtablewidgetitem9);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        __qtablewidgetitem10->setTextAlignment(Qt::AlignLeading|Qt::AlignVCenter);
        FileTableWidget->setItem(0, 2, __qtablewidgetitem10);
        QTableWidgetItem *__qtablewidgetitem11 = new QTableWidgetItem();
        FileTableWidget->setItem(0, 3, __qtablewidgetitem11);
        QTableWidgetItem *__qtablewidgetitem12 = new QTableWidgetItem();
        FileTableWidget->setItem(0, 4, __qtablewidgetitem12);
        QTableWidgetItem *__qtablewidgetitem13 = new QTableWidgetItem();
        FileTableWidget->setItem(0, 5, __qtablewidgetitem13);
        QTableWidgetItem *__qtablewidgetitem14 = new QTableWidgetItem();
        FileTableWidget->setItem(0, 6, __qtablewidgetitem14);
        QTableWidgetItem *__qtablewidgetitem15 = new QTableWidgetItem();
        FileTableWidget->setItem(0, 7, __qtablewidgetitem15);
        FileTableWidget->setObjectName(QString::fromUtf8("FileTableWidget"));
        FileTableWidget->setGeometry(QRect(0, 160, 1600, 660));
        FileTableWidget->setStyleSheet(QString::fromUtf8("#FileTableWidget{\n"
"	background-color: rgb(0, 0, 129);\n"
"	text-align: center;\n"
"}\n"
"QTableView::item{\n"
"	\n"
"	border-image: url(:/resource/secondarypage_dark/set-mainlist-bg1.png);\n"
"	color: #ffffff;\n"
"}\n"
"\n"
"QHeaderView::section{\n"
"	border-image: url(:/resource/secondarypage_dark/set-mainlist-bg2.png);\n"
"	color:  rgb(0, 0, 0);\n"
"}"));
        FileTableWidget->horizontalHeader()->setMinimumSectionSize(100);
        FileTableWidget->horizontalHeader()->setDefaultSectionSize(228);
        FileOperateWidget = new QWidget(FileDialog);
        FileOperateWidget->setObjectName(QString::fromUtf8("FileOperateWidget"));
        FileOperateWidget->setGeometry(QRect(0, 80, 1600, 80));
        label = new QLabel(FileOperateWidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(30, 30, 100, 25));
        label->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);"));
        FileVideoBtn = new QPushButton(FileOperateWidget);
        FileVideoBtn->setObjectName(QString::fromUtf8("FileVideoBtn"));
        FileVideoBtn->setGeometry(QRect(170, 30, 75, 25));
        FileVideoBtn->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/secondarypage_dark/meiti-listicon-btnbg2.png);\n"
"color: rgb(255, 255, 255);"));
        FileImageBtn = new QPushButton(FileOperateWidget);
        FileImageBtn->setObjectName(QString::fromUtf8("FileImageBtn"));
        FileImageBtn->setGeometry(QRect(246, 30, 75, 25));
        FileImageBtn->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/secondarypage_dark/set-leftbtn-shuibg2.png);\n"
"color: rgb(255, 255, 255);"));
        FileSearchLineedit = new QLineEdit(FileOperateWidget);
        FileSearchLineedit->setObjectName(QString::fromUtf8("FileSearchLineedit"));
        FileSearchLineedit->setGeometry(QRect(980, 30, 180, 25));
        FileSearchLineedit->setStyleSheet(QString::fromUtf8(""));
        FileSearchBtn = new QPushButton(FileOperateWidget);
        FileSearchBtn->setObjectName(QString::fromUtf8("FileSearchBtn"));
        FileSearchBtn->setGeometry(QRect(1160, 30, 25, 25));
        FileSearchBtn->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/secondarypage_dark/meiti-listicon-search.png);\n"
"border-left: 1px solid red;\n"
"border-right: 1px solid red;\n"
"border-top: 1px solid red;\n"
"border-bottom: 1px solid red;"));
        CalendarBtn = new QPushButton(FileOperateWidget);
        CalendarBtn->setObjectName(QString::fromUtf8("CalendarBtn"));
        CalendarBtn->setGeometry(QRect(1440, 30, 25, 25));
        CalendarBtn->setStyleSheet(QString::fromUtf8("border-image: url(:/resource/secondarypage_dark/meiti-listicon-riqi.png);"));
        CalendarWidget = new QCalendarWidget(FileDialog);
        CalendarWidget->setObjectName(QString::fromUtf8("CalendarWidget"));
        CalendarWidget->setGeometry(QRect(1350, 190, 248, 197));
        FileOperateWidget->raise();
        TitleWidget->raise();
        BottomWidget->raise();
        FileTableWidget->raise();
        CalendarWidget->raise();

        retranslateUi(FileDialog);

        QMetaObject::connectSlotsByName(FileDialog);
    } // setupUi

    void retranslateUi(QDialog *FileDialog)
    {
        FileDialog->setWindowTitle(QCoreApplication::translate("FileDialog", "Dialog", nullptr));
        CloseBtn->setText(QString());
        QTableWidgetItem *___qtablewidgetitem = FileTableWidget->horizontalHeaderItem(2);
        ___qtablewidgetitem->setText(QCoreApplication::translate("FileDialog", "\346\226\207\344\273\266\345\220\215.\346\240\274\345\274\217", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = FileTableWidget->horizontalHeaderItem(3);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("FileDialog", "\344\277\256\346\224\271\346\227\245\346\234\237", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = FileTableWidget->horizontalHeaderItem(4);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("FileDialog", "\345\210\233\345\273\272\344\272\272", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = FileTableWidget->horizontalHeaderItem(5);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("FileDialog", "\351\241\271\347\233\256\344\277\241\346\201\257", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = FileTableWidget->horizontalHeaderItem(6);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("FileDialog", "\346\226\207\344\273\266\345\244\247\345\260\217", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = FileTableWidget->horizontalHeaderItem(7);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("FileDialog", "\346\223\215\344\275\234", nullptr));

        const bool __sortingEnabled = FileTableWidget->isSortingEnabled();
        FileTableWidget->setSortingEnabled(false);
        QTableWidgetItem *___qtablewidgetitem6 = FileTableWidget->item(0, 2);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("FileDialog", "weqweqwewq.mp4", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = FileTableWidget->item(0, 3);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("FileDialog", "sdwasdwa", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = FileTableWidget->item(0, 4);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("FileDialog", "asdwasd", nullptr));
        QTableWidgetItem *___qtablewidgetitem9 = FileTableWidget->item(0, 5);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("FileDialog", "asdwasd", nullptr));
        QTableWidgetItem *___qtablewidgetitem10 = FileTableWidget->item(0, 6);
        ___qtablewidgetitem10->setText(QCoreApplication::translate("FileDialog", "asdwad", nullptr));
        QTableWidgetItem *___qtablewidgetitem11 = FileTableWidget->item(0, 7);
        ___qtablewidgetitem11->setText(QCoreApplication::translate("FileDialog", "asdasd", nullptr));
        FileTableWidget->setSortingEnabled(__sortingEnabled);

        label->setText(QCoreApplication::translate("FileDialog", "\345\252\222\344\275\223\346\226\207\344\273\266\345\210\227\350\241\250", nullptr));
        FileVideoBtn->setText(QCoreApplication::translate("FileDialog", "\350\247\206\351\242\221", nullptr));
        FileImageBtn->setText(QCoreApplication::translate("FileDialog", "\345\233\276\347\211\207", nullptr));
        FileSearchBtn->setText(QString());
        CalendarBtn->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class FileDialog: public Ui_FileDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FILEDIALOG_H
