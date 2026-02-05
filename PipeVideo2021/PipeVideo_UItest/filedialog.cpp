#include "filedialog.h"
#include "ui_filedialog.h"
#include "QHBoxLayout"
#include "QCheckBox"
#include "photodialog.h"

FileDialog::FileDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::FileDialog)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    setFocus();
    ui->CalendarWidget->setVisible(false);

    ui->FileTableWidget->setColumnWidth(0, 50);
    ui->FileTableWidget->setRowHeight(0, 50);
    ui->FileTableWidget->setColumnWidth(1, 50);
    ui->FileTableWidget->setRowHeight(1, 50);
    ui->FileTableWidget->setColumnWidth(2, 430);
    ui->FileTableWidget->setRowHeight(2, 50);
    ui->FileTableWidget->setColumnWidth(3, 230);
    ui->FileTableWidget->setRowHeight(3, 50);
    ui->FileTableWidget->setColumnWidth(4, 100);
    ui->FileTableWidget->setRowHeight(4, 50);
    ui->FileTableWidget->setColumnWidth(5, 230);
    ui->FileTableWidget->setRowHeight(5, 50);
    ui->FileTableWidget->setColumnWidth(6, 100);
    ui->FileTableWidget->setRowHeight(6, 50);
    ui->FileTableWidget->setColumnWidth(7, 300);
    ui->FileTableWidget->setRowHeight(7, 50);
    ui->FileTableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->FileTableWidget->item(0, 2)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);

//    QTableWidgetItem* FileCheckBox = new QTableWidgetItem();
//    FileCheckBox->setCheckState(Qt::Unchecked);
//    FileCheckBox->setTextAlignment(Qt::AlignCenter);
//    ui->FileTableWidget->setItem(0, 1, FileCheckBox);
    //ui->FileTableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QWidget *CheckBoxCell = new QWidget(ui->FileTableWidget);
    QHBoxLayout *CheckBoxLayout = new QHBoxLayout(CheckBoxCell);
    QCheckBox *FileCheckBox = new QCheckBox(CheckBoxCell);
    QLabel* FileImageLabel = new QLabel();
    FileCheckBox->setChecked(false);
    FileCheckBox->setFocusPolicy(Qt::NoFocus);
    CheckBoxLayout->addWidget(FileCheckBox);
    CheckBoxLayout->setMargin(0);
    CheckBoxLayout->setAlignment(FileCheckBox, Qt::AlignCenter);
    CheckBoxLayout->setSpacing(0);
    CheckBoxCell->setLayout(CheckBoxLayout);
    ui->FileTableWidget->setCellWidget(0, 0, CheckBoxCell);
    QPixmap firstImage("D:\\records\\SHENZHEN_SROD_REPORT_TEST\\_W3~W4_20210901162454.jpg");

    FileImageLabel->setPixmap(firstImage.scaled(64, 36));
    FileImageLabel->setAlignment(Qt::AlignHCenter);
    //FileImageLabel->setFixedSize(800, 600);

    ui->FileTableWidget->setCellWidget(0, 1, FileImageLabel);
}

FileDialog::~FileDialog()
{
    delete ui;
}

void FileDialog::on_CloseBtn_clicked()
{
    close();
}

void FileDialog::on_CalendarBtn_clicked()
{
    ui->CalendarWidget->setVisible(true);
}

void FileDialog::on_FileImageBtn_clicked()
{
    PhotoDialog PhotoObj(this);
    PhotoObj.show();
    PhotoObj.exec();
}
