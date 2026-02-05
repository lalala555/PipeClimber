#ifndef FORMLOCALSETTING_H
#define FORMLOCALSETTING_H

#include <QDialog>
#include "ui_FormLocalSetting.h"

class FormLocalSetting : public QDialog
{
    Q_OBJECT

public:
    FormLocalSetting(QWidget *parent = 0);
    ~FormLocalSetting();

private slots:
    void slotOnBtnBrowse();
    void slotOnBtnSave();
    void slotOnBtnCancel();

private:
    Ui::FormLocalSetting ui;
};

#endif // FORMLOCALSETTING_H
