#include "command_state.h"

#include "attack_state.h"
#include "wander_state.h"
#include "../eng/cmp_sprite.h"

UnitState* CommandState::update(const double& dt, UnitComponent* unit) {
    PlayerUnitComponent* player = dynamic_cast<PlayerUnitComponent*>(unit);
    // reached destination
    if (unit->getPath().empty()) {
        unit->setCollision(true);
        return new WanderState();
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
    if (rand()%10 == 0 && unit->closestUnit() != nullptr && !player->isSelected()) {
        unit->getPath().clear();
        unit->setCollision(true);
        return new AttackState();
    }
    return this;
}
