#include "attack_state.h"

#include "wander_state.h"

const UnitState* RangedAttackState::update(const double &dt, UnitComponent *unit) const {
    if (rand()%10 != 0) return this; // run every few frames
    if (unit->closestUnit() != nullptr) {
        sf::Vector2f dir = *(unit->closestUnit())-unit->getParent()->getPosition();
        dir.x /= length(dir);
        dir.y /= length(dir);
        unit->setPath(TileGraph::coordToIndex(*(unit->closestUnit())-dir*(unit->getRange()/2.f), 25.f), false, 1);
        if (rand() % 20 == 0) {
            unit->fire(*(unit->closestUnit()));
        }
        return this;
    }
    return unit->stateMachine.idle;
}

const UnitState* MeleeAttackState::update(const double &dt, UnitComponent *unit) const {
    if (rand()%10 != 0) return this; // run every few frames
    if (unit->closestUnit() != nullptr) {
        sf::Vector2f dir = *(unit->closestUnit())-unit->getParent()->getPosition();
        dir.x /= length(dir);
        dir.y /= length(dir);
        unit->setPath(TileGraph::coordToIndex(*(unit->closestUnit())-dir*10.f, 25.f), false, 1);
        if (abs(length((*(unit->closestUnit())-unit->getParent()->getPosition()))) < 40.f && rand() % 5 == 0) {
            unit->fire(*(unit->closestUnit()));
        }
        return this;
    }
    return unit->stateMachine.idle;
}

