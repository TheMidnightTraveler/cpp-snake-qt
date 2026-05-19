QT += widgets
CONFIG += c++20
TARGET = desktop
SOURCES += main.cpp game_widget.cpp main_window.cpp side_panel.cpp snake_game.cpp tetris_game.cpp
HEADERS += game_widget.h main_window.h side_panel.h game_interface.h snake_game.h tetris_game.h
INCLUDEPATH += ../../include ../../brick_game/snake
LIBS += -L../../ -lsnake

SOURCES += ../../brick_game/tetris/api.c ../../brick_game/tetris/backend.c

DESTDIR = ../../build