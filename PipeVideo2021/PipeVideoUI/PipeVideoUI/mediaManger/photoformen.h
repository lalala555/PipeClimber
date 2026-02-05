#ifndef PHOTOFORMEN_H
#define PHOTOFORMEN_H

#include <QWidget>
#include "SrodPipeVideoDefine.pb.h"

namespace Ui {
class PhotoFormEn;
}

class PhotoFormEn : public QWidget
{
    Q_OBJECT

public:
    explicit PhotoFormEn(QWidget *parent = nullptr);
    ~PhotoFormEn();
    void InitText(Srod::PipeVideo::Bug *p_bugInfo);
    void GetText(Srod::PipeVideo::Bug *p_bugInfo);

private slots:
    void on_RefValueEn_textChanged();
    void on_RemarksValEn_textChanged();

private:
    Ui::PhotoFormEn *ui;
};

#endif // PHOTOFORMEN_H
