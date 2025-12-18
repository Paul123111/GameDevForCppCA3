#include "cmp_player_unit.h"

#include <chrono>

#include "levelSystem.h"
#include "../eng/cmp_sprite.h"
#include "../states/command_state.h"
#include "Box2D/Dynamics/b2Fixture.h"

PlayerUnitComponent::PlayerUnitComponent(Entity* p, const std::shared_ptr<TileGraph>& graph, const std::shared_ptr<TileGraph>& chunk, UnitState* initialState, const std::vector<std::shared_ptr<Entity>>* units)
    : UnitComponent(p, graph, chunk, initialState, units) {}

void PlayerUnitComponent::command(const sf::Vector2i &point) {
    if (_selected) {
        _path.clear();
        // std::cout << point/5 << std::endl;
        setCollision(false);
        _path = std::deque<sf::Vector2i>(); // clear queue
        setPath(nearestChunk(sf::Vector2i(getParent()->getPosition())), false, 1);
        if (_path.empty()) {
            setPath(point, false, 1);
        } else {
            appendPath(nearestChunk(point*25), true, 5);
            appendPath(point, false, 1);
        }
        //std::cout << _path.front() << ", ";
        //appendPath(_path.back());
        _state = new CommandState();
    }
}

void PlayerUnitComponent::update(const float &dt) {
    UnitComponent::update(dt);
}

