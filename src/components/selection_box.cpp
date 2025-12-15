#include "selection_box.h"

void SelectionBoxComponent::startSelection(const sf::Vector2f &pos) {
    oldPos = pos;
}

void SelectionBoxComponent::continueSelection(const sf::Vector2f &pos) {
    setShape<sf::RectangleShape>(pos-oldPos);
    _shape->setPosition(oldPos);
    _shape->setFillColor(sf::Color(0, 0, 255, 120));
    _shape->setOutlineColor(sf::Color::Blue);
    _shape->setOutlineThickness(3);
}

void SelectionBoxComponent::endSelection() {
    setShape<sf::RectangleShape>();
}

SelectionBoxComponent::SelectionBoxComponent(Entity *p) : ShapeComponent(p) {

}
