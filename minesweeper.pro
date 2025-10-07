TARGET = minesweeper
TEMPLATE = app

CONFIG += c++latest strict_c++

QT += core widgets

INCLUDEPATH += .
INCLUDEPATH += include/

HEADERS += \
    include/gamefield.h \
    include/cell.h \
    include/gamewindow.h \
    include/difficultysettings.h \
    include/difficultydialog.h

SOURCES += \
    src/gamefield.cpp \
    src/cell.cpp \
    src/gamewindow.cpp \
    src/difficultydialog.cpp

RESOURCES += \
    resources.qrc

tests {
  TEMPLATE = app
  CONFIG += cmdline release
  CONFIG += console
  CONFIG += c++14
  QT += core gui widgets

  HEADERS +=
  SOURCES += \
    test/tests.cpp

  GTEST_INCLUDE = $$GTEST_ROOT/include
  GTEST_LIBPATH = $$GTEST_ROOT/lib

  INCLUDEPATH += $$GTEST_INCLUDE
  LIBS += -L$$GTEST_LIBPATH -lgtest
}

solution {
  CONFIG += qt release
  QT += gui

  HEADERS +=
  SOURCES += \
    src/main.cpp
}

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
