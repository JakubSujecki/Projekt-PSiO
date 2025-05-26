TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        difficulty_level.cpp \
        game.cpp \
        game_object.cpp \
        main.cpp \
        map_loader.cpp \
        tile.cpp \
        unit.cpp

HEADERS += \
    difficulty_level.h \
    game.h \
    game_object.h \
    map_loader.h \
    tile.h \
    unit.h
