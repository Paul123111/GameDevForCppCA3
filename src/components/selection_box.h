#ifndef CMAKESFMLPROJECT_SELECTION_BOX_H
#define CMAKESFMLPROJECT_SELECTION_BOX_H
#include "../eng/cmp_sprite.h"


class SelectionBoxComponent : public Component {
private:
    ShapeComponent _box;
public:
    SelectionBoxComponent() = delete;
    explicit SelectionBoxComponent(Entity *p);

    void update(const float &dt) override;
    void render() override;
};


#endif //CMAKESFMLPROJECT_SELECTION_BOX_H