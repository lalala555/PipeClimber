#ifndef CHECKWIDGETITEM_H
#define CHECKWIDGETITEM_H

#include <QWidget>

namespace Ui {
class CheckWidgetItem;
}

class CheckWidgetItem : public QWidget
{
    Q_OBJECT

public:
    explicit CheckWidgetItem(QWidget *parent = nullptr);
    ~CheckWidgetItem();

    void SetTitle(QString &text);

    void SetDescribe(QString &text);

private:
    Ui::CheckWidgetItem *ui;
};

#endif // CHECKWIDGETITEM_H
