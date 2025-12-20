#include "attack_state.h"

#include "wander_state.h"
#include "../eng/cmp_audio.h"

const UnitState* RangedAttackState::update(const double &dt, UnitComponent *unit) const {
    if (rand()%10 != 0) return this; // run every few frames
    if (unit->closestUnit() != nullptr) {
        sf::Vector2f dir = *(unit->closestUnit())-unit->getParent()->getPosition();
        dir.x /= length(dir);
        dir.y /= length(dir);
        if (rand()%2 == 0) {
            unit->setPath(TileGraph::coordToIndex(*(unit->closestUnit())-dir*(unit->getRange()/2.f), 25.f), false, 1, 30);
        }
        if (rand() % unit->bullet.fireRate == 0) {
            unit->fire(*(unit->closestUnit()));
            unit->getParent()->GetCompatibleComponent<AudioComponent>()[0]->play();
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
        if (rand()%2 == 0) {
            unit->setPath(TileGraph::coordToIndex(*(unit->closestUnit())-dir*15.f, 25.f), false, 1, 30);
        }
        if (abs(length((*(unit->closestUnit())-unit->getParent()->getPosition()))) < 50.f && rand() % unit->bullet.fireRate == 0) {
            unit->fire(*(unit->closestUnit()));
        }
        return this;
    }
    return unit->stateMachine.idle;
}

