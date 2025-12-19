#include "cmp_sprite.h"

#include "levelSystem.h"
#include "../../lib-graph/graph.h"
#include "../engine/system_renderer.h"

/////////////////////////////
///// Shape
/////////////////////////////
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

/////////////////////////////
///// Line
/////////////////////////////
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

/////////////////////////////
///// Sprite (from Drop-Pod)
/////////////////////////////
void SpriteComponent::setTexture(std::shared_ptr<sf::Texture> tex)
{
    _texture = tex;
    _sprite->setTexture(*_texture);
}

std::shared_ptr<sf::Texture> SpriteComponent::getTexture()
{
    return _texture;
}

void SpriteComponent::setTextureRect(sf::IntRect rect)
{
    _sprite->setTextureRect(rect);
}

SpriteComponent::SpriteComponent(Entity* p)
    : Component(p), _sprite(std::make_shared<sf::Sprite>()) {}

void SpriteComponent::update(const float& dt) {
    _sprite->setPosition(_parent->getPosition());
    _sprite->setRotation(sf::deg2rad(_parent->getRotation()));
}

void SpriteComponent::render() { Renderer::queue(_sprite.get()); }

sf::Sprite& SpriteComponent::getSprite() const { return *_sprite; }

/////////////////////////////
///// Animation (from Drop-Pod)
/////////////////////////////
AnimationComponent::AnimationComponent(Entity* p) : Component(p), frameCount(0), _row(0)
{
    totalProgress = 0.f;
    totalLength = 0.f;
}

void AnimationComponent::addFrame(Frame& frame) {
    frames.push_back(std::move(frame));
    totalLength += frame.duration;
}

void AnimationComponent::setAnimation(int size, float duration, std::shared_ptr<sf::Texture> texture, sf::IntRect rect)
{
    _parent->GetCompatibleComponent<SpriteComponent>()[0]->setTexture(texture);

    for (auto i = 0; i < size; i++)
    {
        Frame tempFrame;
        auto width = rect.width;
        tempFrame.rect = rect;
        tempFrame.rect.left = width * i;
        tempFrame.duration = duration;
        addFrame(tempFrame);
    }

    _parent->GetCompatibleComponent<SpriteComponent>()[0]->setTextureRect(rect);
}

void AnimationComponent::setRow(int row) {
    frameCount = 0;
    _row = row;

    for (Frame& frame : frames)
    {
        auto top = frame.rect.height * row;
        frame.rect.top = top;
    }
}

int AnimationComponent::getRow() const
{
    return _row;
}

void AnimationComponent::setDuration(float duration)
{
    totalLength = 0.f;
    for (Frame& frame : frames)
    {
        frame.duration = duration;
        totalLength += duration;
    }
}

void AnimationComponent::update(const float& dt) {
    totalProgress += dt;
    if (totalProgress >= totalLength / frames.size())
    {
        frameCount++;

        if (frameCount >= frames.size()) {
            frameCount = 0;
        }

        _parent->GetCompatibleComponent<SpriteComponent>()[0]->setTextureRect(frames[frameCount].rect);
        totalProgress = 0.f;
    }
}

void AnimationComponent::render() {}
