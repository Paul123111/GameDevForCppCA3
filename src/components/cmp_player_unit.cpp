#include "cmp_player_unit.h"

#include <chrono>

#include "levelSystem.h"
#include "../eng/cmp_sprite.h"
#include "../states/command_state.h"

PlayerUnitComponent::PlayerUnitComponent(Entity* p, const std::shared_ptr<TileGraph>& graph, UnitState* initialState)
    : UnitComponent(p, graph, initialState) {}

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
    // if (_selected && !_path.empty()) {
    //     sf::Vector2i point = _path.back()*25+sf::Vector2i(12, 12);
    //     if (std::abs(point.x-_parent->getPosition().x) <= 31.f && std::abs(point.y-_parent->getPosition().y) <= 31.f) {
    //         _lines->drawLine(_path);
    //     }
    // }
}

