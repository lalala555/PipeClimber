#include "mediaitem.h"
#include "ui_mediaitem.h"
#include "common.h"
#include <QDebug>

mediaItem::mediaItem(int p_Row, bool isVideo, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::mediaItem)
{
    ui->setupUi(this);
    LoadStyleSheet(this, ":/uistyle/media/item.qss");
    m_Row = p_Row;
    m_Selected = false;
    m_isVideo = isVideo;
    m_Checked = false;
    m_Pixmap = nullptr;
    ui->EditBtn->setVisible(false);
    ui->MoreBtn->setVisible(false);
}

mediaItem::~mediaItem()
{
    delete ui;
}

void mediaItem::SetValue(const QPixmap* p_Image, QString p_Filename, QDateTime p_Date, QString p_Founder, QString p_Info, qint64 p_Size)
{
    QString fileSize;
    m_FileName = p_Filename;
    ui->ImageLab->setPixmap(*p_Image);
    ui->ImageLab->setScaledContents(true);
    ui->ItemNameLab->setText(m_FileName);
    ui->DateLab->setText(p_Date.toString("yyyy-MM-dd hh:mm:ss"));
    ui->FounderLab->setText(p_Founder);
    ui->ProjectInfoLab->setText(p_Info);
    if(m_isVideo)
    {
        fileSize = QString::number(p_Size / 1024.0 / 1024.0, 'f', 2);
        fileSize += "MB";
    }
    else
    {
        fileSize = QString::number(p_Size / 1024);
        fileSize += "KB";
    }
    ui->FileSizeLab->setText(fileSize);
    ui->ItemNameLab->setToolTip(ui->ItemNameLab->text());
    ui->ProjectInfoLab->setToolTip(ui->ProjectInfoLab->text());
}

void mediaItem::SetValue(QPixmap p_Image, const QString p_Filename, QDateTime p_Date, QString p_Founder, QString p_Info, qint64 p_Size)
{
    QString fileSize;
    m_FileName = p_Filename;
    ui->ImageLab->setPixmap(p_Image);
    ui->ImageLab->setScaledContents(true);
    ui->ItemNameLab->setText(m_FileName);
    ui->DateLab->setText(p_Date.toString("yyyy-MM-dd hh:mm:ss"));
    ui->FounderLab->setText(p_Founder);
    ui->ProjectInfoLab->setText(p_Info);
    if(m_isVideo)
    {
        fileSize = QString::number(p_Size / 1024.0 / 1024.0, 'f', 2);
        fileSize += "MB";
    }
    else
    {
        fileSize = QString::number(p_Size / 1024);
        fileSize += "KB";
    }
    ui->FileSizeLab->setText(fileSize);
    ui->ItemNameLab->setToolTip(ui->ItemNameLab->text());
    ui->ProjectInfoLab->setToolTip(ui->ProjectInfoLab->text());
}

void mediaItem::SetRow(int p_row)
{
    m_Row = p_row;
}

QString mediaItem::GetFilename()
{
    return m_FileName;
}

bool mediaItem::GetCheckBoxState()
{
    return m_Checked;
}

void mediaItem::ChangeStyle(bool p_Change)
{
    if(p_Change)
    {
       LoadStyleSheet(this, ":/uistyle/media/itemselected.qss");
    }
    else
    {
       LoadStyleSheet(this, ":/uistyle/media/item.qss");
    }
}

//void mediaItem::mousePressEvent(QMouseEvent *event)
//{
//    qDebug()<< " mouse pressed " << m_Row;
//    QWidget::mousePressEvent(event);
//}

void mediaItem::SlotRowChanged(int p_Row)
{
    if(p_Row == m_Row)
    {
        m_Selected = true;
        ChangeStyle(m_Selected);
    }
    else
    {
        if(m_Selected == true)
        {
            ChangeStyle(false);
        }
        m_Selected = false;
    }
}

void mediaItem::SlotChecked(bool p_Checked)
{
    ui->HeadCBox->setChecked(p_Checked);
    m_Checked = p_Checked;
}

void mediaItem::SlotRowUpdate(int *p_Row, int p_len)
{
    for(int i = 0; i < p_len; i++)
    {
        if(m_Row > p_Row[i])
            m_Row--;
    }
}

void mediaItem::on_DeleteBtn_clicked()
{
    emit SigButtonOn(m_Row, DELETEBTN, m_FileName);
}

void mediaItem::on_EditBtn_clicked()
{
    emit SigButtonOn(m_Row, EDITBTN, m_FileName);
}

void mediaItem::on_CheckBtn_clicked()
{
    emit SigButtonOn(m_Row, CHECKBTN, m_FileName);
}

void mediaItem::on_HeadCBox_stateChanged(int arg1)
{
    if(arg1 == Qt::Checked)
        m_Checked = true;
    else if(arg1 == Qt::Unchecked)
        m_Checked = false;
   // emit SigButtonOn(m_Row, 0, m_FileName);
}
