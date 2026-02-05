#ifndef COMMON_H
#define COMMON_H

#define _Q(s) (QString::fromLocal8Bit(s))


#include <QString>
#include <QFile>
#include <QWidget>
#include <QMutex>
#include "SrodPipeVideoDefine.pb.h"
#include "SrodDeviceDefine.pb.h"


enum class UserType{
    USER_TYPE_UNKNOWN = 0,
    USER_TYPE_MASTER,
    USER_TYPE_USER,
    USER_TYPE_MACHINECODE
};

enum class UiTheme{
    ENM_THEME_UNKNOWN = 0,
    ENM_THEME_LIGHT,
    ENM_THEME_DARK
};

enum class CmdType{
    ENM_CMDTYPE_QUERY = 0,
    ENM_CMDTYPE_SET,
    ENM_CMDTYPE_CTRL
};

typedef struct{
    Srod::Device::CarAttributeParam TopPressure;
    Srod::Device::CarAttributeParam DownPressure;
    Srod::Device::CarAttributeParam LiftPressure;
    Srod::Device::CarAttributeParam PitchAngle;
    Srod::Device::CarAttributeParam RollAngle;
    Srod::Device::CarAttributeParam Height;
}CarCalibrating;

static bool LoadStyleSheet(QWidget* ins, QString qssPath)
{
    QFile qss(qssPath);
    if (qss.open(QFile::ReadOnly))
    {
        ins->setStyleSheet(qss.readAll());
        qss.close();
        return true;
    }
    return false;
}

template <class T>
class Singleton
{
public:
    static T* Instance()
    {
        static QMutex mutex;
        static QScopedPointer<T> inst;
        if (Q_UNLIKELY(!inst)) {
            mutex.lock();
            if (!inst) {
                inst.reset(new T);
            }
            mutex.unlock();
        }
        return inst.data();
    }
};
static QString GetStringTime(uint p_time)
{
    int nTime[3] = {0};
    nTime[0] = p_time / 3600;
    nTime[1] = (p_time % 3600) / 60;
    nTime[2] = p_time % 60;
    QString sTime[3] = {0};
    for(int i = 0; i < 3; i++)
    {
        if(nTime[i] <= 0)
            sTime[i] = "00";
        else if(nTime[i] >= 10)
            sTime[i] = QString::number(nTime[i]);
        else
            sTime[i] = "0" + QString::number(nTime[i]);
        sTime[i] += ":";
    }
    sTime[2].chop(1);
    return sTime[0] + sTime[1] + sTime[2];
}

//SettingDialog* g_SettingInst = Singleton<SettingDialog>::Instance();
#endif // COMMON_H
