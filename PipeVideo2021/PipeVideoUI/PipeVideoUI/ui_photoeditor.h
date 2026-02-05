/********************************************************************************
** Form generated from reading UI file 'photoeditor.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PHOTOEDITOR_H
#define UI_PHOTOEDITOR_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_photoEditor
{
public:
    QLabel *DialogNameLab;
    QPushButton *CloseBtn;
    QWidget *BodyWidget;
    QLabel *DefStateBackupLab;
    QWidget *DefectWidget;
    QLabel *StatementLab;
    QLabel *FileNameLab;
    QLabel *FileStoreLab;
    QLabel *FileStore;
    QLabel *PipeNumLab;
    QLabel *DistanceLab;
    QLabel *TimeLab;
    QPushButton *FileNameEditBtn;
    QLabel *DefTypeLab;
    QLabel *DefLevelLab;
    QLabel *TimeStateLab;
    QLabel *DefLengthLab;
    QComboBox *DefLevelCBox;
    QLabel *DefLocaltionLab;
    QLabel *StartLocalLab;
    QLabel *EndLocalLab;
    QFrame *line;
    QFrame *line_2;
    QCheckBox *NoDefCBox;
    QCheckBox *StructuralDefCBox;
    QCheckBox *FuncDefCBox;
    QLineEdit *DefLengthValue;
    QComboBox *StartPosValue;
    QComboBox *StopPosValue;
    QLabel *PositionLab;
    QLineEdit *FileName;
    QComboBox *DefNameCBox;
    QLineEdit *PipeNum;
    QLineEdit *DistanceText;
    QLineEdit *TimeText;
    QComboBox *comboBox;
    QLabel *PhotoLab;
    QTextEdit *DefStateTextEdit;
    QGroupBox *groupBox;
    QPushButton *LaserPointerBtn;
    QPushButton *LineBtn;
    QPushButton *InsertLineBtn;
    QPushButton *SelectBtn;
    QPushButton *SquareBtn;
    QPushButton *DrawLineBtn;
    QPushButton *ArrowBtn;
    QPushButton *TextBtn;
    QPushButton *RevokeBtn;
    QPushButton *pushButton;
    QLabel *TitleLabel;
    QLabel *BottomLabel;
    QPushButton *CancelBtn;
    QPushButton *SaveBtn;

    void setupUi(QDialog *photoEditor)
    {
        if (photoEditor->objectName().isEmpty())
            photoEditor->setObjectName(QString::fromUtf8("photoEditor"));
        photoEditor->resize(1630, 941);
        photoEditor->setWindowTitle(QString::fromUtf8(""));
        photoEditor->setStyleSheet(QString::fromUtf8(""));
        DialogNameLab = new QLabel(photoEditor);
        DialogNameLab->setObjectName(QString::fromUtf8("DialogNameLab"));
        DialogNameLab->setGeometry(QRect(33, 13, 220, 48));
        CloseBtn = new QPushButton(photoEditor);
        CloseBtn->setObjectName(QString::fromUtf8("CloseBtn"));
        CloseBtn->setGeometry(QRect(1568, 17, 30, 30));
        CloseBtn->setFocusPolicy(Qt::NoFocus);
        CloseBtn->setText(QString::fromUtf8(""));
        BodyWidget = new QWidget(photoEditor);
        BodyWidget->setObjectName(QString::fromUtf8("BodyWidget"));
        BodyWidget->setGeometry(QRect(0, 64, 1630, 822));
        DefStateBackupLab = new QLabel(BodyWidget);
        DefStateBackupLab->setObjectName(QString::fromUtf8("DefStateBackupLab"));
        DefStateBackupLab->setGeometry(QRect(150, 640, 241, 22));
        DefectWidget = new QWidget(BodyWidget);
        DefectWidget->setObjectName(QString::fromUtf8("DefectWidget"));
        DefectWidget->setGeometry(QRect(1250, 10, 370, 780));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(DefectWidget->sizePolicy().hasHeightForWidth());
        DefectWidget->setSizePolicy(sizePolicy);
        DefectWidget->setStyleSheet(QString::fromUtf8(""));
        StatementLab = new QLabel(DefectWidget);
        StatementLab->setObjectName(QString::fromUtf8("StatementLab"));
        StatementLab->setGeometry(QRect(30, 20, 131, 21));
        FileNameLab = new QLabel(DefectWidget);
        FileNameLab->setObjectName(QString::fromUtf8("FileNameLab"));
        FileNameLab->setGeometry(QRect(30, 65, 150, 22));
        FileStoreLab = new QLabel(DefectWidget);
        FileStoreLab->setObjectName(QString::fromUtf8("FileStoreLab"));
        FileStoreLab->setGeometry(QRect(30, 130, 150, 22));
        FileStore = new QLabel(DefectWidget);
        FileStore->setObjectName(QString::fromUtf8("FileStore"));
        FileStore->setGeometry(QRect(30, 160, 300, 22));
        FileStore->setText(QString::fromUtf8(""));
        PipeNumLab = new QLabel(DefectWidget);
        PipeNumLab->setObjectName(QString::fromUtf8("PipeNumLab"));
        PipeNumLab->setGeometry(QRect(30, 195, 150, 22));
        DistanceLab = new QLabel(DefectWidget);
        DistanceLab->setObjectName(QString::fromUtf8("DistanceLab"));
        DistanceLab->setGeometry(QRect(30, 265, 100, 22));
        TimeLab = new QLabel(DefectWidget);
        TimeLab->setObjectName(QString::fromUtf8("TimeLab"));
        TimeLab->setGeometry(QRect(210, 265, 100, 22));
        FileNameEditBtn = new QPushButton(DefectWidget);
        FileNameEditBtn->setObjectName(QString::fromUtf8("FileNameEditBtn"));
        FileNameEditBtn->setGeometry(QRect(310, 60, 28, 28));
        FileNameEditBtn->setStyleSheet(QString::fromUtf8(""));
        FileNameEditBtn->setText(QString::fromUtf8(""));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/ImageResources/media/editicon-title.png"), QSize(), QIcon::Normal, QIcon::Off);
        FileNameEditBtn->setIcon(icon);
        FileNameEditBtn->setIconSize(QSize(20, 20));
        DefTypeLab = new QLabel(DefectWidget);
        DefTypeLab->setObjectName(QString::fromUtf8("DefTypeLab"));
        DefTypeLab->setGeometry(QRect(30, 346, 150, 16));
        DefLevelLab = new QLabel(DefectWidget);
        DefLevelLab->setObjectName(QString::fromUtf8("DefLevelLab"));
        DefLevelLab->setGeometry(QRect(10, 498, 100, 22));
        DefLevelLab->setAlignment(Qt::AlignCenter);
        TimeStateLab = new QLabel(DefectWidget);
        TimeStateLab->setObjectName(QString::fromUtf8("TimeStateLab"));
        TimeStateLab->setGeometry(QRect(10, 435, 100, 22));
        TimeStateLab->setAlignment(Qt::AlignCenter);
        DefLengthLab = new QLabel(DefectWidget);
        DefLengthLab->setObjectName(QString::fromUtf8("DefLengthLab"));
        DefLengthLab->setGeometry(QRect(10, 555, 100, 22));
        DefLengthLab->setAlignment(Qt::AlignCenter);
        DefLevelCBox = new QComboBox(DefectWidget);
        DefLevelCBox->setObjectName(QString::fromUtf8("DefLevelCBox"));
        DefLevelCBox->setGeometry(QRect(109, 490, 240, 38));
        DefLocaltionLab = new QLabel(DefectWidget);
        DefLocaltionLab->setObjectName(QString::fromUtf8("DefLocaltionLab"));
        DefLocaltionLab->setGeometry(QRect(20, 620, 221, 16));
        StartLocalLab = new QLabel(DefectWidget);
        StartLocalLab->setObjectName(QString::fromUtf8("StartLocalLab"));
        StartLocalLab->setGeometry(QRect(10, 665, 100, 22));
        StartLocalLab->setAlignment(Qt::AlignCenter);
        EndLocalLab = new QLabel(DefectWidget);
        EndLocalLab->setObjectName(QString::fromUtf8("EndLocalLab"));
        EndLocalLab->setGeometry(QRect(10, 718, 100, 22));
        EndLocalLab->setAlignment(Qt::AlignCenter);
        line = new QFrame(DefectWidget);
        line->setObjectName(QString::fromUtf8("line"));
        line->setGeometry(QRect(20, 50, 330, 5));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        line_2 = new QFrame(DefectWidget);
        line_2->setObjectName(QString::fromUtf8("line_2"));
        line_2->setGeometry(QRect(20, 330, 330, 5));
        line_2->setFrameShape(QFrame::HLine);
        line_2->setFrameShadow(QFrame::Sunken);
        NoDefCBox = new QCheckBox(DefectWidget);
        NoDefCBox->setObjectName(QString::fromUtf8("NoDefCBox"));
        NoDefCBox->setGeometry(QRect(20, 380, 81, 22));
        StructuralDefCBox = new QCheckBox(DefectWidget);
        StructuralDefCBox->setObjectName(QString::fromUtf8("StructuralDefCBox"));
        StructuralDefCBox->setGeometry(QRect(120, 380, 111, 22));
        FuncDefCBox = new QCheckBox(DefectWidget);
        FuncDefCBox->setObjectName(QString::fromUtf8("FuncDefCBox"));
        FuncDefCBox->setGeometry(QRect(250, 380, 111, 22));
        DefLengthValue = new QLineEdit(DefectWidget);
        DefLengthValue->setObjectName(QString::fromUtf8("DefLengthValue"));
        DefLengthValue->setGeometry(QRect(109, 550, 121, 38));
        DefLengthValue->setMaxLength(20);
        StartPosValue = new QComboBox(DefectWidget);
        StartPosValue->addItem(QString::fromUtf8("00"));
        StartPosValue->addItem(QString::fromUtf8("01"));
        StartPosValue->addItem(QString::fromUtf8("02"));
        StartPosValue->addItem(QString::fromUtf8("03"));
        StartPosValue->addItem(QString::fromUtf8("04"));
        StartPosValue->addItem(QString::fromUtf8("05"));
        StartPosValue->addItem(QString::fromUtf8("06"));
        StartPosValue->addItem(QString::fromUtf8("07"));
        StartPosValue->addItem(QString::fromUtf8("08"));
        StartPosValue->addItem(QString::fromUtf8("09"));
        StartPosValue->addItem(QString::fromUtf8("10"));
        StartPosValue->addItem(QString::fromUtf8("11"));
        StartPosValue->addItem(QString::fromUtf8("12"));
        StartPosValue->setObjectName(QString::fromUtf8("StartPosValue"));
        StartPosValue->setGeometry(QRect(109, 660, 80, 38));
        StartPosValue->setCurrentText(QString::fromUtf8("00"));
        StopPosValue = new QComboBox(DefectWidget);
        StopPosValue->addItem(QString::fromUtf8("00"));
        StopPosValue->addItem(QString::fromUtf8("01"));
        StopPosValue->addItem(QString::fromUtf8("02"));
        StopPosValue->addItem(QString::fromUtf8("03"));
        StopPosValue->addItem(QString::fromUtf8("04"));
        StopPosValue->addItem(QString::fromUtf8("05"));
        StopPosValue->addItem(QString::fromUtf8("06"));
        StopPosValue->addItem(QString::fromUtf8("07"));
        StopPosValue->addItem(QString::fromUtf8("08"));
        StopPosValue->addItem(QString::fromUtf8("09"));
        StopPosValue->addItem(QString::fromUtf8("10"));
        StopPosValue->addItem(QString::fromUtf8("11"));
        StopPosValue->addItem(QString::fromUtf8("12"));
        StopPosValue->setObjectName(QString::fromUtf8("StopPosValue"));
        StopPosValue->setGeometry(QRect(109, 710, 80, 38));
        StopPosValue->setCurrentText(QString::fromUtf8("00"));
        PositionLab = new QLabel(DefectWidget);
        PositionLab->setObjectName(QString::fromUtf8("PositionLab"));
        PositionLab->setGeometry(QRect(215, 615, 134, 140));
        PositionLab->setStyleSheet(QString::fromUtf8(""));
        FileName = new QLineEdit(DefectWidget);
        FileName->setObjectName(QString::fromUtf8("FileName"));
        FileName->setEnabled(true);
        FileName->setGeometry(QRect(30, 95, 321, 28));
        FileName->setFocusPolicy(Qt::NoFocus);
        FileName->setText(QString::fromUtf8(""));
        FileName->setReadOnly(true);
        DefNameCBox = new QComboBox(DefectWidget);
        DefNameCBox->setObjectName(QString::fromUtf8("DefNameCBox"));
        DefNameCBox->setGeometry(QRect(109, 427, 240, 38));
        PipeNum = new QLineEdit(DefectWidget);
        PipeNum->setObjectName(QString::fromUtf8("PipeNum"));
        PipeNum->setGeometry(QRect(30, 225, 281, 30));
        PipeNum->setText(QString::fromUtf8(""));
        PipeNum->setMaxLength(200);
        DistanceText = new QLineEdit(DefectWidget);
        DistanceText->setObjectName(QString::fromUtf8("DistanceText"));
        DistanceText->setGeometry(QRect(30, 293, 100, 30));
        DistanceText->setText(QString::fromUtf8(""));
        DistanceText->setMaxLength(50);
        TimeText = new QLineEdit(DefectWidget);
        TimeText->setObjectName(QString::fromUtf8("TimeText"));
        TimeText->setGeometry(QRect(210, 293, 100, 30));
        TimeText->setText(QString::fromUtf8(""));
        TimeText->setMaxLength(30);
        comboBox = new QComboBox(DefectWidget);
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->setObjectName(QString::fromUtf8("comboBox"));
        comboBox->setGeometry(QRect(240, 556, 95, 31));
        PhotoLab = new QLabel(BodyWidget);
        PhotoLab->setObjectName(QString::fromUtf8("PhotoLab"));
        PhotoLab->setGeometry(QRect(150, 20, 1088, 612));
        PhotoLab->setStyleSheet(QString::fromUtf8(""));
        DefStateTextEdit = new QTextEdit(BodyWidget);
        DefStateTextEdit->setObjectName(QString::fromUtf8("DefStateTextEdit"));
        DefStateTextEdit->setGeometry(QRect(150, 670, 1088, 120));
        groupBox = new QGroupBox(BodyWidget);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        groupBox->setGeometry(QRect(15, 20, 120, 612));
        groupBox->setStyleSheet(QString::fromUtf8(""));
        groupBox->setTitle(QString::fromUtf8(""));
        LaserPointerBtn = new QPushButton(groupBox);
        LaserPointerBtn->setObjectName(QString::fromUtf8("LaserPointerBtn"));
        LaserPointerBtn->setGeometry(QRect(40, 20, 40, 40));
        LaserPointerBtn->setText(QString::fromUtf8(""));
        LaserPointerBtn->setCheckable(true);
        LaserPointerBtn->setAutoExclusive(true);
        LineBtn = new QPushButton(groupBox);
        LineBtn->setObjectName(QString::fromUtf8("LineBtn"));
        LineBtn->setGeometry(QRect(42, 90, 35, 35));
        LineBtn->setText(QString::fromUtf8(""));
        LineBtn->setCheckable(true);
        LineBtn->setAutoExclusive(true);
        InsertLineBtn = new QPushButton(groupBox);
        InsertLineBtn->setObjectName(QString::fromUtf8("InsertLineBtn"));
        InsertLineBtn->setGeometry(QRect(42, 160, 35, 35));
        InsertLineBtn->setText(QString::fromUtf8(""));
        InsertLineBtn->setCheckable(false);
        InsertLineBtn->setAutoExclusive(false);
        SelectBtn = new QPushButton(groupBox);
        SelectBtn->setObjectName(QString::fromUtf8("SelectBtn"));
        SelectBtn->setGeometry(QRect(40, 230, 40, 40));
        sizePolicy.setHeightForWidth(SelectBtn->sizePolicy().hasHeightForWidth());
        SelectBtn->setSizePolicy(sizePolicy);
        SelectBtn->setMinimumSize(QSize(28, 28));
        SelectBtn->setText(QString::fromUtf8(""));
        SelectBtn->setIconSize(QSize(34, 34));
        SelectBtn->setCheckable(true);
        SelectBtn->setAutoExclusive(true);
        SquareBtn = new QPushButton(groupBox);
        SquareBtn->setObjectName(QString::fromUtf8("SquareBtn"));
        SquareBtn->setGeometry(QRect(40, 305, 40, 40));
        sizePolicy.setHeightForWidth(SquareBtn->sizePolicy().hasHeightForWidth());
        SquareBtn->setSizePolicy(sizePolicy);
        SquareBtn->setStyleSheet(QString::fromUtf8(""));
        SquareBtn->setText(QString::fromUtf8(""));
        SquareBtn->setIconSize(QSize(34, 34));
        SquareBtn->setCheckable(true);
        SquareBtn->setAutoExclusive(true);
        DrawLineBtn = new QPushButton(groupBox);
        DrawLineBtn->setObjectName(QString::fromUtf8("DrawLineBtn"));
        DrawLineBtn->setGeometry(QRect(40, 380, 40, 40));
        sizePolicy.setHeightForWidth(DrawLineBtn->sizePolicy().hasHeightForWidth());
        DrawLineBtn->setSizePolicy(sizePolicy);
        DrawLineBtn->setText(QString::fromUtf8(""));
        DrawLineBtn->setIconSize(QSize(34, 34));
        DrawLineBtn->setCheckable(true);
        DrawLineBtn->setAutoExclusive(true);
        ArrowBtn = new QPushButton(groupBox);
        ArrowBtn->setObjectName(QString::fromUtf8("ArrowBtn"));
        ArrowBtn->setGeometry(QRect(40, 450, 40, 40));
        sizePolicy.setHeightForWidth(ArrowBtn->sizePolicy().hasHeightForWidth());
        ArrowBtn->setSizePolicy(sizePolicy);
        ArrowBtn->setText(QString::fromUtf8(""));
        ArrowBtn->setIconSize(QSize(34, 34));
        ArrowBtn->setCheckable(true);
        ArrowBtn->setAutoExclusive(true);
        TextBtn = new QPushButton(groupBox);
        TextBtn->setObjectName(QString::fromUtf8("TextBtn"));
        TextBtn->setGeometry(QRect(40, 520, 40, 40));
        sizePolicy.setHeightForWidth(TextBtn->sizePolicy().hasHeightForWidth());
        TextBtn->setSizePolicy(sizePolicy);
        TextBtn->setText(QString::fromUtf8(""));
        TextBtn->setIconSize(QSize(34, 34));
        TextBtn->setCheckable(true);
        TextBtn->setAutoExclusive(true);
        RevokeBtn = new QPushButton(BodyWidget);
        RevokeBtn->setObjectName(QString::fromUtf8("RevokeBtn"));
        RevokeBtn->setGeometry(QRect(285, 580, 110, 30));
        pushButton = new QPushButton(BodyWidget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(160, 580, 110, 30));
        DefStateTextEdit->raise();
        DefStateBackupLab->raise();
        DefectWidget->raise();
        PhotoLab->raise();
        groupBox->raise();
        RevokeBtn->raise();
        pushButton->raise();
        TitleLabel = new QLabel(photoEditor);
        TitleLabel->setObjectName(QString::fromUtf8("TitleLabel"));
        TitleLabel->setGeometry(QRect(0, 0, 1630, 64));
        TitleLabel->setStyleSheet(QString::fromUtf8(""));
        BottomLabel = new QLabel(photoEditor);
        BottomLabel->setObjectName(QString::fromUtf8("BottomLabel"));
        BottomLabel->setGeometry(QRect(0, 886, 1630, 55));
        BottomLabel->setStyleSheet(QString::fromUtf8(""));
        CancelBtn = new QPushButton(photoEditor);
        CancelBtn->setObjectName(QString::fromUtf8("CancelBtn"));
        CancelBtn->setGeometry(QRect(700, 900, 110, 32));
        CancelBtn->setStyleSheet(QString::fromUtf8(""));
        SaveBtn = new QPushButton(photoEditor);
        SaveBtn->setObjectName(QString::fromUtf8("SaveBtn"));
        SaveBtn->setGeometry(QRect(900, 900, 110, 32));
        SaveBtn->setStyleSheet(QString::fromUtf8(""));
        TitleLabel->raise();
        DialogNameLab->raise();
        CloseBtn->raise();
        BodyWidget->raise();
        BottomLabel->raise();
        CancelBtn->raise();
        SaveBtn->raise();
#if QT_CONFIG(shortcut)
        PhotoLab->setBuddy(PhotoLab);
#endif // QT_CONFIG(shortcut)

        retranslateUi(photoEditor);

        QMetaObject::connectSlotsByName(photoEditor);
    } // setupUi

    void retranslateUi(QDialog *photoEditor)
    {
        DialogNameLab->setText(QCoreApplication::translate("photoEditor", "\345\233\276\347\211\207\347\274\226\350\276\221", nullptr));
        DefStateBackupLab->setText(QCoreApplication::translate("photoEditor", "\347\274\272\351\231\267\346\217\217\350\277\260\345\244\207\346\263\250\344\277\241\346\201\257", nullptr));
        StatementLab->setText(QCoreApplication::translate("photoEditor", "\347\274\272\351\231\267\346\217\217\350\277\260", nullptr));
        FileNameLab->setText(QCoreApplication::translate("photoEditor", "\346\226\207\344\273\266\345\220\215", nullptr));
        FileStoreLab->setText(QCoreApplication::translate("photoEditor", "\346\226\207\344\273\266\350\267\257\345\276\204", nullptr));
        PipeNumLab->setText(QCoreApplication::translate("photoEditor", "\347\256\241\346\256\265\345\217\267", nullptr));
        DistanceLab->setText(QCoreApplication::translate("photoEditor", "\350\267\235\347\246\273", nullptr));
        TimeLab->setText(QCoreApplication::translate("photoEditor", "\346\227\266\351\227\264", nullptr));
        DefTypeLab->setText(QCoreApplication::translate("photoEditor", "\347\274\272\351\231\267\347\261\273\345\236\213", nullptr));
        DefLevelLab->setText(QCoreApplication::translate("photoEditor", "\347\274\272\351\231\267\347\272\247\345\210\253", nullptr));
        TimeStateLab->setText(QCoreApplication::translate("photoEditor", "\347\274\272\351\231\267\345\220\215\347\247\260", nullptr));
        DefLengthLab->setText(QCoreApplication::translate("photoEditor", "\347\274\272\351\231\267\351\225\277\345\272\246", nullptr));
        DefLocaltionLab->setText(QCoreApplication::translate("photoEditor", "\347\274\272\351\231\267\344\275\215\347\275\256(\346\227\266\351\222\237\346\230\276\347\244\272)", nullptr));
        StartLocalLab->setText(QCoreApplication::translate("photoEditor", "\345\274\200\345\247\213\344\275\215\347\275\256", nullptr));
        EndLocalLab->setText(QCoreApplication::translate("photoEditor", "\347\273\223\346\235\237\344\275\215\347\275\256", nullptr));
        NoDefCBox->setText(QCoreApplication::translate("photoEditor", "\346\227\240\347\274\272\351\231\267", nullptr));
        StructuralDefCBox->setText(QCoreApplication::translate("photoEditor", "\347\273\223\346\236\204\346\200\247\347\274\272\351\231\267", nullptr));
        FuncDefCBox->setText(QCoreApplication::translate("photoEditor", "\345\212\237\350\203\275\346\200\247\347\274\272\351\231\267", nullptr));


        PositionLab->setText(QString());
        TimeText->setInputMask(QString());
        comboBox->setItemText(0, QCoreApplication::translate("photoEditor", "mm", nullptr));
        comboBox->setItemText(1, QCoreApplication::translate("photoEditor", "ft", nullptr));

        PhotoLab->setText(QString());
        RevokeBtn->setText(QCoreApplication::translate("photoEditor", "\346\222\244\351\224\200\346\240\207\345\256\232", nullptr));
        pushButton->setText(QCoreApplication::translate("photoEditor", "\346\222\244\351\224\200", nullptr));
        TitleLabel->setText(QString());
        BottomLabel->setText(QString());
        CancelBtn->setText(QCoreApplication::translate("photoEditor", "\345\217\226\346\266\210", nullptr));
        SaveBtn->setText(QCoreApplication::translate("photoEditor", "\344\277\235\345\255\230", nullptr));
        (void)photoEditor;
    } // retranslateUi

};

namespace Ui {
    class photoEditor: public Ui_photoEditor {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PHOTOEDITOR_H
