#ifndef CMAKESFMLPROJECT_CMP_PLAYER_UNIT_H
#define CMAKESFMLPROJECT_CMP_PLAYER_UNIT_H
#include "cmp_unit.h"
#include "maths.h"


class PlayerUnitComponent : public UnitComponent {
protected:
    bool _selected = false;
public:
    bool isSelected() const { return _selected; }
    void setSelected(bool s) { _selected = s; }
    explicit PlayerUnitComponent(Entity* p);
    PlayerUnitComponent() = delete;
    void command(const TileGraph& graph, const sf::Vector2i& point);
};


#endif //CMAKESFMLPROJECT_CMP_PLAYER_UNIT_H