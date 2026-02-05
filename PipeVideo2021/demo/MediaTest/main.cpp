#include "MediaTest.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MediaTest w;
    w.show();
    return a.exec();
}
