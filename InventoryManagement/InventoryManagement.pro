#-------------------------------------------------
#
# Project created by QtCreator 2025-12-01T01:37:31
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = InventoryManagement
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp \
    login.cpp \
    menu.cpp \
    startup.cpp \
    product.cpp \
    addproduct.cpp \
    viewproducts.cpp \
    searchproduct.cpp \
    updateproduct.cpp \
    deleteproduct.cpp \
    billing.cpp \
    previousbills.cpp

HEADERS  += mainwindow.h \
    login.h \
    menu.h \
    startup.h \
    product.h \
    addproduct.h \
    viewproducts.h \
    searchproduct.h \
    updateproduct.h \
    deleteproduct.h \
    billing.h \
    previousbills.h

FORMS    += mainwindow.ui \
    login.ui \
    menu.ui \
    startup.ui \
    product.ui \
    addproduct.ui \
    viewproducts.ui \
    searchproduct.ui \
    updateproduct.ui \
    deleteproduct.ui \
    billing.ui \
    previousbills.ui

DISTFILES += \
    products.txt
