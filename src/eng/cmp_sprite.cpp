#include "cmp_sprite.h"

#include "levelSystem.h"
#include "../../lib-graph/graph.h"
#include "../engine/system_renderer.h"

void ShapeComponent::update(const float &dt) {
    _shape->setPosition(_parent->getPosition());
}

void ShapeComponent::render() {
    Renderer::queue(_shape.get());
}

sf::Shape& ShapeComponent::getShape() const {
    return *_shape;
}

ShapeComponent::ShapeComponent(Entity *p) : Component(p), _shape(std::make_shared<sf::CircleShape>()) {

}


void LineComponent::update(const float &dt) {

}

void LineComponent::render() {
    if (_lines != nullptr) {
        Renderer::queue(_lines.get());
    }
}

void LineComponent::drawLine(const std::deque<sf::Vector2i> &path) {
    if (path.empty()) return;
    _lines.reset(new sf::VertexArray(sf::TriangleStrip, path.size()*2));
    for(int i = 0; i < path.size()*2-1; i+=2) {
        _lines.get()[0][i].position = TileGraph::indexToCoord(path.at(i/2), ls::getTileSize());
        _lines.get()[0][i].color = sf::Color::Red;
        _lines.get()[0][i+1].position = TileGraph::indexToCoord(path.at(i/2), ls::getTileSize())+sf::Vector2f(5.f, 5.f);
        _lines.get()[0][i+1].color = sf::Color::Red;
    }
}

void LineComponent::clear() {
    _lines.reset();
}


LineComponent::LineComponent(Entity *p) : Component(p) {}

