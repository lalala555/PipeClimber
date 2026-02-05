/********************************************************************************
** Form generated from reading UI file 'videobtn.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_VIDEOBTN_H
#define UI_VIDEOBTN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_VideoBtn
{
public:
    QLabel *ImageLab;
    QLabel *BgLab;
    QLabel *BgLab0;

    void setupUi(QWidget *VideoBtn)
    {
        if (VideoBtn->objectName().isEmpty())
            VideoBtn->setObjectName(QString::fromUtf8("VideoBtn"));
        VideoBtn->resize(52, 55);
        VideoBtn->setWindowTitle(QString::fromUtf8(""));
        VideoBtn->setStyleSheet(QString::fromUtf8(""));
        ImageLab = new QLabel(VideoBtn);
        ImageLab->setObjectName(QString::fromUtf8("ImageLab"));
        ImageLab->setGeometry(QRect(7, 7, 38, 38));
        ImageLab->setStyleSheet(QString::fromUtf8(""));
        BgLab = new QLabel(VideoBtn);
        BgLab->setObjectName(QString::fromUtf8("BgLab"));
        BgLab->setGeometry(QRect(2, 2, 49, 48));
        BgLab->setStyleSheet(QString::fromUtf8(""));
        BgLab0 = new QLabel(VideoBtn);
        BgLab0->setObjectName(QString::fromUtf8("BgLab0"));
        BgLab0->setGeometry(QRect(5, 5, 42, 50));
        BgLab0->setStyleSheet(QString::fromUtf8(""));
        BgLab->raise();
        BgLab0->raise();
        ImageLab->raise();

        retranslateUi(VideoBtn);

        QMetaObject::connectSlotsByName(VideoBtn);
    } // setupUi

    void retranslateUi(QWidget *VideoBtn)
    {
        ImageLab->setText(QString());
        BgLab->setText(QString());
        BgLab0->setText(QString());
        (void)VideoBtn;
    } // retranslateUi

};

namespace Ui {
    class VideoBtn: public Ui_VideoBtn {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_VIDEOBTN_H
