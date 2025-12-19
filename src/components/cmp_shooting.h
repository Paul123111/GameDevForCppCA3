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
};

class Bullet : sf::CircleShape {
private:
public:
    BulletProperties properties;
    void update(const float &dt);
    void render() const;
    void fire(const sf::Vector2f& startPos, const sf::Vector2f& velocity);
    void returnToPool();
    Bullet();
    // explicit BulletComponent(Entity *p, sf::Vector2f pos);
    // void setVelocity(const sf::Vector2f& vec) { _velocity = vec; }
};

#endif //CMAKESFMLPROJECT_CMP_SHOOTING_H
