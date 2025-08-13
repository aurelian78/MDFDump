TEMPLATE = app
CONFIG += console
QT -= gui
QT += sql

DESTDIR = ../../bin
CONFIG(debug, debug|release) {
    TARGET = mdfdumpd
} else {
    TARGET = mdfdump
}

SOURCES += \
    main.cpp

include(CsvLib/CsvWriter.pri)
include(mdfdump.pri)

RESOURCES += \
    queries.qrc
