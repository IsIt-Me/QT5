QT += widgets

CONFIG += c++17 console
CONFIG -= app_bundle

TARGET = ShoppingList
TEMPLATE = app

SOURCES += \
    main.cpp \
    purchase_delegate.cpp \
    mainwindow.cpp

HEADERS += \
    purchase_delegate.h \
    mainwindow.h
