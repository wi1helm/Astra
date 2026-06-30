QT += testlib
QT += gui widgets
CONFIG += qt warn_on depend_includepath testcase

TEMPLATE = app

SOURCES +=  tst_testwidgetui.cpp

win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../View/release/ -lView
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../View/debug/ -lView
else:unix: LIBS += -L$$OUT_PWD/../View/ -lView

INCLUDEPATH += $$PWD/../View
DEPENDPATH += $$PWD/../View

win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../View/release/libView.a
else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../View/debug/libView.a
else:win32:!win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../View/release/View.lib
else:win32:!win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../View/debug/View.lib
else:unix: PRE_TARGETDEPS += $$OUT_PWD/../View/libView.a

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
