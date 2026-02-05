#ifndef DEFECTFORM_H
#define DEFECTFORM_H

#include <QWidget>
#include "homepage/painterwidget.h"
#include <QMap>
#include "SrodPipeVideoDefine.pb.h"

namespace Ui {
class DefectForm;
}

class DefectForm : public QWidget
{
    Q_OBJECT

public:
    explicit DefectForm(QString p_standard, QWidget *parent = nullptr);
    ~DefectForm();
    void InitText(Srod::PipeVideo::Bug *p_bugInfo);
    void GetText(Srod::PipeVideo::Bug *p_bugInfo);
    void SetFileName(const QString &p_filename, const QString &p_filepath);
    void SetRecordInfo(const QString &p_pipeNo, const QString &p_distance, const QString &p_time);

protected:
    bool eventFilter(QObject* obj, QEvent* event);

private slots:
    void on_DefectremarkVal_textChanged();
    void on_NodefectBtn_stateChanged(int arg1);
    void on_MainlineBtn_clicked(bool checked);
    void on_ManholeBtn_clicked(bool checked);
    void on_LateralBtn_clicked(bool checked);

    void on_DefectgroupsCBox_currentIndexChanged(int index);
    void on_DefectcodeCBox_currentIndexChanged(int index);
    void on_SubcodeCBox_currentIndexChanged(const QString &arg1);

private:
    void InitData();

private:
    Ui::DefectForm *ui;

    PainterWidget* m_PosWidget;
    QList<const char*> m_DefectGroups;
    QList<const char*> m_DefectCode;
    QList<const char*> m_DefectCodeSimple;
    QList<const char*> m_DefectSubcode;
    QList<const char*> m_DefectSubcodeSimple;
};

#endif // DEFECTFORM_H
