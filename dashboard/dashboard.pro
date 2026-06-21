QT       += core gui network multimedia
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
TARGET = dashboard
TEMPLATE = app
SOURCES += \
    main.cpp \
    mainwindow.cpp \
    networkclient.cpp \
    speedometer.cpp \
    rpmgauge.cpp \
    fuelgauge.cpp \
    tempgauge.cpp \
    turnindicator.cpp \
    warninglights.cpp \
    warningsoundsystem.cpp
HEADERS += \
    mainwindow.h \
    networkclient.h \
    speedometer.h \
    rpmgauge.h \
    fuelgauge.h \
    tempgauge.h \
    turnindicator.h \
    warninglights.h \
    warningsoundsystem.h

RESOURCES += images.qrc
