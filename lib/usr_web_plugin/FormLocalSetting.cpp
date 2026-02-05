#include "FormLocalSetting.h"
#include <QFileDialog>
#include "PluginLocalSetting.h"
#include "UsrWebPluginCommon.h"

FormLocalSetting::FormLocalSetting(QWidget *parent)
    : QDialog(parent)
{
    ui.setupUi(this);

    //QString qstrTitle(tr("本地设置"));
    //qstrTitle.toUtf8().data();
    //setWindowTitle(tr("本地设置"));

    ui.editSnapshotPath->setText(PluginLocalSetting::getInstance()->getSnapshotPath());
    if (PluginLocalSetting::getInstance()->getSnapshotOpenFlag())
    {
        ui.ckbSnapshotOpen->setCheckState(Qt::Checked);
    }
    else
        ui.ckbSnapshotOpen->setCheckState(Qt::Unchecked);

    connect(ui.btnBrowse, SIGNAL(clicked()), this, SLOT(slotOnBtnBrowse()));
    connect(ui.btnSave, SIGNAL(clicked()), this, SLOT(slotOnBtnSave()));
    connect(ui.btnCancel, SIGNAL(clicked()), this, SLOT(slotOnBtnCancel()));
}

FormLocalSetting::~FormLocalSetting()
{

}

void FormLocalSetting::slotOnBtnBrowse()
{
    QString qstrTitle = QString::fromLocal8Bit("选择抓拍存储路径");
    QFileDialog fileDialog(this, qstrTitle, PluginLocalSetting::getInstance()->getSnapshotPath());
    fileDialog.setFileMode(QFileDialog::DirectoryOnly);
    if (QDialog::Rejected == fileDialog.exec())
        return ;

    QString path = fileDialog.selectedFiles().at(0);
    ui.editSnapshotPath->setText(path);
}

void FormLocalSetting::slotOnBtnSave()
{
    QString path = ui.editSnapshotPath->text();
    PluginLocalSetting::getInstance()->setSnapshotPath(path.toAscii().data());

    PluginOutputDebug("%s %d ckbSnapshotOpen->checkState():%d", __FUNCTION__, __LINE__, ui.ckbSnapshotOpen->checkState());
    if (Qt::Unchecked == ui.ckbSnapshotOpen->checkState())
        PluginLocalSetting::getInstance()->setSnapshotOpenFlag(false);
    else
        PluginLocalSetting::getInstance()->setSnapshotOpenFlag(true);

    PluginLocalSetting::getInstance()->saveConfig();
    accept();
}
void FormLocalSetting::slotOnBtnCancel()
{
    reject();
}