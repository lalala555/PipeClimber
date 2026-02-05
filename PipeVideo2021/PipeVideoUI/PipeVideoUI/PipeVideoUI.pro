QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets axcontainer serialport concurrent printsupport qml charts

CONFIG += c++11
#QMAKE_CXXFLAGS_RELEASE = -Od -ZI -MD
#QMAKE_LFLAGS_RELEASE = /DEBUG

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

DEFINES += WIN32_LEAN_AND_MEAN



QMAKE_CXXFLAGS_RELEASE = $$QMAKE_CFLAGS_RELEASE_WITH_DEBUGINFO
QMAKE_LFLAGS_RELEASE = $$QMAKE_LFLAGS_RELEASE_WITH_DEBUGINFO


# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

TARGET = PipeClimber

TEMPLATE = app

RC_FILE += ./app.rc

SOURCES += \
    ../../common/proto/SrodCallBackType.pb.cc \
    ../../common/proto/SrodDeviceDefine.pb.cc \
    ../../common/proto/SrodError.pb.cc \
    ../../common/proto/SrodLicenseDefine.pb.cc \
    ../../common/proto/SrodMediaDefine.pb.cc \
    ../../common/proto/SrodPipeVideoDefine.pb.cc \
    ../../common/proto/SrodPlaybackDefine.pb.cc \
    cablecarthread/cablecarthread.cpp \
    camera/camerathread.cpp \
    carthread/carthread.cpp \
    checkitemdialog.cpp \
    checkwidgetitem.cpp \
    homepage/painterwidget.cpp \
    homepage/recordwidget.cpp \
    joystick/ctrlboxdialog.cpp \
    joystick/joystick.cpp \
    joystick/cjoystick.cpp \
    joystick/cjoystickio.cpp \
    joystick/joysticksettingdialog.cpp \
    joystick/srod7133cdialog.cpp \
    login/connectdialog.cpp \
    login/logindialog.cpp \
    login/machinecodedialog.cpp \
    login/registerdialog.cpp \
    main.cpp \
    mainwindow.cpp \
    mediaManger/bugitem.cpp \
    mediaManger/bugreportwidget.cpp \
    mediaManger/defectform.cpp \
    mediaManger/mediaitem.cpp \
    mediaManger/medialoadthread.cpp \
    mediaManger/myslider.cpp \
    mediaManger/paintreport.cpp \
    mediaManger/photoformen.cpp \
    mediaManger/playerdialog.cpp \
    mediaManger/playvideothread.cpp \
    mediaManger/reportloadthread.cpp \
    mediaManger/shape.cpp \
    mediaManger/slopeformwidget.cpp \
    mediaManger/texteditwidget.cpp \
    mediaManger/videobtn.cpp \
    powerdialog.cpp \
    ptzthread/ptzthread.cpp \
    remarkwidget.cpp \
    setting/label_scroll.cpp \
    setting/previewthread.cpp \
    setting/probationdialog.cpp \
    setting/pulldialog.cpp \
    setting/settingdialog.cpp \
    mediaManger/mediamanager.cpp \
    mediaManger/photoeditor.cpp \
    switchbutton.cpp \
    waitdialog.cpp \
    warndialog.cpp \
    warningdialog.cpp \
    wincan/wincandialog.cpp

HEADERS += \
    ../../common/proto/SrodCallBackType.pb.h \
    ../../common/proto/SrodDeviceDefine.pb.h \
    ../../common/proto/SrodError.pb.h \
    ../../common/proto/SrodLicenseDefine.pb.h \
    ../../common/proto/SrodMediaDefine.pb.h \
    ../../common/proto/SrodPipeVideoDefine.pb.h \
    ../../common/proto/SrodPlaybackDefine.pb.h \
    CustomTipBox.h \
    cablecarthread/cablecarthread.h \
    camera/CameraThread.h \
    carthread/carthread.h \
    checkitemdialog.h \
    checkwidgetitem.h \
    common.h \
    homepage.h \
    homepage/painterwidget.h \
    homepage/recordwidget.h \
    joystick/ctrlboxdialog.h \
    joystick/joystick.h \
    joystick/hidapi.h\
    joystick/cjoystick.h \
    joystick/cjoystickio.h \
    joystick/joystickbase.h \
    joystick/joysticksettingdialog.h \
    joystick/srod7133cdialog.h \
    login/UIstyle.h \
    login/connectdialog.h \
    login/logindialog.h \
    login/machinecodedialog.h \
    login/registerdialog.h \
    mainwindow.h \
    mediaManger/bugitem.h \
    mediaManger/bugreportwidget.h \
    mediaManger/defectform.h \
    mediaManger/mediaitem.h \
    mediaManger/medialoadthread.h \
    mediaManger/myslider.h \
    mediaManger/paintreport.h \
    mediaManger/photoformen.h \
    mediaManger/playerdialog.h \
    mediaManger/playvideothread.h \
    mediaManger/reportloadthread.h \
    mediaManger/shape.h \
    mediaManger/slopeformwidget.h \
    mediaManger/texteditwidget.h \
    mediaManger/videobtn.h \
    powerdialog.h \
    ptzthread/ptzthread.h \
    remarkwidget.h \
    setting/label_scroll.h \
    setting/previewthread.h \
    setting/probationdialog.h \
    setting/pulldialog.h \
    setting/settingdialog.h \
    mediaManger/mediamanager.h \
    mediaManger/photoeditor.h \
    switchbutton.h \
    waitdialog.h \
    warndialog.h \
    warningdialog.h \
    wincan/wincandialog.h

FORMS += \
    checkitemdialog.ui \
    checkwidgetitem.ui \
    homepage/recordwidget.ui \
    joystick/ctrlboxdialog.ui \
    joystick/joysticksettingdialog.ui \
    joystick/srod7133cdialog.ui \
    login/connectdialog.ui \
    login/logindialog.ui \
    login/machinecodedialog.ui \
    login/registerdialog.ui \
    mainwindow.ui \
    mediaManger/bugitem.ui \
    mediaManger/bugreportwidget.ui \
    mediaManger/defectform.ui \
    mediaManger/mediaitem.ui \
    mediaManger/paintreport.ui \
    mediaManger/photoformen.ui \
    mediaManger/playerdialog.ui \
    mediaManger/slopeformwidget.ui \
    mediaManger/texteditwidget.ui \
    mediaManger/videobtn.ui \
    powerdialog.ui \
    remarkwidget.ui \
    setting/probationdialog.ui \
    setting/pulldialog.ui \
    setting/settingdialog.ui \
    mediaManger/mediamanager.ui \
    mediaManger/photoeditor.ui \
    waitdialog.ui \
    warndialog.ui \
    warningdialog.ui \
    wincan/wincandialog.ui

TRANSLATIONS += PipeVideoUI_zh_CN.ts \
    PipeVideoUI_zh_HK.ts \
    PipeVideoUI_en.ts

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
#themedark.qrc \
#themelight.qrc

#DISTFILES += \
#    ../../common/proto/SrodCallBackType.proto \
#    ../../common/proto/SrodDeviceDefine.proto \
#    ../../common/proto/SrodError.proto \
#    ../../common/proto/SrodLicenseDefine.proto \
#    ../../common/proto/SrodMediaDefine.proto \
#    ../../common/proto/SrodPipeVideoDefine.proto \
#    ../../common/proto/SrodPlaybackDefine.proto \
#    ../../common/proto/protoc.bat

#DEFINES += PROTOBUF_USE_DLLS

win32:CONFIG(release, debug|release): {
#    LIBS += -L$$PWD/../../bin/x64/release/ -lPipeVideo
#    LIBS += -L$$PWD/../../bin/x64/release/ -lLicense
#    LIBS += -L$$PWD/../../bin/x64/release/ -lMediaPlayback
#    LIBS += -L$$PWD/../../bin/x64/release/ -lDevice
#    LIBS += -L$$PWD/../../../../third_lib/protobuf/3.20.0/win32_dll/ -llibprotobuf_md
#    LIBS += -L$$PWD/../../bin/x64/release/ -lSrodMedia
#    LIBS += -L$$PWD/../../bin/x64/release/ -lMediaPlayer
#    LIBS += -L$$PWD/../../bin/x64/release/ -lipc
#    LIBS += -lDbgHelp
#    QMAKE_CFLAGS_RELEASE += -MD
#    QMAKE_CXXFLAGS_RELEASE += -MD
    LIBS += -L$$PWD/../../bin/x64/Release/ -lPipeVideo
    LIBS += -L$$PWD/../../bin/x64/Release/ -lLicense
    LIBS += -L$$PWD/../../bin/x64/Release/ -lMediaPlayback
    LIBS += -L$$PWD/../../bin/x64/Release/ -lDevice
#    LIBS += -L$$PWD/../../../../third_lib/protobuf/3.20.0/win32_dll/ -llibprotobufd_mdd
#LIBS += -L$$PWD/../../../../third_lib/protobuf/3.20.0/win64_lib/ -llibprotobuf_mdd
    LIBS += -L$$PWD/../../bin/x64/Release/ -lSrodMedia
    LIBS += -L$$PWD/../../bin/x64/Release/ -lMediaPlayer
    LIBS += -L$$PWD/../../bin/x64/Release/ -lipc
    LIBS += -lDbgHelp
    LIBS += -L$$PWD/../../../../third_lib/limereport -llimereport
    LIBS += -L$$PWD/../../bin/x64/Release/ -lCamera
LIBS += -L$$PWD/debug/ -lhid
win32: LIBS += -L$$PWD/../../../../third_lib/protobuf/3.20.0/win64_lib/ -llibprotobuf

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../../../third_lib/protobuf/3.20.0/win64_lib/libprotobuf.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../../../third_lib/protobuf/3.20.0/win64_lib/libprotobuf.a

}
else:win32:CONFIG(debug, debug|release): {
    LIBS += -L$$PWD/../../bin/x64/Debug/ -lPipeVideo
    LIBS += -L$$PWD/../../bin/x64/Debug/ -lLicense
    LIBS += -L$$PWD/../../bin/x64/Debug/ -lMediaPlayback
    LIBS += -L$$PWD/../../bin/x64/Debug/ -lDevice
#    LIBS += -L$$PWD/../../../../third_lib/protobuf/3.20.0/win32_dll/ -llibprotobufd_mdd
    LIBS += -L$$PWD/../../bin/x64/Debug/ -lSrodMedia
    LIBS += -L$$PWD/../../bin/x64/Debug/ -lMediaPlayer
    LIBS += -L$$PWD/../../bin/x64/Debug/ -lipc
    LIBS += -lDbgHelp
    LIBS += -L$$PWD/../../../../third_lib/limereport -llimereportd
    LIBS += -L$$PWD/../../bin/x64/Debug/ -lCamera
LIBS += -L$$PWD/debug/ -lhid
    #QMAKE_CFLAGS_DEBUG += -MDd
    #QMAKE_CXXFLAGS_DEBUG += -MDd
win32: LIBS += -L$$PWD/../../../../third_lib/protobuf/3.20.0/win64_lib/ -llibprotobuf_mdd

win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../../../third_lib/protobuf/3.20.0/win64_lib/libprotobuf_mdd.lib
else:win32-g++: PRE_TARGETDEPS += $$PWD/../../../../third_lib/protobuf/3.20.0/win64_lib/libprotobuf_mdd.a

#win32: LIBS += -L$$PWD/'../../../../third_lib/Visual Leak Detector/lib/Win64/' -lvld

#INCLUDEPATH += $$PWD/'../../../../third_lib/Visual Leak Detector/include'
#DEPENDPATH += $$PWD/'../../../../third_lib/Visual Leak Detector/include'

   # LIBS +="D:\Qt\QT5.8.0\Tools\mingw530_32\i686-w64-mingw32\lib\libhid.a"
# 手柄
#LIBS += $$PWD/hidapi.dll\
       # "D:\Qt\QT5.8.0\Tools\mingw530_32\i686-w64-mingw32\lib\libhid.a"
#INCLUDEPATH += "D:\Qt\QT5.8.0\Tools\mingw530_32\i686-w64-mingw32\include"

}

win* {
QMAKE_CXXFLAGS_EXCEPTIONS_ON = /EHa
QMAKE_CXXFLAGS_STL_ON = /EHa
}

CONFIG += exception

INCLUDEPATH += $$PWD/../../include
DEPENDPATH += $$PWD/../../include

INCLUDEPATH += $$PWD/../../Camera_android
DEPENDPATH += $$PWD/../../Camera_android


INCLUDEPATH += $$PWD/../../common/proto
#INCLUDEPATH += $$PWD/../../common/socket

INCLUDEPATH += $$PWD/../../../../third_lib/protobuf/3.20.0/include
DEPENDPATH += $$PWD/../../../../third_lib/protobuf/3.20.0/include

INCLUDEPATH += $$PWD/../../common/utility

#程序执行时使用utf-8字符集
msvc:QMAKE_CXXFLAGS += -execution-charset:utf-8
#vc编译器识别源文件编码类型是utf-8
msvc:QMAKE_CXXFLAGS += -source-charset:utf-8
QMAKE_CXXFLAGS_WARN_ON += -wd4819

win32: LIBS += -L$$PWD/../../../../third_lib/hidapi/x64/ -lhidapi

INCLUDEPATH += $$PWD/../../../../third_lib/hidapi/include
DEPENDPATH += $$PWD/../../../../third_lib/hidapi/include
win32-g++: PRE_TARGETDEPS += $$PWD/../../../../third_lib/hidapi/x64/hidapi.lib

#win32: LIBS += -L$$PWD/../../../../third_lib/protobuf/3.20.0/win64_lib/ -llibprotobuf_mdd

#win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../../../third_lib/protobuf/3.20.0/win64_lib/libprotobuf_mdd.lib
#else:win32-g++: PRE_TARGETDEPS += $$PWD/../../../../third_lib/protobuf/3.20.0/win64_lib/libprotobuf_mdd.a

#win32: LIBS += -L$$PWD/../../../../third_lib/protobuf/3.20.0/win64_lib/ -llibprotobuf

#win32:!win32-g++: PRE_TARGETDEPS += $$PWD/../../../../third_lib/protobuf/3.20.0/win64_lib/libprotobuf.lib
#else:win32-g++: PRE_TARGETDEPS += $$PWD/../../../../third_lib/protobuf/3.20.0/win64_lib/libprotobuf.a


