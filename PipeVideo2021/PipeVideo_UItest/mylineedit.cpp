#include "mylineedit.h"
#include "UIstyle.h"
#include <QDebug>

MyLineEdit::MyLineEdit(QWidget *parent) : QLineEdit(parent)
{

}

MyLineEdit::~MyLineEdit()
{

}

void MyLineEdit::focusInEvent(QFocusEvent *fe)
{
    qDebug()<<" lineedit focus in: ";
    this->setStyleSheet(USER_STYLE_FOCUS);
    QLineEdit::focusInEvent(fe);
}

void MyLineEdit::focusOutEvent(QFocusEvent *fe)
{
    qDebug()<<" lineedit focus out: ";
    this->setStyleSheet(USER_STYLE_NO_FOCUS);
    QLineEdit::focusOutEvent(fe);
}
