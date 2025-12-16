#include "cmp_player_unit.h"

PlayerUnitComponent::PlayerUnitComponent(Entity* p, const std::shared_ptr<TileGraph>& graph)
    : UnitComponent(p, graph) {}

void PlayerUnitComponent::command(const sf::Vector2i &point) {
    if (_selected) {
        _path = std::deque<sf::Vector2i>(); // clear queue
        setPath(point);
    }
}

void PlayerUnitComponent::wander() {
    if (!_selected) {
        setPath(sf::Vector2i(_parent->getPosition())/25+sf::Vector2i(rand()%4-2, rand()%4-2));
    }
}

void PlayerUnitComponent::update(const float &dt) {
    UnitComponent::update(dt);
    wanderTimer -= dt;
    if (wanderTimer <= 0.f) {
        wanderTimer = rand()%3;
        wander();
    }
}

