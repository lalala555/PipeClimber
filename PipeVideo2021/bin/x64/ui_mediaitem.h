/********************************************************************************
** Form generated from reading UI file 'mediaitem.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MEDIAITEM_H
#define UI_MEDIAITEM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_mediaItem
{
public:
    QWidget *BgWidget;
    QLabel *ProjectInfoLab;
    QPushButton *MoreBtn;
    QLabel *ImageLab;
    QLabel *FileSizeLab;
    QPushButton *EditBtn;
    QPushButton *CheckBtn;
    QCheckBox *HeadCBox;
    QLabel *ItemNameLab;
    QPushButton *DeleteBtn;
    QLabel *FounderLab;
    QLabel *DateLab;

    void setupUi(QWidget *mediaItem)
    {
        if (mediaItem->objectName().isEmpty())
            mediaItem->setObjectName(QString::fromUtf8("mediaItem"));
        mediaItem->resize(1590, 60);
        mediaItem->setWindowTitle(QString::fromUtf8(""));
        mediaItem->setStyleSheet(QString::fromUtf8(""));
        BgWidget = new QWidget(mediaItem);
        BgWidget->setObjectName(QString::fromUtf8("BgWidget"));
        BgWidget->setGeometry(QRect(0, 2, 1590, 56));
        ProjectInfoLab = new QLabel(BgWidget);
        ProjectInfoLab->setObjectName(QString::fromUtf8("ProjectInfoLab"));
        ProjectInfoLab->setGeometry(QRect(910, 8, 250, 40));
        ProjectInfoLab->setText(QString::fromUtf8(""));
        ProjectInfoLab->setAlignment(Qt::AlignCenter);
        MoreBtn = new QPushButton(BgWidget);
        MoreBtn->setObjectName(QString::fromUtf8("MoreBtn"));
        MoreBtn->setGeometry(QRect(1450, 12, 100, 32));
        MoreBtn->setFocusPolicy(Qt::NoFocus);
        ImageLab = new QLabel(BgWidget);
        ImageLab->setObjectName(QString::fromUtf8("ImageLab"));
        ImageLab->setGeometry(QRect(90, 2, 52, 52));
        ImageLab->setText(QString::fromUtf8(""));
        FileSizeLab = new QLabel(BgWidget);
        FileSizeLab->setObjectName(QString::fromUtf8("FileSizeLab"));
        FileSizeLab->setGeometry(QRect(1160, 8, 100, 40));
        FileSizeLab->setText(QString::fromUtf8(""));
        FileSizeLab->setAlignment(Qt::AlignCenter);
        EditBtn = new QPushButton(BgWidget);
        EditBtn->setObjectName(QString::fromUtf8("EditBtn"));
        EditBtn->setGeometry(QRect(1350, 12, 32, 32));
        EditBtn->setFocusPolicy(Qt::NoFocus);
        EditBtn->setText(QString::fromUtf8(""));
        CheckBtn = new QPushButton(BgWidget);
        CheckBtn->setObjectName(QString::fromUtf8("CheckBtn"));
        CheckBtn->setGeometry(QRect(1400, 12, 32, 32));
        CheckBtn->setFocusPolicy(Qt::NoFocus);
        CheckBtn->setText(QString::fromUtf8(""));
        HeadCBox = new QCheckBox(BgWidget);
        HeadCBox->setObjectName(QString::fromUtf8("HeadCBox"));
        HeadCBox->setGeometry(QRect(30, 18, 20, 20));
        HeadCBox->setFocusPolicy(Qt::NoFocus);
        HeadCBox->setText(QString::fromUtf8(""));
        ItemNameLab = new QLabel(BgWidget);
        ItemNameLab->setObjectName(QString::fromUtf8("ItemNameLab"));
        ItemNameLab->setGeometry(QRect(190, 8, 400, 40));
        ItemNameLab->setText(QString::fromUtf8(""));
        ItemNameLab->setAlignment(Qt::AlignCenter);
        DeleteBtn = new QPushButton(BgWidget);
        DeleteBtn->setObjectName(QString::fromUtf8("DeleteBtn"));
        DeleteBtn->setGeometry(QRect(1300, 12, 32, 32));
        DeleteBtn->setFocusPolicy(Qt::NoFocus);
        DeleteBtn->setText(QString::fromUtf8(""));
        FounderLab = new QLabel(BgWidget);
        FounderLab->setObjectName(QString::fromUtf8("FounderLab"));
        FounderLab->setGeometry(QRect(790, 8, 120, 40));
        FounderLab->setText(QString::fromUtf8(""));
        FounderLab->setAlignment(Qt::AlignCenter);
        DateLab = new QLabel(BgWidget);
        DateLab->setObjectName(QString::fromUtf8("DateLab"));
        DateLab->setGeometry(QRect(590, 8, 200, 40));
        DateLab->setText(QString::fromUtf8(""));
        DateLab->setAlignment(Qt::AlignCenter);

        retranslateUi(mediaItem);

        QMetaObject::connectSlotsByName(mediaItem);
    } // setupUi

    void retranslateUi(QWidget *mediaItem)
    {
        MoreBtn->setText(QCoreApplication::translate("mediaItem", "\346\237\245\347\234\213\346\233\264\345\244\232", nullptr));
        (void)mediaItem;
    } // retranslateUi

};

namespace Ui {
    class mediaItem: public Ui_mediaItem {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MEDIAITEM_H
