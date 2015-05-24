#-------------------------------------------------
#
# Project created by QtCreator 2015-05-21T11:57:04
#
#-------------------------------------------------

QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = QtKiosk
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp \
    tableguisql.cpp \
    tools/common.cpp \
    tools/commongui.cpp \
    tools/csv.cpp \
    tools/sql.cpp \
    formlogin.cpp

HEADERS  += mainwindow.h \
    tableguisql.h \
    tools/common.h \
    tools/commongui.h \
    tools/csv.h \
    tools/sql.h \
    tools.h \
    formlogin.h \
    globals.h

FORMS    += mainwindow.ui \
    formlogin.ui

RESOURCES += \
    resources.qrc

DISTFILES += \
    etc/init.sql \
    etc/settings.ini
