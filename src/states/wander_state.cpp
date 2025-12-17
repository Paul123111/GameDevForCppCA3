#include "wander_state.h"

UnitState* WanderState::update(const double &dt, UnitComponent* unit) {
    sf::Vector2i newPos = sf::Vector2i(unit->getParent()->getPosition())/25+sf::Vector2i(rand()%5-2, rand()%5-2);
    if (unit->getPath().empty() && rand()%120 == 0) {
        unit->setPath(sf::Vector2i(newPos));
    }
    return this;
}
