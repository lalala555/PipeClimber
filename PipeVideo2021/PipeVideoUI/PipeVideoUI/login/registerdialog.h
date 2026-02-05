#ifndef REGISTERDIALOG_H
#define REGISTERDIALOG_H

#include <QDialog>
#include "common.h"
#include "SrodPipeVideoDefine.pb.h"

#define TYPE_REGISTER 11
#define TYPE_LOSTPWD  12

namespace Ui {
class RegisterDialog;
}

class RegisterDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RegisterDialog(uint8_t p_DialogType, Srod::PipeVideo::SYSTEM_THEME_TYPE p_theme, QWidget *parent = nullptr);
    ~RegisterDialog();

private slots:
    void on_VerifyBtn_clicked();
    void on_RegisterBtn_clicked();
    void on_CloseBtn_clicked();

private:
    void InitUI();

private:
    Ui::RegisterDialog *ui;
    Srod::PipeVideo::SYSTEM_THEME_TYPE m_Theme;
    uint8_t m_DialogType;
};

#endif // REGISTERDIALOG_H
