#-------------------------------------------------
#
# Project created by QtCreator 2015-05-21T11:57:04
#
#-------------------------------------------------

QT       += core gui sql network printsupport webview

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = QtKiosk
TEMPLATE = app

CONFIG(debug,debug|release) {
        DESTDIR = ../QtKioskBuild/debug
        DEFINES += Q_DEBUG
}else{
        DESTDIR = ../QtKioskBuild/release
        DEFINES += Q_RELEASE
}


SOURCES += main.cpp\
        mainwindow.cpp \
    tableguisql.cpp \
    tools/common.cpp \
    tools/commongui.cpp \
    tools/csv.cpp \
    tools/sql.cpp \
    formlogin.cpp \
    formnumpad.cpp \
    buttonkbd.cpp \
    keyboard.cpp \
    formqwerty.cpp \
    messagebox.cpp \
    formtasks.cpp \
    sqltools.cpp \
    formscreen.cpp \
    timer.cpp \
    formmenu.cpp \
    widgetchecklist.cpp \
    formpreparation.cpp \
    widgetitt.cpp \
    formproduction.cpp \
    widgetproduction.cpp \
    lineedit.cpp \
    forminterrupt.cpp \
    formpopupimages.cpp \
    widgetend.cpp \
    globals.cpp

HEADERS  += mainwindow.h \
    tableguisql.h \
    tools/common.h \
    tools/commongui.h \
    tools/csv.h \
    tools/sql.h \
    tools.h \
    formlogin.h \
    globals.h \
    formnumpad.h \
    buttonkbd.h \
    keyboard.h \
    formqwerty.h \
    messagebox.h \
    formtasks.h \
    sqltools.h \
    formscreen.h \
    timer.h \
    formmenu.h \
    widgetchecklist.h \
    formpreparation.h \
    widgetitt.h \
    formproduction.h \
    widgetproduction.h \
    lineedit.h \
    forminterrupt.h \
    formpopupimages.h \
    widgetend.h \
    crash_linux.h

FORMS    += mainwindow.ui \
    formlogin.ui \
    formnumpad.ui \
    formqwerty.ui \
    messagebox.ui \
    formtasks.ui \
    formmenu.ui \
    widgetchecklist.ui \
    formpreparation.ui \
    widgetitt.ui \
    formproduction.ui \
    widgetproduction.ui \
    forminterrupt.ui \
    formpopupimages.ui \
    widgetend.ui

RESOURCES += \
    resources.qrc

DISTFILES += \
    etc/settings.ini \
    etc/style.css \
    etc/orangepi.readme.txt \
    etc/orangepi.readme.txt \
    etc/files.txt
