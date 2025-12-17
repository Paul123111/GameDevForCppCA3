#include "cmp_unit.h"
#include "astar.h"
#include "levelSystem.h"
#include "system_physics.h"
#include "../states/unit_state.h"

void UnitComponent::goToPoint(const sf::Vector2i& point, const double& dt) {
    sf::Vector2f dir = sf::Vector2f(point)-_parent->getPosition();
    dir.x /= length(dir);
    dir.y /= length(dir);
    sf::Vector2f step = _speed * dir;
    setVelocity(step);
}

void UnitComponent::setPath(const sf::Vector2i& point) {
    sf::Vector2i pos = sf::Vector2i(_parent->getPosition())/25;
    if (point.x >= ls::getWidth() || point.y >= ls::getHeight() || point.x < 0 || point.y < 0)
        return;
    if (ls::getTileAt(sf::Vector2f(point)*25.f).getType() != Tile::WALL) {
        _path = AStar::FindPath(*_graph, pos, point);
    }
}

void UnitComponent::update(const float &dt) {
    PhysicsComponent::update(dt);
    _parent->setPosition(Physics::bv2_to_sv2(_body->GetTransform().p));
    if (!_path.empty()) {
        sf::Vector2i point = _path.back()*25+sf::Vector2i(12, 12);
        if (std::abs(point.x-_parent->getPosition().x) > 30.f || std::abs(point.y-_parent->getPosition().y) > 30.f) {
            if (!getTouching().empty()) {
                goToPoint(point, dt);
            }
        } else {
            _path.pop_back();
            if (!_path.empty()) {
                point = _path.back()*25+sf::Vector2i(12, 12);
                goToPoint(point, dt);
            }
        }
    } else {
        setVelocity({0, 0});
    }
    _state = _state->update(dt, this);
}

UnitComponent::UnitComponent(Entity* p, const std::shared_ptr<TileGraph>& graph, UnitState* initialState, const std::vector<std::shared_ptr<Entity>>* units)
    : PhysicsComponent(p, true, {5.f, 5.f}), _graph(graph), _speed(100.0f), _state(initialState) {
    setFriction(100.f);
    setMass(1.f);
    _units = units;
}

void UnitComponent::move(const sf::Vector2f& p) {
    auto pp = _parent->getPosition() + p;
    if (validMove(pp)) {
        // setVelocity(pp);
    }
}


bool UnitComponent::validMove(const sf::Vector2f& pos) {
    return (LevelSystem::getTileAt(pos).getType() != Tile::WALL);
}

std::shared_ptr<sf::Vector2f> UnitComponent::closestUnit() const {
    float distance = _range;
    std::shared_ptr<sf::Vector2f> pos;
    for (const auto unit : *_units) {
        float newDistance = TileGraph::ManhattanDistance(getParent()->getPosition().x,
            getParent()->getPosition().y, unit->getPosition().x,
            unit->getPosition().y);
        if (newDistance < distance) {
            distance = newDistance;
            pos = std::make_shared<sf::Vector2f>(unit->getPosition());
        }
    }
    return pos;
}
