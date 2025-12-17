#include "cmp_player_unit.h"

#include <chrono>

#include "levelSystem.h"
#include "../eng/cmp_sprite.h"
#include "../states/command_state.h"

PlayerUnitComponent::PlayerUnitComponent(Entity* p, const std::shared_ptr<TileGraph>& graph, UnitState* initialState, const std::vector<std::shared_ptr<Entity>>* units)
    : UnitComponent(p, graph, initialState, units) {}

void PlayerUnitComponent::command(const sf::Vector2i &point) {
    if (_selected) {
        _path.clear();
        setMass(100000.f);
        _path = std::deque<sf::Vector2i>(); // clear queue
        setPath(point);
        _state = new CommandState();
    }
}

void PlayerUnitComponent::update(const float &dt) {
    UnitComponent::update(dt);
}

