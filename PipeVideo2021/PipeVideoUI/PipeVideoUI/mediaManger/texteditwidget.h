#ifndef TEXTEDITWIDGET_H
#define TEXTEDITWIDGET_H

#include <QWidget>

namespace Ui {
class TextEditWidget;
}

class TextEditWidget : public QWidget
{
    Q_OBJECT

public:
    explicit TextEditWidget(QWidget *parent = nullptr);
    ~TextEditWidget();
    QString GetText();
    void clear();
    QFont GetFont();

public slots:
    void TextEditFinished();
signals:
    void TextFinished(QString text);
private:
    Ui::TextEditWidget *ui;
};

#endif // TEXTEDITWIDGET_H
