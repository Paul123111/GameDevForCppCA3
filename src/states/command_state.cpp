#include "command_state.h"

#include "attack_state.h"
#include "wander_state.h"
#include "../eng/cmp_sprite.h"

// rand()%(int)(400.f/90/dt+1) == 0 scales with framerate

const UnitState* CommandState::update(const double& dt, UnitComponent* unit) const {
    auto* player = dynamic_cast<PlayerUnitComponent*>(unit);
    // reached destination
    if (unit->getPath().empty()) {
        unit->getBody()->setCollision(true);
        return unit->stateMachine.idle;
    }
    // create line
    if (player->isSelected() && !unit->getPath().empty()) {
        sf::Vector2i point = player->getPath().back()*25+sf::Vector2i(12, 12);
        if (std::abs(point.x-unit->getParent()->getPosition().x) <= 32.f && std::abs(point.y-unit->getParent()->getPosition().y) <= 32.f) {
            player->getLines()->drawLine(player->getPath());
        }
    } else {
        player->getLines()->clear();
    }
    if (rand()%(int)(10.f/90/dt+1) == 0 && unit->closestUnit() != nullptr ) {
        if (!player->isSelected()) {
            unit->getPath().clear();
            unit->getBody()->setCollision(true);
            return unit->stateMachine.attack;
        }
        if (rand()%(int)((float)unit->bullet.fireRate/2/90/dt+1) == 0) {
            unit->fire(*(unit->closestUnit()));
        }
    }
    return this;
}
