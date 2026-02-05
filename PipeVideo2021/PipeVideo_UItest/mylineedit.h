#ifndef MYLINEEDIT_H
#define MYLINEEDIT_H

#include <QLineEdit>

class MyLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    explicit MyLineEdit(QWidget *parent = 0);
    ~MyLineEdit();

protected:
    //void mousePressEvent(QMouseEvent *e);
    void focusInEvent(QFocusEvent *fe);
    void focusOutEvent(QFocusEvent *fe);
};

#endif // MYLINEEDIT_H
