/********************************************************************************
** Form generated from reading UI file 'mediamanager.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MEDIAMANAGER_H
#define UI_MEDIAMANAGER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCalendarWidget>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MediaManager
{
public:
    QPushButton *CloseBtn;
    QLabel *MediaListLab;
    QPushButton *SwitchVideoDataBtn;
    QPushButton *SwitchPhotoDataBtn;
    QComboBox *SortWayComboBox;
    QPushButton *ResetBtn;
    QStackedWidget *DataStackedWidget;
    QWidget *VideoPage;
    QListWidget *VideoDataList;
    QWidget *ImagePage;
    QListWidget *ImageDataList;
    QLabel *TitleLabel;
    QLabel *BottomLabel;
    QLabel *MediaManagerLab;
    QLineEdit *SearchLEdit;
    QLineEdit *DateLEdit;
    QPushButton *SearchBtn;
    QPushButton *DateBtn;
    QWidget *TableHead;
    QCheckBox *AllCheck;
    QLabel *FileNameLab;
    QLabel *ModifiedDateLab;
    QLabel *FounderLab;
    QLabel *FileSizeLab;
    QLabel *ProjectInfoLab;
    QLabel *OperateLab;
    QLabel *BgLab;
    QWidget *PageWidget;
    QPushButton *AllDeleteBtn;
    QCalendarWidget *calendarWidget;
    QComboBox *VideoSortWayCBox;

    void setupUi(QDialog *MediaManager)
    {
        if (MediaManager->objectName().isEmpty())
            MediaManager->setObjectName(QString::fromUtf8("MediaManager"));
        MediaManager->resize(1630, 941);
        MediaManager->setWindowTitle(QString::fromUtf8(""));
        MediaManager->setStyleSheet(QString::fromUtf8(""));
        MediaManager->setModal(true);
        CloseBtn = new QPushButton(MediaManager);
        CloseBtn->setObjectName(QString::fromUtf8("CloseBtn"));
        CloseBtn->setGeometry(QRect(1568, 17, 30, 30));
        CloseBtn->setFocusPolicy(Qt::NoFocus);
        CloseBtn->setFlat(false);
        MediaListLab = new QLabel(MediaManager);
        MediaListLab->setObjectName(QString::fromUtf8("MediaListLab"));
        MediaListLab->setGeometry(QRect(13, 87, 181, 20));
        MediaListLab->setAlignment(Qt::AlignCenter);
        SwitchVideoDataBtn = new QPushButton(MediaManager);
        SwitchVideoDataBtn->setObjectName(QString::fromUtf8("SwitchVideoDataBtn"));
        SwitchVideoDataBtn->setGeometry(QRect(205, 81, 95, 32));
        SwitchVideoDataBtn->setFocusPolicy(Qt::NoFocus);
        SwitchVideoDataBtn->setCheckable(true);
        SwitchPhotoDataBtn = new QPushButton(MediaManager);
        SwitchPhotoDataBtn->setObjectName(QString::fromUtf8("SwitchPhotoDataBtn"));
        SwitchPhotoDataBtn->setGeometry(QRect(300, 81, 95, 32));
        SwitchPhotoDataBtn->setFocusPolicy(Qt::NoFocus);
        SwitchPhotoDataBtn->setCheckable(true);
        SortWayComboBox = new QComboBox(MediaManager);
        SortWayComboBox->addItem(QString());
        SortWayComboBox->addItem(QString());
        SortWayComboBox->addItem(QString());
        SortWayComboBox->addItem(QString());
        SortWayComboBox->setObjectName(QString::fromUtf8("SortWayComboBox"));
        SortWayComboBox->setGeometry(QRect(430, 81, 100, 32));
        SortWayComboBox->setFocusPolicy(Qt::NoFocus);
        ResetBtn = new QPushButton(MediaManager);
        ResetBtn->setObjectName(QString::fromUtf8("ResetBtn"));
        ResetBtn->setGeometry(QRect(1490, 81, 95, 32));
        ResetBtn->setFocusPolicy(Qt::NoFocus);
        DataStackedWidget = new QStackedWidget(MediaManager);
        DataStackedWidget->setObjectName(QString::fromUtf8("DataStackedWidget"));
        DataStackedWidget->setGeometry(QRect(20, 170, 1590, 700));
        DataStackedWidget->setStyleSheet(QString::fromUtf8(""));
        VideoPage = new QWidget();
        VideoPage->setObjectName(QString::fromUtf8("VideoPage"));
        VideoDataList = new QListWidget(VideoPage);
        VideoDataList->setObjectName(QString::fromUtf8("VideoDataList"));
        VideoDataList->setGeometry(QRect(0, 0, 1590, 700));
        VideoDataList->setFocusPolicy(Qt::NoFocus);
        VideoDataList->setStyleSheet(QString::fromUtf8(""));
        VideoDataList->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        VideoDataList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        DataStackedWidget->addWidget(VideoPage);
        ImagePage = new QWidget();
        ImagePage->setObjectName(QString::fromUtf8("ImagePage"));
        ImageDataList = new QListWidget(ImagePage);
        ImageDataList->setObjectName(QString::fromUtf8("ImageDataList"));
        ImageDataList->setGeometry(QRect(0, 0, 1590, 700));
        ImageDataList->setFocusPolicy(Qt::NoFocus);
        ImageDataList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        DataStackedWidget->addWidget(ImagePage);
        TitleLabel = new QLabel(MediaManager);
        TitleLabel->setObjectName(QString::fromUtf8("TitleLabel"));
        TitleLabel->setGeometry(QRect(0, 0, 1630, 64));
        TitleLabel->setStyleSheet(QString::fromUtf8(""));
        BottomLabel = new QLabel(MediaManager);
        BottomLabel->setObjectName(QString::fromUtf8("BottomLabel"));
        BottomLabel->setGeometry(QRect(0, 886, 1630, 55));
        BottomLabel->setStyleSheet(QString::fromUtf8(""));
        MediaManagerLab = new QLabel(MediaManager);
        MediaManagerLab->setObjectName(QString::fromUtf8("MediaManagerLab"));
        MediaManagerLab->setGeometry(QRect(33, 22, 220, 30));
        SearchLEdit = new QLineEdit(MediaManager);
        SearchLEdit->setObjectName(QString::fromUtf8("SearchLEdit"));
        SearchLEdit->setGeometry(QRect(846, 81, 280, 32));
        SearchLEdit->setFocusPolicy(Qt::ClickFocus);
        SearchLEdit->setInputMask(QString::fromUtf8(""));
        SearchLEdit->setText(QString::fromUtf8(""));
        DateLEdit = new QLineEdit(MediaManager);
        DateLEdit->setObjectName(QString::fromUtf8("DateLEdit"));
        DateLEdit->setGeometry(QRect(1170, 81, 280, 32));
        DateLEdit->setFocusPolicy(Qt::ClickFocus);
        DateLEdit->setInputMask(QString::fromUtf8(""));
        DateLEdit->setText(QString::fromUtf8(""));
        DateLEdit->setReadOnly(true);
        SearchBtn = new QPushButton(MediaManager);
        SearchBtn->setObjectName(QString::fromUtf8("SearchBtn"));
        SearchBtn->setGeometry(QRect(1100, 85, 24, 24));
        SearchBtn->setFocusPolicy(Qt::NoFocus);
        SearchBtn->setStyleSheet(QString::fromUtf8(""));
        DateBtn = new QPushButton(MediaManager);
        DateBtn->setObjectName(QString::fromUtf8("DateBtn"));
        DateBtn->setGeometry(QRect(1420, 85, 24, 24));
        DateBtn->setFocusPolicy(Qt::NoFocus);
        DateBtn->setStyleSheet(QString::fromUtf8(""));
        TableHead = new QWidget(MediaManager);
        TableHead->setObjectName(QString::fromUtf8("TableHead"));
        TableHead->setGeometry(QRect(20, 125, 1590, 40));
        AllCheck = new QCheckBox(TableHead);
        AllCheck->setObjectName(QString::fromUtf8("AllCheck"));
        AllCheck->setGeometry(QRect(30, 10, 20, 20));
        AllCheck->setFocusPolicy(Qt::NoFocus);
        AllCheck->setStyleSheet(QString::fromUtf8(""));
        AllCheck->setText(QString::fromUtf8(""));
        FileNameLab = new QLabel(TableHead);
        FileNameLab->setObjectName(QString::fromUtf8("FileNameLab"));
        FileNameLab->setGeometry(QRect(190, 0, 400, 40));
        FileNameLab->setAlignment(Qt::AlignCenter);
        ModifiedDateLab = new QLabel(TableHead);
        ModifiedDateLab->setObjectName(QString::fromUtf8("ModifiedDateLab"));
        ModifiedDateLab->setGeometry(QRect(590, 0, 200, 40));
        ModifiedDateLab->setAlignment(Qt::AlignCenter);
        FounderLab = new QLabel(TableHead);
        FounderLab->setObjectName(QString::fromUtf8("FounderLab"));
        FounderLab->setGeometry(QRect(790, 0, 120, 40));
        FounderLab->setAlignment(Qt::AlignCenter);
        FileSizeLab = new QLabel(TableHead);
        FileSizeLab->setObjectName(QString::fromUtf8("FileSizeLab"));
        FileSizeLab->setGeometry(QRect(1160, 0, 100, 40));
        FileSizeLab->setAlignment(Qt::AlignCenter);
        ProjectInfoLab = new QLabel(TableHead);
        ProjectInfoLab->setObjectName(QString::fromUtf8("ProjectInfoLab"));
        ProjectInfoLab->setGeometry(QRect(910, 0, 250, 40));
        ProjectInfoLab->setAlignment(Qt::AlignCenter);
        OperateLab = new QLabel(TableHead);
        OperateLab->setObjectName(QString::fromUtf8("OperateLab"));
        OperateLab->setGeometry(QRect(1260, 0, 300, 40));
        OperateLab->setAlignment(Qt::AlignCenter);
        BgLab = new QLabel(MediaManager);
        BgLab->setObjectName(QString::fromUtf8("BgLab"));
        BgLab->setGeometry(QRect(0, 64, 1630, 822));
        PageWidget = new QWidget(MediaManager);
        PageWidget->setObjectName(QString::fromUtf8("PageWidget"));
        PageWidget->setGeometry(QRect(669, 890, 311, 40));
        AllDeleteBtn = new QPushButton(MediaManager);
        AllDeleteBtn->setObjectName(QString::fromUtf8("AllDeleteBtn"));
        AllDeleteBtn->setGeometry(QRect(565, 81, 100, 32));
        calendarWidget = new QCalendarWidget(MediaManager);
        calendarWidget->setObjectName(QString::fromUtf8("calendarWidget"));
        calendarWidget->setGeometry(QRect(1170, 113, 281, 197));
        VideoSortWayCBox = new QComboBox(MediaManager);
        VideoSortWayCBox->addItem(QString());
        VideoSortWayCBox->addItem(QString());
        VideoSortWayCBox->addItem(QString());
        VideoSortWayCBox->addItem(QString());
        VideoSortWayCBox->setObjectName(QString::fromUtf8("VideoSortWayCBox"));
        VideoSortWayCBox->setGeometry(QRect(430, 81, 100, 32));
        VideoSortWayCBox->setFocusPolicy(Qt::NoFocus);
        BgLab->raise();
        MediaListLab->raise();
        SwitchVideoDataBtn->raise();
        SwitchPhotoDataBtn->raise();
        SortWayComboBox->raise();
        ResetBtn->raise();
        DataStackedWidget->raise();
        BottomLabel->raise();
        TitleLabel->raise();
        CloseBtn->raise();
        MediaManagerLab->raise();
        SearchLEdit->raise();
        DateLEdit->raise();
        SearchBtn->raise();
        DateBtn->raise();
        TableHead->raise();
        PageWidget->raise();
        AllDeleteBtn->raise();
        calendarWidget->raise();
        VideoSortWayCBox->raise();

        retranslateUi(MediaManager);

        QMetaObject::connectSlotsByName(MediaManager);
    } // setupUi

    void retranslateUi(QDialog *MediaManager)
    {
        CloseBtn->setText(QString());
        MediaListLab->setText(QCoreApplication::translate("MediaManager", "\345\252\222\344\275\223\346\226\207\344\273\266\345\210\227\350\241\250", nullptr));
        SwitchVideoDataBtn->setText(QCoreApplication::translate("MediaManager", "\350\247\206\351\242\221", nullptr));
        SwitchPhotoDataBtn->setText(QCoreApplication::translate("MediaManager", "\345\233\276\347\211\207", nullptr));
        SortWayComboBox->setItemText(0, QCoreApplication::translate("MediaManager", "\346\227\266\351\227\264\346\255\243\345\272\217", nullptr));
        SortWayComboBox->setItemText(1, QCoreApplication::translate("MediaManager", "\346\227\266\351\227\264\345\200\222\345\272\217", nullptr));
        SortWayComboBox->setItemText(2, QCoreApplication::translate("MediaManager", "\351\246\226\345\255\227\346\257\215\346\255\243\345\272\217", nullptr));
        SortWayComboBox->setItemText(3, QCoreApplication::translate("MediaManager", "\351\246\226\345\255\227\346\257\215\345\200\222\345\272\217", nullptr));

        ResetBtn->setText(QCoreApplication::translate("MediaManager", "\351\207\215\347\275\256", nullptr));
        TitleLabel->setText(QString());
        BottomLabel->setText(QString());
        MediaManagerLab->setText(QCoreApplication::translate("MediaManager", "\345\252\222\344\275\223\347\256\241\347\220\206", nullptr));
        SearchLEdit->setPlaceholderText(QCoreApplication::translate("MediaManager", "\350\257\267\350\276\223\345\205\245\345\205\263\351\224\256\345\255\227", nullptr));
        DateLEdit->setPlaceholderText(QString());
        SearchBtn->setText(QString());
        DateBtn->setText(QString());
        FileNameLab->setText(QCoreApplication::translate("MediaManager", "\346\226\207\344\273\266\345\220\215.\346\240\274\345\274\217", nullptr));
        ModifiedDateLab->setText(QCoreApplication::translate("MediaManager", "\344\277\256\346\224\271\346\227\245\346\234\237", nullptr));
        FounderLab->setText(QCoreApplication::translate("MediaManager", "\345\210\233\345\273\272\344\272\272", nullptr));
        FileSizeLab->setText(QCoreApplication::translate("MediaManager", "\345\244\247\345\260\217", nullptr));
        ProjectInfoLab->setText(QCoreApplication::translate("MediaManager", "\351\241\271\347\233\256\344\277\241\346\201\257", nullptr));
        OperateLab->setText(QCoreApplication::translate("MediaManager", "\346\223\215\344\275\234", nullptr));
        BgLab->setText(QString());
        AllDeleteBtn->setText(QCoreApplication::translate("MediaManager", "\346\211\271\351\207\217\345\210\240\351\231\244", nullptr));
        VideoSortWayCBox->setItemText(0, QCoreApplication::translate("MediaManager", "\346\227\266\351\227\264\346\255\243\345\272\217", nullptr));
        VideoSortWayCBox->setItemText(1, QCoreApplication::translate("MediaManager", "\346\227\266\351\227\264\345\200\222\345\272\217", nullptr));
        VideoSortWayCBox->setItemText(2, QCoreApplication::translate("MediaManager", "\351\246\226\345\255\227\346\257\215\346\255\243\345\272\217", nullptr));
        VideoSortWayCBox->setItemText(3, QCoreApplication::translate("MediaManager", "\351\246\226\345\255\227\346\257\215\345\200\222\345\272\217", nullptr));

        (void)MediaManager;
    } // retranslateUi

};

namespace Ui {
    class MediaManager: public Ui_MediaManager {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MEDIAMANAGER_H
