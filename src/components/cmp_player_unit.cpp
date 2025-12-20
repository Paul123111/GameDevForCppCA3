#include "cmp_player_unit.h"

#include <chrono>

#include "levelSystem.h"
#include "../eng/cmp_sprite.h"
#include "../states/command_state.h"
#include "Box2D/Dynamics/b2Fixture.h"

PlayerUnitComponent::PlayerUnitComponent(Entity* p, const std::shared_ptr<TileGraph>& graph, const std::shared_ptr<TileGraph>& chunk,
        const std::vector<std::shared_ptr<Entity>>* units, const UnitProperties& prop, const BulletProperties& bProp, UnitState* command)
    : UnitComponent(p, graph, chunk, units, prop, bProp), _commandState(command) {
    _player = true;
}

void PlayerUnitComponent::command(const sf::Vector2i &point) {
    if (_selected && _parent->isAlive()) {
        _path.clear();
        _body->setCollision(false);
        sf::Vector2i pos = TileGraph::coordToIndex(getParent()->getPosition(), 25);
        setPath(nearestChunk(sf::Vector2i(getParent()->getPosition())), false, 1, 40);
        if (_path.empty() || TileGraph::ManhattanDistance(pos.x, pos.y, point.x, point.y) < 17) {
            _path.clear();
            setPath(point, false, 1, 90);
        } else {
            appendPath(nearestChunk(point*25), true, 5, 60);
            appendPath(point, false, 1, 30);
        }
        stateMachine.current = _commandState;
    }
}

void PlayerUnitComponent::update(const float &dt) {
    UnitComponent::update(dt);
}
