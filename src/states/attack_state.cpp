#include "attack_state.h"

#include "wander_state.h"

UnitState* AttackState::update(const double &dt, UnitComponent *unit) {
    if (rand()%10 != 0) return this; // run every few frames
    if (unit->closestUnit() != nullptr) {
        sf::Vector2f dir = *(unit->closestUnit())-unit->getParent()->getPosition();
        dir.x /= length(dir);
        dir.y /= length(dir);
        unit->setPath(TileGraph::coordToIndex(*(unit->closestUnit())-dir*(unit->getRange()/1.5f), 25.f), false, 1);
        if (rand() % 24 == 0) {
            unit->fire(*(unit->closestUnit())-dir*(unit->getRange()/1.5f));
        }
        return this;
    }
    return new WanderState();
}



