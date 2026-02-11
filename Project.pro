QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11
QT += sql printsupport charts network
win32: LIBS += -lwinhttp

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    client.cpp \
    commande.cpp \
    connection.cpp \
    main.cpp \
    mainwindow.cpp \

HEADERS += \
    client.h \
    commande.h \
    connection.h \
    mainwindow.h \

FORMS += \
    mainwindow.ui

# Copy OpenSSL DLLs to build folder so Qt SSL works (fixes "cannot call unresolved function" and makes SMS work)
win32: QMAKE_POST_LINK += cmd /c call $$shell_path($$PWD/copy_openssl.bat) $$shell_path($$[QT_INSTALL_BINS]) $$shell_path($$OUT_PWD)

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
