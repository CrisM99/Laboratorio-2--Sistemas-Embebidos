TEMPLATE = app
CONFIG += console
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
    bmp.c \
    imgops.c \
    kernels.c \
    main.c

HEADERS += \
    bmp.h \
    imgops.h \
    kernels.h

DISTFILES += \
    CMakeLists.txt
