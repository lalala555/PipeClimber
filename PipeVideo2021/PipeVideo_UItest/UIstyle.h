#ifndef UISTYLE_H
#define UISTYLE_H

#include <QString>
#include <qstringliteral.h>

#define USER_STYLE_FOCUS        QStringLiteral("border-image: url(:/resource/login/lightlogin-inputbg-user4.png);")
#define USER_STYLE_NO_FOCUS     QStringLiteral("border-image: url(:/resource/login/lightlogin-inputbg-user3.png);")




#define LIGHT_LOGIN_MAIN_STYLE      QStringLiteral("#centralwidget{border-image: url(:/resource/login/loginbg.png);}")
#define LIGHT_LOGIN_LOG_STYLE       QStringLiteral("border-image: url(:/resource/login/login-title.png);")
#define LIGHT_LOGIN_BG_STYLE        QStringLiteral("#LoginWidget{border-image: url(:/resource/login/login-boxbg.png);}")
#define LIGHT_LOGIN_REGISTER_STYLE  QStringLiteral("QPushButton{border-image: url(:/resource/login/login-btnbg2-1.png);\
background: rgba(202, 237, 250, 0.73);\
border: 1px solid #66D4FF;\
font-size: 16px;\
font-family: Microsoft YaHei;\
font-weight: 400;\
color: #757575;\
}\
QPushButton:pressed{\
border-image: url(:/resource/login/login-btnbg2-2.png);\
background: rgba(202, 237, 250, 0.73);\
border: 1px solid #66D4FF;\
font-size: 16px;\
font-family: Microsoft YaHei;\
font-weight: 400;\
color: #757575;\
}")


#define DARK_LOGIN_MAIN_STYLE       QStringLiteral("#centralwidget{border-image: url(:/resource/login_dark/loginbg.png);}")
#define DARK_LOGIN_LOG_STYLE        QStringLiteral("border-image: url(:/resource/login_dark/login-title.png);")
#define DARK_LOGIN_BG_STYLE         QStringLiteral("#LoginWidget{border-image: url(:/resource/login_dark/login-boxbg.png);}")
#define DARK_LOGIN_REGISTER_STYLE   QStringLiteral("QPushButton{border-image: url(:/resource/login_dark/login-btnbg2-1.png);\
background: rgba(202, 237, 250, 0.73);\
border: 1px solid #66D4FF;\
font-size: 16px;\
font-family: Microsoft YaHei;\
font-weight: 400;\
color: #757575;}\
QPushButton:pressed{border-image: url(:/resource/login_dark/login-btnbg2-2.png);\
background: rgba(202, 237, 250, 0.73);\
border: 1px solid #66D4FF;\
font-size: 16px;\
font-family: Microsoft YaHei;\
font-weight: 400;\
color: #757575;\
}")

#define DARK_HOMEPAGE_FILEBTN_STYLE       QStringLiteral("border-image: url(:/resource/homepage_dark/home-lefticon1-1.png);")
#define DARK_HOMEPAGE_FILEBTN_ON_STYLE       QStringLiteral("border-image: url(:/resource/homepage_dark/home-lefticon1-2.png);")



#endif // UISTYLE_H
