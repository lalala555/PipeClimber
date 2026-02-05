#ifndef WARNINGWIDGET_H
#define WARNINGWIDGET_H

#include <QDialog>

namespace Ui {
class WarningDialog;
}

class WarningDialog : public QDialog
{
    Q_OBJECT

public:
    explicit WarningDialog(QWidget *parent = nullptr);
    ~WarningDialog();

    void SetTitle(QString p_text);
    void SetBody(QString p_text);
    void setBtnName(QString p_text);

private slots:
    void on_CancelBtn_clicked();

    void on_OkBtn_clicked();

private:
    Ui::WarningDialog *ui;
};

#endif // WARNINGWIDGET_H
