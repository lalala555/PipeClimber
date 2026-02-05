#ifndef PULLDIALOG_H
#define PULLDIALOG_H
#include "SrodPipeVideoApi.h"
#include"cablecarthread/cablecarthread.h"
#include <QLineEdit>

namespace Ui {
class PullDialog;
}

class PullDialog : public QWidget
{
    Q_OBJECT

public:
    explicit PullDialog(QWidget *parent = nullptr);
    ~PullDialog();
    void InitUI();
    void SetEle(int value1,int value2);
    void SetPull(QList<int> &valueList);
    void Clear();
private:
    void GetValue(uint16_t &value, uint8_t &value1, uint8_t &value2);
    void GetOther();
private slots:
    void on_pushButton_2_clicked();

    void on_pushButton_4_clicked();
    void on_pushButton_clicked();
    void on_pushButton_3_clicked();
private slots:
    void on_comboBox_currentTextChanged(const QString text);
    void on_comboBox_2_currentTextChanged(const QString text);

signals:
    void SigCmd(Srod::Device::CABLE_CAR_CTRL p_CmdType, char* p_Value, int p_Len);
    void SigQueryCmd(int type);

private:
    Ui::PullDialog *ui;
    char m_CableCarEle[64];
    QList<QLineEdit*> m_list;
    int bodyType = 0;
    int wheelDiameter = 0;
};

#endif // PULLDIALOG_H
