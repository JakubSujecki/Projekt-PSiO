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
    int owner = 0;
    bool hasMovedThisTurn = false;
    bool isDying = false;
    bool isDeadAnimFinished = false;
    sf::Texture deathTexture;
    int deathTotalFrames = 6;
    int deathCurrentFrame = 0;
    float deathFrameTime = 0.12f;
    float deathFrameCounter = 0.f;
    int deathFrameWidth = 32;
    int deathFrameHeight = 32;
    sf::Texture attackTexture;
    int attackTotalFrames = 0;
    int attackFrameWidth = 0;
    int attackFrameHeight = 0;
    float attackFrameTime = 0.10f;
    int attackCurrentFrame = 0;
    float attackFrameCounter = 0.f;
    bool isAttacking = false;
    bool isAttackAnimFinished = false;
    Unit* pendingAttackTarget = nullptr;

public:
    Unit();
    Unit(int hp,int damage,int range,int owner = 0);
    virtual ~Unit();

    int getHp() const;
    void setHp(int newHp);

    int getDamage() const;
    void setDamage(int newDamage);

    int getRange() const;
    void setRange(int newRange);
    bool isDead() const;

    bool isInRange(const Unit& target) const;
    virtual bool canAttack(const Unit& target) const;
    virtual void attack(Unit& target);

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

     int getOwner() const { return owner; }
     void setHasMovedThisTurn(bool moved) { hasMovedThisTurn = moved; }
     bool getHasMovedThisTurn() const { return hasMovedThisTurn; }

     virtual void die();
     bool getIsDying() const { return isDying; }
     bool getIsDeadAnimFinished() const { return isDeadAnimFinished; }

     virtual void startAttackAnimation();
     bool getIsAttacking() const { return isAttacking; }
     bool getIsAttackAnimFinished() const { return isAttackAnimFinished; }

     virtual std::string getType() const = 0;
};

#endif // UNIT_H
