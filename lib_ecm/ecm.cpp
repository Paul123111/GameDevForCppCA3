#include "ecm.h"

#include "../engine/system_renderer.h"

using namespace std;
using namespace sf;

//------------------------
// Entity
//------------------------

const Vector2f& Entity::getPosition() const { return _position; }

void Entity::setPosition(const Vector2f &pos) { _position = pos; }

void Entity::setRotation(float rot) { _rotation = rot; }

void Entity::setVisible(bool visible) { _visible = visible; }

void Entity::setAlive(bool alive) { _alive = alive; }

void Entity::setForDelete() {
    _fordeletion = true;
}

bool Entity::isAlive() const {
    return _alive;
}

bool Entity::isVisible() const {
    return _visible;
}

float Entity::getRotation() const {
    return _rotation;
}

bool Entity::is_fordeletion() const {
    return _fordeletion;
}

void Entity::render() {
    if (_visible && _alive) {
        for (shared_ptr c : _components) {
            c->render();
        }
    }
}

void Entity::update(const float &dt) {
    if (_alive) {
        for (shared_ptr c : _components) {
            c->update(dt);
        }
    }
}

Entity::Entity() : _position(sf::Vector2f(0, 0)), _rotation(0), _alive(true), _visible(true), _fordeletion(false) {

}

//------------------------
// Component
//------------------------
Component::Component(Entity *const p): _parent(p), _forDeletion(false) {

}

bool Component::is_fordeletion() const {
    return _forDeletion;
}



