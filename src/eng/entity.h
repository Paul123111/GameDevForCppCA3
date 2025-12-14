#ifndef CMAKESFMLPROJECT_ENTITY_H
#define CMAKESFMLPROJECT_ENTITY_H

#include <memory>
#include <SFML/Graphics.hpp>
#include "ecm.h"

struct EntityManager {
    std::vector<std::shared_ptr<Entity>> list;
    void update(double dt) const;
    void render() const;
};

#endif //CMAKESFMLPROJECT_ENTITY_H