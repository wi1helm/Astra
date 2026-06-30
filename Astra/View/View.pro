QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17 staticlib

TEMPLATE = lib
DEFINES += VIEW_LIBRARY
# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

TEMPLATE = lib
CONFIG += c++17 staticlib
TARGET = View

QT += core gui widgets sql quick qml quickwidgets quick3d charts

SOURCES += \
    widgets/admin/starmanagement.cpp \
    widgets/admin/usermanagement.cpp \
    widgets/buttons/favoritebutton.cpp \
    widgets/help/helpwidget.cpp \
    widgets/buttons/perspectivebutton.cpp \
    view.cpp \
    widgets/buttons/filterbutton.cpp \
    widgets/buttons/helpbutton.cpp \
    widgets/buttons/homebutton.cpp \
    widgets/buttons/userbutton.cpp \
    widgets/filter/filterwidget.cpp \
    widgets/loading/loading.cpp \
    widgets/middle.cpp \
    widgets/search/results.cpp \
    widgets/search/searchbar.cpp \
    widgets/starsidebar.cpp \
    widgets/user/userwidget.cpp \
    widgets/admin/adminpanel.cpp \
    widgets/usersidebar.cpp \
    widgets/zoom/zoom.cpp \
    widgets/zoomslider.cpp

HEADERS += \
    widgets/admin/starmanagement.h \
    widgets/admin/usermanagement.h \
    widgets/buttons/favoritebutton.h \
    widgets/help/helpwidget.h \
    widgets/buttons/perspectivebutton.h \
    view.h \
    widgets/buttons/filterbutton.h \
    widgets/buttons/helpbutton.h \
    widgets/buttons/homebutton.h \
    widgets/buttons/userbutton.h \
    widgets/buttons/perspectivebutton.h \
    widgets/loading/loading.h \
    widgets/middle.h \
    widgets/search/results.h \
    widgets/starsidebar.h \
    widgets/user/userwidget.h \
    widgets/filter/filterwidget.h \
    widgets/search/searchbar.h \
    widgets/admin/adminpanel.h \
    widgets/usersidebar.h \
    widgets/zoom/zoom.h \
    widgets/zoomslider.h

FORMS += \
    widgets/admin/starmanagement.ui \
    widgets/admin/usermanagement.ui \
    widgets/help/helpwidget.ui \
    widgets/search/results.ui \
    widgets/search/searchbar.ui \
    widgets/user/userwidget.ui \
    widgets/filter/filterwidget.ui \
    widgets/admin/adminpanel.ui \
    widgets/zoom/zoom.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

SUBDIRS += \

win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../Galaxy/release/ -lGalaxy
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../Galaxy/debug/ -lGalaxy
else:unix: LIBS += -L$$OUT_PWD/../Galaxy/ -lGalaxy

INCLUDEPATH += $$PWD/../Galaxy
DEPENDPATH += $$PWD/../Galaxy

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
