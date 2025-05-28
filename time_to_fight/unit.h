#ifndef UNIT_H
#define UNIT_H
#pragma once
#include <SFML/Graphics.hpp>


class Unit : public sf::Sprite {
protected:
    int hp;
    int damage;
    int range;
    sf::Vector2i boardPosition;
    sf::Texture texture;
    sf::Vector2f targetPixelPosition;
    bool isMoving = false;
    int currentFrame = 0;
    float frameTime = 0.1f;
    float frameCounter = 0.f;
    int totalFrames = 4;
    int frameWidth = 32;
    int frameHeight = 32;

public:
    Unit();
    Unit(int hp,int damage,int range);
    virtual ~Unit();

    int getHp() const;
    void setHp(int newHp);

    int getDamage() const;
    void setDamage(int newDamage);

    int getRange() const;
    void setRange(int newRange);

    virtual void attack(Unit& target);

    bool isDead() const;

    void move(int dx, int dy, int mapWidth, int mapHeight, float skala_x, float skala_y);
    sf::Vector2i getBoardPosition() const;
    void setBoardPosition(sf::Vector2i pos, float skala_x, float skala_y);
    void update(float deltaTime);
    bool getIsMoving() const { return isMoving; }
    bool isSelected = false;
    void setSelected(bool selected) { isSelected = selected; }
    bool getSelected() const { return isSelected; }
    void setTotalFrames(int frames) { totalFrames = frames; }
     void setFrameSize(int width, int height) { frameWidth = width; frameHeight = height; }

};

#endif // UNIT_H
