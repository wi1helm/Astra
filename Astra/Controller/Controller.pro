QT += core gui widgets sql quick qml quickwidgets quick3d

TEMPLATE = lib
TARGET = Controller

CONFIG += c++17 staticlib

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    controller.cpp \
    data/database/sqlitedatabase.cpp \
    data/dataset/databuilder.cpp \
    data/dataset/dataentry.cpp \
    data/dataset/dataset.cpp \
    data/dataset/defaultdatagenerator.cpp \
    data/reader/reader.cpp \
    data/database/encryption.cpp \
    data/starmanager.cpp \
    objects/body.cpp \
    objects/star.cpp \
    position/cartesianposition.cpp \
    position/equatorialposition.cpp \
    session/sessionmanager.cpp \
    session/account.cpp

HEADERS += \
    constants.h \
    controller.h \
    data/database/idatabase.h \
    data/database/sqlitedatabase.h \
    data/dataset/databuilder.h \
    data/dataset/dataentry.h \
    data/dataset/dataset.h \
    data/dataset/defaultdatagenerator.h \
    data/dataset/idatagenerator.h \
    data/reader/reader.h \
    data/database/encryption.h \
    data/starmanager.h \
    objects/body.h \
    objects/star.h \
    position/cartesianposition.h \
    position/equatorialposition.h \
    position/position.h \
    session/sessionmanager.h \
    session/account.h

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target
