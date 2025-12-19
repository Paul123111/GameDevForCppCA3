#ifndef CMAKESFMLPROJECT_CMP_SPRITE_H
#define CMAKESFMLPROJECT_CMP_SPRITE_H

#include <deque>

#include "ecm.h"

class ShapeComponent : public Component {
protected:
    std::shared_ptr<sf::Shape> _shape;
public:
    ShapeComponent() = delete;
    explicit ShapeComponent(Entity *p);

    void update(const float &dt) override;
    void render() override;
    sf::Shape &getShape() const;

    template <typename T, typename... Targs>
    void setShape(Targs... params) {
        _shape.reset(new T(params...));
    }
};

class LineComponent : public Component {
protected:
    std::shared_ptr<sf::VertexArray> _lines;
public:
    LineComponent() = delete;
    explicit LineComponent(Entity *p);

    void update(const float &dt) override;
    void render() override;
    //sf::VertexArray &getLine() const;

    void drawLine(const std::deque<sf::Vector2i>& path);
    void clear();
};

class SpriteComponent : public Component {
protected:
    std::shared_ptr<sf::Sprite> _sprite;
    std::shared_ptr<sf::Texture> _texture;
public:
    SpriteComponent() = delete;

    explicit SpriteComponent(Entity* p);
    void update(const float& dt) override;
    void render() override;

    sf::Sprite& getSprite() const;

    void setTexture(std::shared_ptr<sf::Texture> tex);
    std::shared_ptr<sf::Texture> getTexture();
    void setTextureRect(sf::IntRect rect);
};

struct Frame {
    sf::IntRect rect;
    float duration;
};

class AnimationComponent : public Component {
    friend struct Frame;
protected:
    std::vector<Frame> frames;
    float totalLength;
    float totalProgress;
    sf::Sprite* target;
    int frameCount;
    int _row;

public:

    AnimationComponent() = delete;

    explicit AnimationComponent(Entity* p);

    void update(const float& dt) override;
    void addFrame(Frame& frame);
    void render();

    void setAnimation(int size, float duration, std::shared_ptr<sf::Texture> texture, sf::IntRect rect);

    void setDuration(float duration);

    void setRow(int row);
    int getRow() const;
};

#endif //CMAKESFMLPROJECT_CMP_SPRITE_H