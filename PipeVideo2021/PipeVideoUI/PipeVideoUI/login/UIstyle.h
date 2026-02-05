#ifndef UISTYLE_H
#define UISTYLE_H

#include <QString>
#include <qstringliteral.h>

#define USER_STYLE_FOCUS        QStringLiteral("border-image: url(:/ImageResources/login/login-input-bg2.png);")
#define USER_STYLE_NO_FOCUS     QStringLiteral("border-image: url(:/ImageResources/login/login-input-bg1.png);")

#define LOGIN_MACHINECODE_PRESSED       QStringLiteral("#MachineCodeLabel{ font-size: 14px; font-family: Microsoft YaHei; font-weight: 400; text-decoration: underline; color: #1DB9E5;}")
#define LOGIN_MACHINECODE_RELEASE       QStringLiteral("#MachineCodeLabel{ font-size: 14px; font-family: Microsoft YaHei; font-weight: 400; text-decoration: underline; color: #343434;}")

#define LOGIN_LOSTPWD_PRESSED       QStringLiteral("#LostPwdLabel{font-size: 14px; font-family: Microsoft YaHei; font-weight: 400; color: #1DB9E5;}")
#define LOGIN_LOSTPWD_RELEASE       QStringLiteral("#LostPwdLabel{font-size: 14px; font-family: Microsoft YaHei; font-weight: 400; color: #343434;}")

#endif // UISTYLE_H
