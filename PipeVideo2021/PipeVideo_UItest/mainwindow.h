#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "QMouseEvent"


enum class ThemeType
{
    ENM_THEME_UNKNOW,
    ENM_THEME_LIGHT,
    ENM_THEME_DARK
};

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    int InitMainWindow();
    void ChangeTheme(ThemeType p_Theme);

protected:
    void mouseMoveEvent(QMouseEvent *e);
    void mousePressEvent(QMouseEvent *e);
    bool eventFilter(QObject *object, QEvent *event);

private slots:
    void on_RegisterBtn_clicked();
    void on_LoginBtn_clicked();
    void on_CloseBtn_clicked();
    void on_MiniBtn_clicked();
    void on_MaxBtn_clicked();

private:
    ThemeType m_Theme;
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
