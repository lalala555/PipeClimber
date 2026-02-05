#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include <QString>
#include <qstringliteral.h>

enum class LeftAreaBtn
{
    ENM_MEDIA_BTN = 0,
    ENM_SETTING_BTN,
    ENM_VIDEOSET_BTN,
    ENM_RECORD_BTN,
    ENM_SNAPSHOT_BTN,
    ENM_CAMREA_BTN
};

enum class BottomAreaBtn
{
    ENM_TURN90_BTN = 0,
    ENM_TURN360_BTN,
    ENM_DEFOG_BTN,
    ENM_LASER_BTN,
    ENM_LIFTUP_BTN,
    ENM_LIFTDOWN_BTN,
    ENM_FOCUS_BTN,
    ENM_LINE_BTN,
    ENM_GPS_BTN
};

#define BOTTOMAREA_ICON1_RELEASE    QStringLiteral(":/ImageResources/homepage/footleft-icon1-1.png")
#define BOTTOMAREA_ICON1_PRESSED    QStringLiteral(":/ImageResources/homepage/footleft-icon1-2.png")

#define LABEL_GEAR_FOCUS        QStringLiteral("border-image: url(:/ImageResources/homepage/gear-1.png);")
#define LABEL_GEAR_UNFOCUSED    QStringLiteral("border-image: url(:/ImageResources/homepage/gear-0.png);")
#endif // HOMEPAGE_H
