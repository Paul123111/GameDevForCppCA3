#include "cmp_unit.h"
#include "astar.h"

void UnitComponent::goToPoint(const sf::Vector2f& point, const double& dt) {
    sf::Vector2f dir = normalize(_parent->getPosition()-point);
    _parent->setPosition(_speed * dir * static_cast<float>(dt));
}

void UnitComponent::setPath(const TileGraph& graph, const sf::Vector2f& point) {
    sf::Vector2f pos = _parent->getPosition();
    _path = AStar::FindPath(graph, sf::Vector2ul(point), sf::Vector2ul(pos));
}

void UnitComponent::update(const float &dt) {
    if (!_path.empty()) {
        sf::Vector2f point = _path.front();
        if (std::abs(point.x-_parent->getPosition().x) > 10.f && std::abs(point.y-_parent->getPosition().y) > 10.f) {
            goToPoint(point, dt);
        } else {
            _path.pop();
        }
    }
}

UnitComponent::UnitComponent(Entity* p)
    : Component(p), _speed(100.0f) {}
