#include "entity.h"

void EntityManager::update(double dt) const {
    for (auto& e : list) {
        e->update(dt);
    }
}

void EntityManager::render() const {
    for (auto& e : list) {
        e->render();
    }
}
