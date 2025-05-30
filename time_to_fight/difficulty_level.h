#ifndef DIFFICULTY_LEVEL_H
#define DIFFICULTY_LEVEL_H

enum class Difficulty {
    Easy,
    Normal,
    Hard
};

struct DifficultySettings {
    int enemyCount;
    int enemyHp;
    int enemyDamage;
    int enemyRange;
};

class Difficulty_level {
public:
    Difficulty_level();

    static DifficultySettings getSettings(Difficulty level);
};

#endif // DIFFICULTY_LEVEL_H
