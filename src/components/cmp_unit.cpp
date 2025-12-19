#include "cmp_unit.h"
#include "astar.h"
#include "engine.h"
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

void UnitComponent::setPath(const sf::Vector2i& point, const bool& chunk, const int& scale) {
    int tileSize = ls::getTileSize();
    sf::Vector2i pos = sf::Vector2i(_parent->getPosition())/(tileSize*scale);
    if (point.x >= ls::getWidth() || point.y >= ls::getHeight() || point.x < 0 || point.y < 0)
        return;
    if (ls::getTileAt(sf::Vector2f(point)*static_cast<float>(tileSize)).getType() != Tile::WALL) {
        auto newPath = AStar::FindPath(chunk ? *_chunk : *_graph, pos, point/scale, scale);
        for (sf::Vector2i p : newPath) {
            _path.push_back(p*scale);
        }
    }
}

sf::Vector2i UnitComponent::nearestChunk(sf::Vector2i pos) {
    pos = pos/125;
    if (ls::getTileAt(sf::Vector2f(pos)*125.f).getType() != Tile::WALL) {
        return TileGraph::coordToIndex(sf::Vector2f(pos)*125.f, 25);
    }
    if (ls::getTileAt(sf::Vector2f(pos)*125.f+sf::Vector2f(125.f, 0)).getType() != Tile::WALL) {
        return TileGraph::coordToIndex(sf::Vector2f(pos)*125.f+sf::Vector2f(125.f, 0), 25);
    }
    if (ls::getTileAt(sf::Vector2f(pos)*125.f+sf::Vector2f(0, 125.f)).getType() != Tile::WALL) {
        return TileGraph::coordToIndex(sf::Vector2f(pos)*125.f+sf::Vector2f(0, 125.f), 25);
    }
    if (ls::getTileAt(sf::Vector2f(pos)*125.f+sf::Vector2f(125.f, 125.f)).getType() != Tile::WALL) {
        return TileGraph::coordToIndex(sf::Vector2f(pos)*125.f+sf::Vector2f(125.f, 125.f), 25);
    }
    return {-1, -1};
}

void UnitComponent::appendPath(const sf::Vector2i &point, const bool& chunk, const int& scale) {
    int tileSize = ls::getTileSize();
    if (_path.empty()) return;
    sf::Vector2i pos = _path.front()/(scale);
    if (point.x >= ls::getWidth() || point.y >= ls::getHeight() || point.x < 0 || point.y < 0)
        return;
    if (ls::getTileAt(sf::Vector2f(point)*static_cast<float>(tileSize)).getType() != Tile::WALL) {
        auto newPath = AStar::FindPath(chunk ? *_chunk : *_graph, pos, point/scale, scale);
        std::reverse(newPath.begin(), newPath.end());
        for (sf::Vector2i p : newPath) {
            _path.push_front(p*scale);
        }
    }
}


void UnitComponent::update(const float &dt) {
    PhysicsComponent::update(dt);
    _parent->setPosition(Physics::bv2_to_sv2(_body->GetTransform().p));
    if (!_path.empty()) {
        sf::Vector2i point = _path.back()*25+sf::Vector2i(12, 12);
        goToPoint(point, dt);
        if (std::abs(point.x-_parent->getPosition().x) > 30.f || std::abs(point.y-_parent->getPosition().y) > 30.f) {
            if (!getTouching().empty()) {
                // setPath(_path.back() + sf::Vector2i(rand()%5-2, rand()%5-2), false, 1);
                //goToPoint(point, dt);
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
    stateMachine.current = stateMachine.current->update(dt, this);
    updateHitbox();
}

UnitComponent::UnitComponent(Entity* p, const std::shared_ptr<TileGraph>& graph, const std::shared_ptr<TileGraph>& chunk,
    const std::vector<std::shared_ptr<Entity>>* units, const UnitStateMachine& sm)
    : PhysicsComponent(p, true, {20.f, 20.f}), _graph(graph), _chunk(chunk),
    _speed(100.0f), stateMachine(sm), _hitbox({0, 0, 10.f, 10.f}) {
    setFriction(100.f);
    setMass(1.f);
    _units = units;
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

void UnitComponent::fire(const sf::Vector2f &targetPos) {
    sf::Vector2f dir = targetPos-getParent()->getPosition();
    dir.x /= length(dir);
    dir.y /= length(dir);
    const auto a = [&](std::unique_ptr<Bullet>& p) -> void {
        p->properties.velocity = dir * 200.f;
        p->properties.pos = getParent()->getPosition();
        p->properties.window = Engine::GetWindow();
        p->properties.isActive = true;
        p->properties.lifetime = 1.0f;
        p->properties.isPlayer = _player;
    };
    _bullets->createObject(a);
}

void UnitComponent::updateHitbox() {
    _hitbox.left = _parent->getPosition().x;
    _hitbox.top = _parent->getPosition().y;
    for (int i = 0; i < _bullets->getSize(); i++) {
        Bullet& b = _bullets->get(i);
        if (!b.properties.isActive)
            continue;
        if (_hitbox.intersects(b.properties.hitbox) && b.properties.isPlayer != _player) {
            b.returnToPool();
            _health -= 10.f;
        }
    }
    if (_health < 0) {
        _parent->setPosition({-1000.f, -1000.f});
        _parent->setAlive(false);
    }
}
