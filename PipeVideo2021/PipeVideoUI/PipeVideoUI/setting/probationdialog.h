#ifndef PROBATIONDIALOG_H
#define PROBATIONDIALOG_H

#include <QDialog>

namespace Ui {
class ProbationDialog;
}

class ProbationDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ProbationDialog(QString code,QString endtime,bool isdark,QWidget *parent = nullptr);
    ~ProbationDialog();
private:
    QString GetCpuSeries();
    void InitUI();
    //32进制转为10进制
    qint64 StrToNum(QString str);
protected:
    bool eventFilter(QObject* object, QEvent* event);
public slots:
    void on_CancelBtn_clicked();
    void on_SaveBtn_clicked();
    void on_lineEdit1_textChanged(const QString &arg1);
    void on_lineEdit2_textChanged(const QString &arg1);
    void on_lineEdit3_textChanged(const QString &arg1);
    void on_lineEdit1_2_textChanged(const QString &arg1);
    void on_lineEdit2_2_textChanged(const QString &arg1);
    void on_lineEdit3_2_textChanged(const QString &arg1);
signals:
    void SignalsLockOn(char * cableVal);
    void SignalsSaveCode(QString code,QString time);

private:
    Ui::ProbationDialog *ui;
    char m_CableCarVal[64];
    QString m_code; //验证码
    QString m_Endtime;
};

#endif // PROBATIONDIALOG_H
