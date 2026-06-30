#android|ios|tvos|winrt {
#    warning( "This example is not supported for android, ios, tvos, or winrt." )
#}

#!include( ../examples.pri ) {
#    error( "Couldn't find the examples.pri file!" )
#}

QT += core gui widgets sql quick qml quickwidgets quick3d

TEMPLATE = lib
TARGET = Galaxy

SOURCES += \
    galaxy.cpp \
    star/starinstancer.cpp

HEADERS += \
    galaxy.h \
    star/starinstancer.h





win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../Controller/release/ -lController
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../Controller/debug/ -lController
else:unix: LIBS += -L$$OUT_PWD/../Controller/ -lController

INCLUDEPATH += $$PWD/../Controller
DEPENDPATH += $$PWD/../Controller

win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Controller/release/libController.a
else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Controller/debug/libController.a
else:win32:!win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Controller/release/Controller.lib
else:win32:!win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Controller/debug/Controller.lib
else:unix: PRE_TARGETDEPS += $$OUT_PWD/../Controller/libController.a
