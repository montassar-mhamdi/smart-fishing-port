QT       += core gui
QT       += sql
QT += network
QT += serialport
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
CONFIG += c++17
QT += core gui sql printsupport multimedia charts
# OpenCV configuration (for face recognition)
INCLUDEPATH += /usr/include/opencv4
LIBS += -lopencv_core -lopencv_imgproc -lopencv_highgui -lopencv_objdetect -lopencv_face -lopencv_videoio -lopencv_imgcodecs

SOURCES += \
    ArchiveClient.cpp \
    arduino.cpp \
    arduinoscenariodialog.cpp \
    bateaux.cpp \
    connexion.cpp \
    faceauthdialog.cpp \
    faceenrolldialog.cpp \
    finances.cpp \
    gpecheurs.cpp \
    historique.cpp \
    main.cpp \
    employees.cpp \
    produits.cpp \
    qrcodegen.cpp \
    quais.cpp \
    rapport.cpp \
    smsservice.cpp \
    statisticsdialog.cpp \
    weatheralertdialog.cpp

HEADERS += \
    ArchiveClient.h \
    arduino.h \
    arduinoscenariodialog.h \
    bateaux.h \
    connexion.h \
    employees.h \
    faceauthdialog.h \
    faceenrolldialog.h \
    finances.h \
    gpecheurs.h \
    historique.h \
    produits.h \
    qrcodegen.hpp \
    quais.h \
    rapport.h \
    smsservice.h \
    statisticsdialog.h \
    weatheralertdialog.h
FORMS += \
    employees.ui

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    maritime-dark.qss

RESOURCES += \
    resources.qrc
