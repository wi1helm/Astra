QT += core sql testlib
CONFIG += qt console warn_on testcase
CONFIG -= app_bundle

TEMPLATE = app
TARGET = databasetest

SOURCES += sqlitedatabasetest.cpp
HEADERS += idatabasetest.h

INCLUDEPATH += $$PWD/../../Controller
DEPENDPATH += $$PWD/../../Controller

win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../../Controller/release/ -lController
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../../Controller/debug/ -lController
else:unix: LIBS += -L$$OUT_PWD/../../Controller/ -lController
