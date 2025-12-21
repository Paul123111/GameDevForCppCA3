#include "attack_state.h"

#include "wander_state.h"
#include "../eng/cmp_audio.h"

// rand()%(int)(400.f/90/dt+1) == 0 scales with framerate

const UnitState* RangedAttackState::update(const double &dt, UnitComponent *unit) const {
    if (rand()%(int)(10.f/90/dt+1) == 0) return this; // run every few frames
    if (unit->closestUnit() != nullptr) {
        sf::Vector2f dir = *(unit->closestUnit())-unit->getParent()->getPosition();
        dir.x /= length(dir);
        dir.y /= length(dir);
        if (rand()%(int)(2.f/90/dt+1) == 0) {
            unit->setPath(TileGraph::coordToIndex(*(unit->closestUnit())-dir*(unit->getRange()/2.f), 25.f), false, 1, 30);
        }
        if (rand()%(int)((float)unit->bullet.fireRate/90/dt+1) == 0) {
            unit->fire(*(unit->closestUnit()));
        }
        return this;
    }
    return unit->stateMachine.idle;
}

const UnitState* MeleeAttackState::update(const double &dt, UnitComponent *unit) const {
    if (rand()%(int)(10.f/90/dt+1) == 0) return this; // run every few frames
    if (unit->closestUnit() != nullptr) {
        sf::Vector2f dir = *(unit->closestUnit())-unit->getParent()->getPosition();
        dir.x /= length(dir);
        dir.y /= length(dir);
        if (rand()%(int)(2.f/90/dt+1) == 0) {
            unit->setPath(TileGraph::coordToIndex(*(unit->closestUnit())-dir*15.f, 25.f), false, 1, 30);
        }
        if (abs(length((*(unit->closestUnit())-unit->getParent()->getPosition()))) < 50.f && rand()%(int)((float)unit->bullet.fireRate/90/dt+1) == 0) {
            unit->fire(*(unit->closestUnit()));
        }
        return this;
    }
    return unit->stateMachine.idle;
}

