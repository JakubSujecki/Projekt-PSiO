#include "Unit.h"
#include "cmath"

Unit::Unit()
    : hp(100),
    damage(10),
    range(1),
    boardPosition(),
    texture(),
    targetPixelPosition(),
    isMoving(false),
    currentFrame(1),
    frameTime(0.12f),
    frameCounter(0.f),
    totalFrames(4),
    frameWidth(32),
    frameHeight(32)
{
    setOrigin(frameWidth / 2.f, frameHeight / 2.f);
}

Unit::Unit(int hp, int damage, int range,int owner)
    : hp(hp),
    damage(damage),
    range(range),
    boardPosition(),
    texture(),
    targetPixelPosition(),
    isMoving(false),
    currentFrame(1),
    frameTime(0.12f),
    frameCounter(0.f),
    totalFrames(4),
    frameWidth(32),
    frameHeight(32),
    owner(owner)
{
    setOrigin(frameWidth / 2.f, frameHeight / 2.f);
}


Unit::~Unit() {}

int Unit::getHp() const { return hp; }
void Unit::setHp(int newHp) { hp = newHp; }
int Unit::getDamage() const { return damage; }
void Unit::setDamage(int newDamage) { damage = newDamage; }
int Unit::getRange() const { return range; }
void Unit::setRange(int newRange) { range = newRange; }

//sprawdzenie czy dana postać żyje
bool Unit::isDead() const { return hp <= 0; }
//sprawdzenie czy postać jest w zasięgu
bool Unit::isInRange(const Unit& target) const {
    int dx = std::abs(this->boardPosition.x - target.boardPosition.x);
    int dy = std::abs(this->boardPosition.y - target.boardPosition.y);
    return (dx + dy) <= this->range;
}
//sprawdzenie czy postać ma możliwość ataku
bool Unit::canAttack(const Unit& target) const {
    return isInRange(target);
}
//atak jednostki
void Unit::attack(Unit& target) {
    if (canAttack(target)) {
        target.setHp(target.getHp() - this->damage);
    }
}
//poruszanie się jednostki
void Unit::move(int dx, int dy, int mapWidth, int mapHeight, float skala_x, float skala_y) {
    int newX = boardPosition.x + dx;
    int newY = boardPosition.y + dy;
    if (newX >= 0 && newX < mapWidth && newY >= 0 && newY < mapHeight && !isMoving) {
        boardPosition.x = newX;
        boardPosition.y = newY;
        targetPixelPosition = sf::Vector2f((boardPosition.x + 0.5f) * 32 * skala_x, (boardPosition.y + 0.5f) * 32 * skala_y);
        isMoving = true;
    }
}

sf::Vector2i Unit::getBoardPosition() const { return boardPosition; }
//ustawianie pozycji na mapie
void Unit::setBoardPosition(sf::Vector2i pos, float skala_x, float skala_y) {
    boardPosition = pos;
    setOrigin(frameWidth / 2.f, frameHeight / 2.f);
    setPosition((boardPosition.x + 0.5f) * 32 * skala_x, (boardPosition.y + 0.5f) * 32 * skala_y);
    targetPixelPosition = getPosition();
}
//zmiana tekstur
void Unit::update(float deltaTime) {
    if (isAttacking) {
        attackFrameCounter += deltaTime;
        if (attackFrameCounter >= attackFrameTime) {
            attackCurrentFrame++;
            if (attackCurrentFrame >= attackTotalFrames) {
                isAttacking = false;
                isAttackAnimFinished = true;
                setTexture(texture);
                setTextureRect(sf::IntRect(frameWidth, 0, frameWidth, frameHeight));
            } else {
                setTextureRect(sf::IntRect(attackCurrentFrame * attackFrameWidth, 0, attackFrameWidth, attackFrameHeight));
            }
            attackFrameCounter = 0.f;
        }
        return;
    }
    if (isDying) {
        deathFrameCounter += deltaTime;
        if (deathFrameCounter >= deathFrameTime) {
            deathCurrentFrame++;
            if (deathCurrentFrame >= deathTotalFrames) {
                isDeadAnimFinished = true;
            } else {
                setTextureRect(sf::IntRect(deathCurrentFrame * deathFrameWidth, 0, deathFrameWidth, deathFrameHeight));
            }
            deathFrameCounter = 0.f;
        }
        return;
        if (isAttackAnimFinished && pendingAttackTarget) {
            attack(*pendingAttackTarget);
            pendingAttackTarget = nullptr;
            isAttackAnimFinished = false;
        }
    }
    if (isMoving) {
        frameCounter += deltaTime;
        if (frameCounter >= frameTime) {
            currentFrame = (currentFrame + 1) % totalFrames;
            setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
            frameCounter = 0.f;
        }

        sf::Vector2f current = getPosition();
        sf::Vector2f diff = targetPixelPosition - current;
        float distance = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        float speed = 130.0f; //NIE ZMIENIAĆ!!!!!!!

        if (distance <= speed * deltaTime || distance < 2.0f)/*NIE ZMIENIAĆ!!!!!! */{
            setPosition(targetPixelPosition);
            isMoving = false;
        } else {
            sf::Vector2f direction = diff / distance;
            sf::Vector2f movement = direction * speed * deltaTime;
            if (std::abs(movement.x) > std::abs(diff.x)) movement.x = diff.x;
            if (std::abs(movement.y) > std::abs(diff.y)) movement.y = diff.y;
            sf::Sprite::move(movement);
        }
    } else {
        currentFrame = 1;
        setTextureRect(sf::IntRect(frameWidth, 0, frameWidth, frameHeight));
    }
}
//animacja die postaci
void Unit::die() {
    isDying = true;
    isDeadAnimFinished = false;
    deathCurrentFrame = 0;
    deathFrameCounter = 0.f;
    setTexture(deathTexture);
    setTextureRect(sf::IntRect(0, 0, deathFrameWidth, deathFrameHeight));
}
//animacja ataku postaci
void Unit::startAttackAnimation() {
    if (attackTotalFrames == 0) return;
    isAttacking = true;
    isAttackAnimFinished = false;
    attackCurrentFrame = 0;
    attackFrameCounter = 0.f;
    setTexture(attackTexture);
    setTextureRect(sf::IntRect(0, 0, attackFrameWidth, attackFrameHeight));
}
