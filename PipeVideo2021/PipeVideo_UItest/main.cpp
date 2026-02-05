#include "mainwindow.h"
#include "homepage.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    //HomePage m_homepage;
    //m_homepage.show();
    //m_homepage.exec();
    //return 0;
    MainWindow w;
    w.show();
    return a.exec();
}
