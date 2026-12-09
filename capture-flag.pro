TEMPLATE = app
CONFIG += console c++20
CONFIG -= app_bundle
CONFIG -= qt

QMAKE_CC = clang
QMAKE_CXX = clang++
QMAKE_LINK = clang++
QMAKE_LINK_SHLIB = clang++

QMAKE_CXXFLAGS += -Wall -Wextra -pedantic

SOURCES += $$files(src/*.cpp)
HEADERS += $$files(src/*.h)
