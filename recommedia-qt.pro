QT += widgets

CONFIG += c++17 warn_on

TARGET = recommedia

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    film_engine.cpp \
    film_graph.cpp \
    recommendation_service.cpp \
    watch_history.cpp \
    watch_queue.cpp

HEADERS += \
    mainwindow.h \
    film_engine.h \
    film_graph.h \
    recommendation_service.h \
    watch_history.h \
    watch_queue.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
