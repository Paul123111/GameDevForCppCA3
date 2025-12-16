#include "cmp_player_unit.h"

PlayerUnitComponent::PlayerUnitComponent(Entity* p)
    : UnitComponent(p) {}

void PlayerUnitComponent::command(const TileGraph &graph, const sf::Vector2i &point) {
    if (_selected) {
        _path = std::deque<sf::Vector2i>(); // clear queue
        setPath(graph, point);
    }
}

