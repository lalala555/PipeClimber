#include "machinecodedialog.h"
#include "ui_machinecodedialog.h"
#include "SrodPipeVideoApi.h"
#include "PBSerializer.h"
#include <QDebug>

MachineCodeDialog::MachineCodeDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MachineCodeDialog)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
    this->setAttribute(Qt::WA_TranslucentBackground, true);
    LoadStyleSheet(this, ":/uistyle/login/subpage.qss");
    on_MachineBtn_clicked();
}

MachineCodeDialog::~MachineCodeDialog()
{
    delete ui;
}

void MachineCodeDialog::on_MachineBtn_clicked()
{
    char buf[1024] = {0};
    int len = 1024;
    Srod::PipeVideo::UserList user;
    int nRet = SROD_PV_UserOperation((int)Srod::PipeVideo::RESOURCE_OP_QUERY, nullptr, 0, buf, &len);
    PBSerializer<Srod::PipeVideo::UserList>::ParseFromArray(user, buf, len);
    for(int i = 0; i < user.users_size(); i++)
    {
        std::string machinecode = user.users(i).user_type();
        if(machinecode == "ANONYMOUS_USER")
        {
            m_MachineCode = user.users(i).password().c_str();
            ui->MachineLEdit->setText(m_MachineCode);
            return;
        }
    }
}

void MachineCodeDialog::on_LoginBtn_clicked()
{
    if(SROD_PV_Login((char*)("ANONYMOUS_USER"),
                     (char*)(m_MachineCode.toStdString().c_str())) == 0)
    {
        done(QDialog::Accepted);
        close();
    }
}

void MachineCodeDialog::on_CloseBtn_clicked()
{
    done(QDialog::Rejected);
    close();
}
