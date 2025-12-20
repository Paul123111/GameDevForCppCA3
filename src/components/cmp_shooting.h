#ifndef CMAKESFMLPROJECT_CMP_SHOOTING_H
#define CMAKESFMLPROJECT_CMP_SHOOTING_H
#include "ecm.h"
#include "GenericObjectPool.h"

// NOT derived from Drop-Pod

struct BulletProperties {
    float speed;
    float damage;

    sf::Color color;
    sf::Color outlineColor;
    float outlineThickness;
    float size;
    int fireRate; // lower -> more bullets

    bool isActive;
    float lifetime;
    bool isPlayer;
};

class Bullet : sf::CircleShape {
private:
    sf::FloatRect _hitbox;
    sf::Vector2f _velocity;
public:
    BulletProperties properties;
    void update(const float &dt);
    void render() const;
    void returnToPool();
    Bullet();

    void newBullet(const BulletProperties &prop, const sf::Vector2f& startPos, const sf::Vector2f& targetPos);
    sf::FloatRect getHitbox() const { return _hitbox; }
    static BulletProperties parseUnitJson(const std::string &path);
};

#endif //CMAKESFMLPROJECT_CMP_SHOOTING_H
