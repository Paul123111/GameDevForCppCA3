#include "cmp_shooting.h"

#include <iostream>

#include "engine.h"
#include "system_renderer.h"

void Bullet::update(const float &dt) {
    properties.pos += properties.velocity*dt;
    std::cout << properties.isActive << std::endl;
}

void Bullet::render() const {
    Renderer::queue(this);
}

Bullet::Bullet() {
    properties.velocity = sf::Vector2f(0, 0);
    properties.color = sf::Color::Cyan;
    properties.pos = {-50, -50};
    properties.isActive = true;

    setRadius(10.f);
    setFillColor(sf::Color::White);
    setOrigin(10.f, 10.f);
    setOutlineColor(sf::Color::Red);
    setOutlineThickness(4);
}

void Bullet::fire(const sf::Vector2f &startPos, const sf::Vector2f &velocity) {
    properties.pos = startPos;
    properties.velocity = velocity;
    properties.isActive = true;
}


