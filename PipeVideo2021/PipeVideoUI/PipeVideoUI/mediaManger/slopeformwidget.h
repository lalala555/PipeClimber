#ifndef SLOPEFORMWIDGET_H
#define SLOPEFORMWIDGET_H
#include "SrodPlaybackDefine.pb.h"
#include "SrodPipeVideoDefine.pb.h"

#include <QDialog>
#include <QtCharts>

namespace Ui {
class SlopeFormWidget;
}

class SlopeFormWidget : public QDialog
{
    Q_OBJECT

public:
    explicit SlopeFormWidget(QString &Dbpath, QString &language,QWidget *parent = nullptr);
    ~SlopeFormWidget();
private:
    int ReadTask();
    void InitUI();
    int ReadSurPos();
    int Read();
    void DrawChart();
    void InitWidget();
    //一键修正功能
    void UpdateLine();
    //计算测量平均值
    double GetAvg();
    //导出pdf

    QString GetValues(QString text);
public slots:
    void on_lineEdit_5_returnPressed();
    void on_lineEdit_11_returnPressed();
    void on_SaveBtn_clicked();
    void on_AdjustBtn_clicked();
    void on_CancelBtn_clicked();

private:
    Ui::SlopeFormWidget *ui;
    QString m_Dbpath;
    QString m_Language;
    Srod::PipeVideo::Title m_TaskInfo;
    std::list<std::pair<double, double>> m_surposes;
    std::list<int> m_postimes;
    double m_xmax;
    QChart* m_chart;
    QValueAxis* axisX;
    QValueAxis* axisY;
    QLineSeries *lowseries;
    QLineSeries *highseries;
    QSplineSeries* seriesS; //折线序列
    QScatterSeries *series; //起伏点序列
    int m_slope;
    int m_limit;
    double m_xmin = 0.0;
};

#endif // SLOPEFORMWIDGET_H
