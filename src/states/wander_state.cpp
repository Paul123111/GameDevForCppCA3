#include "wander_state.h"

#include "attack_state.h"

// rand()%(int)(400.f/90/dt+1) == 0 scales with framerate

const UnitState* WanderState::update(const double &dt, UnitComponent* unit) const {
    if (rand()%(int)(400.f/90/dt+1) == 0 && unit->getPath().empty()) {
        sf::Vector2i newPos = sf::Vector2i(unit->getParent()->getPosition())/25+sf::Vector2i(rand()%5-2, rand()%5-2);
        unit->getPath().clear();
        unit->setPath(sf::Vector2i(newPos), false, 1, 10);
    }
    if (rand()%(int)(10.f/90/dt+1) == 0 && unit->closestUnit() != nullptr) {
        unit->getPath().clear();
        return unit->stateMachine.attack;
    }
    return this;
}

const UnitState* StillState::update(const double &dt, UnitComponent* unit) const {
    if (rand()%(int)(10.f/90/dt+1) == 0 && unit->closestUnit() != nullptr) {
        unit->getPath().clear();
        return unit->stateMachine.attack;
    }
    return this;
}

// currently bugged - TODO fix - wander works better for the levels right now, so I'll leave this
const UnitState* ExploreState::update(const double &dt, UnitComponent* unit) const {
    sf::Vector2i newPos = sf::Vector2i(unit->getParent()->getPosition())/25+sf::Vector2i(rand()%21-10, rand()%21-10);
    if (rand()%400 == 0 && unit->getPath().empty()) {
        unit->getPath().clear();
        unit->setPath(unit->nearestChunk(sf::Vector2i(unit->getParent()->getPosition())), false, 1, 10);
        unit->appendPath(unit->nearestChunk(newPos*25), true, 5, 10);
        unit->appendPath(newPos, false, 1, 20);
    }
    if (rand()%10 == 0 && unit->closestUnit() != nullptr) {
        unit->getPath().clear();
        return unit->stateMachine.attack;
    }
    return this;
}
