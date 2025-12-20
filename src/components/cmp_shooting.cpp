#include "cmp_shooting.h"

#include <iostream>

#include "engine.h"
#include "maths.h"
#include "system_renderer.h"
#include <single_include/nlohmann/json.hpp>
#include <fstream>

// NOT derived from Drop-Pod

using json = nlohmann::json;

void Bullet::update(const float &dt) {
    setPosition(getPosition()+_velocity*dt);
    _hitbox.left = getPosition().x;
    _hitbox.top = getPosition().y;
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
    _velocity = sf::Vector2f(0, 0);
    properties.speed = 0;
    properties.color = sf::Color::Cyan;
    properties.isActive = false;
    properties.lifetime = 0.0f;
    properties.isPlayer = true;
    properties.damage = 0;
    _hitbox = sf::FloatRect(0, 0, properties.size, properties.size);
    setPosition({-50, -50});

    setRadius(5.f);
    setFillColor(sf::Color::White);
    setOrigin(5.f, 5.f);
    setOutlineColor(sf::Color::Red);
    setOutlineThickness(2);
}

void Bullet::newBullet(const BulletProperties& prop, const sf::Vector2f& startPos, const sf::Vector2f& targetPos) {
    properties = prop;
    sf::Vector2f dir = targetPos-startPos;
    dir.x /= length(dir);
    dir.y /= length(dir);
    _velocity = dir*prop.speed;
    setPosition(startPos);

    _hitbox = sf::FloatRect(0, 0, prop.size, prop.size);
    setRadius(prop.size);
    setFillColor(prop.color);
    setOrigin(prop.size, prop.size);
    setOutlineColor(prop.outlineColor);
    setOutlineThickness(prop.outlineThickness);
}

BulletProperties Bullet::parseUnitJson(const std::string &path) {
    std::ifstream file(path);
    json data = json::parse(file);
    data = data["bulletProperties"];
    file.close();

    sf::Color color = {data["color"]["r"], data["color"]["g"], data["color"]["b"],
        data["color"]["a"]};
    sf::Color outlineColor = {data["outlineColor"]["r"], data["outlineColor"]["g"],
        data["outlineColor"]["b"], data["outlineColor"]["a"]};

    BulletProperties props = {
        data["speed"],
        data["damage"],
        color,
        outlineColor,
        data["outlineThickness"],
        data["size"],
        data["fireRate"],
        true,
        data["lifetime"],
        data["isPlayer"]
    };

    return props;
}

