QT += core gui widgets sql network serialport printsupport multimedia charts

CONFIG += c++17

# ================= OpenCV (désactivé temporairement pour éviter erreur Windows) =================
# Si tu veux l’activer après, donne moi ton chemin Windows OpenCV
# INCLUDEPATH += /usr/include/opencv4
# LIBS += -lopencv_core -lopencv_imgproc -lopencv_highgui -lopencv_objdetect -lopencv_face -lopencv_videoio -lopencv_imgcodecs

# ================= SOURCES =================
SOURCES += \
    ArchiveClient.cpp \
    arduino.cpp \
    arduinoscenariodialog.cpp \
    bateaux.cpp \
    connexion.cpp \
    #faceauthdialog.cpp \
    #faceenrolldialog.cpp \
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

# ================= HEADERS =================
HEADERS += \
    ArchiveClient.h \
    arduino.h \
    arduinoscenariodialog.h \
    bateaux.h \
    connexion.h \
    employees.h \
    #faceauthdialog.h \
    #faceenrolldialog.h \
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

# ================= FORMS =================
FORMS += \
    employees.ui

# ================= RESOURCES =================
RESOURCES += \
    resources.qrc

# ================= FILES =================
DISTFILES += \
    maritime-dark.qss

# ================= DEPLOY =================
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
