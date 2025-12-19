#ifndef CMAKESFMLPROJECT_CMP_SHOOTING_H
#define CMAKESFMLPROJECT_CMP_SHOOTING_H
#include "ecm.h"
#include "GenericObjectPool.h"

struct BulletProperties {
    sf::Vector2f velocity;
    sf::Vector2f pos;
    sf::Color color;
    bool isActive;
    sf::RenderWindow* window;
    float lifetime;
    sf::FloatRect hitbox;
    bool isPlayer;
};

class Bullet : sf::CircleShape {
private:
public:
    BulletProperties properties;
    void update(const float &dt);
    void render() const;
    void returnToPool();
    Bullet();
};

#endif //CMAKESFMLPROJECT_CMP_SHOOTING_H
