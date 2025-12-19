#include "wander_state.h"

#include "attack_state.h"

const UnitState* WanderState::update(const double &dt, UnitComponent* unit) const {
    sf::Vector2i newPos = sf::Vector2i(unit->getParent()->getPosition())/25+sf::Vector2i(rand()%5-2, rand()%5-2);
    if (rand()%240 == 0) {
        unit->getPath().clear();
        unit->setPath(sf::Vector2i(newPos), false, 1);
    }
    if (rand()%10 == 0 && unit->closestUnit() != nullptr) {
        unit->getPath().clear();
        return unit->stateMachine.attack;
    }
    return this;
}

const UnitState* StillState::update(const double &dt, UnitComponent* unit) const {
    if (rand()%10 == 0 && unit->closestUnit() != nullptr) {
        unit->getPath().clear();
        return unit->stateMachine.attack;
    }
    return this;
}
