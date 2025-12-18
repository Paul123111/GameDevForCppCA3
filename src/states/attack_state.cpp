#include "attack_state.h"

#include "wander_state.h"

UnitState* AttackState::update(const double &dt, UnitComponent *unit) {
    if (rand()%10 != 0) return this; // run every few frames
    if (unit->closestUnit() != nullptr) {
        unit->setPath(TileGraph::coordToIndex(*(unit->closestUnit()), 25.f), false, 1);
        return this;
    }
    return new WanderState();
}



