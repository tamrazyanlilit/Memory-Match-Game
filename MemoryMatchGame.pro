TEMPLATE = app
TARGET = MemoryMatchGame
QT = core gui widgets

HEADERS += \
    gameStyle.h \
    memoryGame.h

SOURCES += \
    gameStyle.cpp \
    main.cpp \
    memoryGame.cpp

DISTFILES += \
    images/lose.png \
    images/win.png

RESOURCES += \
    resources.qrc
