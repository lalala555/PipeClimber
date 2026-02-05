#ifndef FILEDIALOG_H
#define FILEDIALOG_H

#include <QDialog>

namespace Ui {
class FileDialog;
}

class FileDialog : public QDialog
{
    Q_OBJECT

public:
    explicit FileDialog(QWidget *parent = nullptr);
    ~FileDialog();

private slots:
    void on_CloseBtn_clicked();

    void on_CalendarBtn_clicked();

    void on_FileImageBtn_clicked();

private:
    Ui::FileDialog *ui;
};

#endif // FILEDIALOG_H
