#include "cmp_shooting.h"

#include <iostream>

#include "engine.h"
#include "system_renderer.h"

void Bullet::update(const float &dt) {
    properties.pos += properties.velocity*dt;
    setPosition(properties.pos);
    properties.lifetime-=dt;
    if (properties.lifetime <= 0.0f) {
        returnToPool();
    }
}

void Bullet::returnToPool() {
    properties.isActive = false;
}

void Bullet::render() const {
    Renderer::queue(this);
}

Bullet::Bullet() {
    properties.velocity = sf::Vector2f(0, 0);
    properties.color = sf::Color::Cyan;
    properties.pos = {-50, -50};
    properties.isActive = false;
    properties.lifetime = 0.0f;

    setRadius(5.f);
    setFillColor(sf::Color::White);
    setOrigin(5.f, 5.f);
    setOutlineColor(sf::Color::Red);
    setOutlineThickness(2);
}

void Bullet::fire(const sf::Vector2f &startPos, const sf::Vector2f &velocity) {
    properties.pos = startPos;
    properties.velocity = velocity;
    properties.isActive = true;
}


