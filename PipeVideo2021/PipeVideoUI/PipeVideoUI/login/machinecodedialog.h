#ifndef MACHINECODEDIALOG_H
#define MACHINECODEDIALOG_H

#include <QDialog>
#include "common.h"

namespace Ui {
class MachineCodeDialog;
}

class MachineCodeDialog : public QDialog
{
    Q_OBJECT

public:
    explicit MachineCodeDialog(QWidget *parent = nullptr);
    ~MachineCodeDialog();

private slots:
    void on_MachineBtn_clicked();
    void on_LoginBtn_clicked();
    void on_CloseBtn_clicked();

private:
    Ui::MachineCodeDialog *ui;
    QString m_MachineCode;
};

#endif // MACHINECODEDIALOG_H
