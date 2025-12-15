#ifndef CMAKESFMLPROJECT_SELECTION_BOX_H
#define CMAKESFMLPROJECT_SELECTION_BOX_H
#include "../eng/cmp_sprite.h"


class SelectionBoxComponent : public ShapeComponent {
private:
    sf::Vector2f oldPos;
public:
    SelectionBoxComponent() = delete;
    explicit SelectionBoxComponent(Entity *p);

    // void update(const float &dt) override;
    // void render() override;
    void startSelection(const sf::Vector2f& pos);
    void continueSelection(const sf::Vector2f& pos);
    void endSelection();
};


#endif //CMAKESFMLPROJECT_SELECTION_BOX_H