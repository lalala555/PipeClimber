#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "QDebug"
#include "UIstyle.h"
#include "mylineedit.h"
#include "QStyle"
#include "homepage.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_Theme(ThemeType::ENM_THEME_UNKNOW)
{
    ui->setupUi(this);
    //this->setMouseTracking(true);
    //ui->centralwidget->setMouseTracking(true);
    //ui->UserLE->setMouseTracking(true);
    //this->setWindowFlag(Qt::CustomizeWindowHint);
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->statusBar()->hide();
    InitMainWindow();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::mouseMoveEvent(QMouseEvent *e)
{
//    qDebug()<<"e x: "<< e->x() <<"y: " << e->y();
//    if(ui->UserLE->hasFocus())
//        ui->UserLE->setStyleSheet(USER_STYLE_FOCUS);
//    else
//        ui->UserLE->setStyleSheet(USER_STYLE_NO_FOCUS);
}

void MainWindow::mousePressEvent(QMouseEvent *e)
{
//    if(ui->UserLE->hasFocus())
//        ui->UserLE->setStyleSheet(USER_STYLE_FOCUS);
//    else
    //        ui->UserLE->setStyleSheet(USER_STYLE_NO_FOCUS);
}

bool MainWindow::eventFilter(QObject *object, QEvent *event)
{
    switch(event->type())
    {
    case QEvent::HoverEnter:
    {
        if(object == ui->UserLE)
            ui->UserLE->setStyleSheet(USER_STYLE_FOCUS);
        else if(object == ui->PwdLE)
            ui->PwdLE->setStyleSheet(USER_STYLE_FOCUS);
        return true;
    }
    case QEvent::HoverLeave:
    {
        if(object == ui->UserLE)
            ui->UserLE->setStyleSheet(USER_STYLE_NO_FOCUS);
        else if(object == ui->PwdLE)
            ui->PwdLE->setStyleSheet(USER_STYLE_NO_FOCUS);
        return true;
    }
    case QEvent::MouseButtonPress:
    {
        if(object == ui->FpwdLabel)
            qDebug()<<" fpwd label is pressed ";
        if(object == ui->CodeLabel)
            qDebug()<<" code label is pressed ";
        return true;
    }
    }
    return QWidget::eventFilter(object, event);
}

int MainWindow::InitMainWindow()
{
    ui->UserLE->setAttribute(Qt::WA_Hover, true);
    ui->UserLE->installEventFilter(this);
    ui->PwdLE->setAttribute(Qt::WA_Hover, true);
    ui->PwdLE->installEventFilter(this);
    ui->CodeLabel->installEventFilter(this);
    ui->FpwdLabel->installEventFilter(this);

    m_Theme = ThemeType::ENM_THEME_LIGHT;
    ui->centralwidget->setProperty("Theme", "light");
    ui->LogLabel->setProperty("Theme", "light");
    ui->LoginWidget->setProperty("Theme", "light");
    ui->RegisterBtn->setProperty("Theme", "light");
    return 0;
}

void MainWindow::ChangeTheme(ThemeType p_Theme)
{
    QVariant theme = "light";
    if(p_Theme == ThemeType::ENM_THEME_LIGHT)
    {
        theme = "light";
    }
    else if(p_Theme == ThemeType::ENM_THEME_DARK)
    {
        theme = "dark";
    }
    ui->centralwidget->style()->unpolish(ui->centralwidget);
    ui->centralwidget->setProperty("Theme", theme);
    ui->centralwidget->style()->polish(ui->centralwidget);

    ui->LogLabel->style()->unpolish(ui->LogLabel);
    ui->LogLabel->setProperty("Theme", theme);
    ui->LogLabel->style()->polish(ui->LogLabel);

    ui->LoginWidget->style()->unpolish(ui->LoginWidget);
    ui->LoginWidget->setProperty("Theme", theme);
    ui->LoginWidget->style()->polish(ui->LoginWidget);

    ui->RegisterBtn->style()->unpolish(ui->RegisterBtn);
    ui->RegisterBtn->setProperty("Theme", theme);
    ui->RegisterBtn->style()->polish(ui->RegisterBtn);
    ui->centralwidget->update();
}

void MainWindow::on_RegisterBtn_clicked()
{

}

void MainWindow::on_LoginBtn_clicked()
{
    HomePage m_homepage;
    m_homepage.show();
    m_homepage.exec();
}

void MainWindow::on_CloseBtn_clicked()
{
    close();
}

void MainWindow::on_MiniBtn_clicked()
{
    this->showMinimized();
}

void MainWindow::on_MaxBtn_clicked()
{
    if( m_Theme == ThemeType::ENM_THEME_DARK)
    {
        m_Theme = ThemeType::ENM_THEME_LIGHT;
    }
    else
    {
        m_Theme = ThemeType::ENM_THEME_DARK;
    }
    ChangeTheme(m_Theme);
}
