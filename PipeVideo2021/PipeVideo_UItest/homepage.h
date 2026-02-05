#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include <QDialog>

namespace Ui {
class HomePage;
}

class HomePage : public QDialog
{
    Q_OBJECT

public:
    explicit HomePage(QDialog *parent = nullptr);
    ~HomePage();

private slots:
    void on_PowerBtn_clicked();

    void on_OpenfileTopBtn_pressed();

    void on_OpenfileTopBtn_released();

    void on_OpenfileTopBtn_clicked();

private:
    Ui::HomePage *ui;
};

#endif // HOMEPAGE_H
