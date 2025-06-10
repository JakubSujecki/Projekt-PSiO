#include "difficulty_level.h"

Difficulty_level::Difficulty_level() {}
//zmiana hp, zasięgu oraz ilości enemy zgodnie z poziomem trudności
DifficultySettings Difficulty_level::getSettings(Difficulty level) {
    switch (level) {
    case Difficulty::Easy:
        return {2, 70, 10, 1};
    case Difficulty::Normal:
        return {3, 100, 20, 1};
    case Difficulty::Hard:
        return {4, 120, 30, 2};
    default:
        return {3, 100, 10, 1};
    }
}
