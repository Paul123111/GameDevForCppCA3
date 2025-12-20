#include "cmp_unit.h"

#include <fstream>
#include <regex>

#include "astar.h"
#include "levelSystem.h"
#include "system_physics.h"
#include "../states/unit_state.h"
#include <single_include/nlohmann/json.hpp>

#include "../eng/cmp_audio.h"

using json = nlohmann::json;

void UnitComponent::goToPoint(const sf::Vector2i& point, const double& dt) {
    sf::Vector2f dir = sf::Vector2f(point)-_parent->getPosition();
    dir.x /= length(dir);
    dir.y /= length(dir);
    sf::Vector2f step = _speed * dir;
    setVelocity(step);
}

void UnitComponent::setPath(const sf::Vector2i& point, const bool& chunk, const int& scale, const int& depth) {
    int tileSize = ls::getTileSize();
    sf::Vector2i pos = sf::Vector2i(_parent->getPosition())/(tileSize*scale);
    if (point.x >= ls::getWidth() || point.y >= ls::getHeight() || point.x < 0 || point.y < 0)
        return;
    if (ls::getTileAt(sf::Vector2f(point)*static_cast<float>(tileSize)).getType() != Tile::WALL) {
         _path = AStar::FindPath(chunk ? *_chunk : *_graph, pos, point/scale, scale, depth);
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

void UnitComponent::appendPath(const sf::Vector2i &point, const bool& chunk, const int& scale, const int& depth) {
    int tileSize = ls::getTileSize();
    if (_path.empty()) return;
    sf::Vector2i pos = _path.front()/(scale);
    if (point.x >= ls::getWidth() || point.y >= ls::getHeight() || point.x < 0 || point.y < 0)
        return;
    if (ls::getTileAt(sf::Vector2f(point)*static_cast<float>(tileSize)).getType() != Tile::WALL) {
        auto newPath = AStar::FindPath(chunk ? *_chunk : *_graph, pos, point/scale, scale, depth);
        std::reverse(newPath.begin(), newPath.end());
        for (sf::Vector2i p : newPath) {
            _path.push_front(p*scale);
        }
    }
}

void UnitComponent::update(const float &dt) {
    PhysicsComponent::update(dt);
    _parent->setPosition(Physics::bv2_to_sv2(_body->GetTransform().p));
    movement(dt);
    stateMachine.current = stateMachine.current->update(dt, this);
    updateHitbox();
}

void UnitComponent::movement(const float& dt) {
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
}


UnitComponent::UnitComponent(Entity* p, const std::shared_ptr<TileGraph>& graph, const std::shared_ptr<TileGraph>& chunk,
    const std::vector<std::shared_ptr<Entity>>* units, const UnitProperties& prop, const BulletProperties& bProp)
    : PhysicsComponent(p, true, {prop.size, prop.size}), _graph(graph), _chunk(chunk),
    _speed(prop.speed), _range(prop.range), _health(prop.health), stateMachine(prop.stateMachine),
    _hitbox({0, 0, prop.size, prop.size}), bullet(bProp) {
    setFriction(100.f);
    setMass(1.f);
    _units = units;
}

std::shared_ptr<sf::Vector2f> UnitComponent::closestUnit() const {
    float distance = _range;
    std::shared_ptr<sf::Vector2f> pos;
    for (const auto unit : *_units) {
        float newDistance = TileGraph::EuclidianDistance(getParent()->getPosition().x,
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
    const auto a = [&](std::unique_ptr<Bullet>& p) -> void {
        p->newBullet(bullet, getParent()->getPosition(), targetPos);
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
        if (_hitbox.intersects(b.getHitbox()) && b.properties.isPlayer != _player) {
            b.returnToPool();
            _health -= b.properties.damage;
            _parent->GetCompatibleComponent<AudioComponent>()[0]->play();
        }
    }
    if (_health < 0) {
        _parent->GetCompatibleComponent<AudioComponent>()[1]->play();
        _parent->setPosition({-1000.f, -1000.f});
        _parent->setAlive(false);
    }
}

UnitProperties UnitComponent::parseUnitJson(const std::string& path, const std::function<UnitState*(std::string)>& func) {
    std::ifstream file(path);
    const json data = json::parse(file);
    file.close();

    UnitStateMachine sm = {
        func(data["stateMachine"]["initial"]),
        func(data["stateMachine"]["idle"]),
        func(data["stateMachine"]["attack"]),
        func(data["stateMachine"]["current"])
    };

    sf::IntRect textureRect = {
        data["textureRect"]["left"],
        data["textureRect"]["top"],
        data["textureRect"]["width"],
        data["textureRect"]["height"]
    };

    UnitProperties props = {
        data["health"],
        data["range"],
        data["speed"],
        data["size"],
        data["isPlayer"],
        sm.initial,
        sm.idle,
        sm.attack,
        sm.current,
        textureRect
    };

    return props;
}
