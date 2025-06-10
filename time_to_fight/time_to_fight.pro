CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        archer.cpp \
        difficulty_level.cpp \
        enemy.cpp \
        game.cpp \
        knight.cpp \
        mage.cpp \
        main.cpp \
        map_loader.cpp \
        unit.cpp \
        button.cpp
        INCLUDEPATH += "C:/SFML-2.5.1/include"
        LIBS += -L"C:/SFML-2.5.1/lib"
        CONFIG(debug, debug|release){
          LIBS += -lsfml-audio-d -lsfml-graphics-d -lsfml-network-d -lsfml-system-d -lsfml-window-d
        } else {
            LIBS += -lsfml-audio -lsfml-graphics -lsfml-network -lsfml-system -lsfml-window
        }

HEADERS += \
    archer.h \
    difficulty_level.h \
    enemy.h \
    game.h \
    knight.h \
    mage.h \
    map_loader.h \
    unit.h \
    button.h
