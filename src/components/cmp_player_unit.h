#ifndef CMAKESFMLPROJECT_CMP_PLAYER_UNIT_H
#define CMAKESFMLPROJECT_CMP_PLAYER_UNIT_H
#include "cmp_unit.h"
#include "maths.h"


class PlayerUnitComponent : public UnitComponent {
protected:
    bool _selected = false;
    float wanderTimer = 2.f;
public:
    bool isSelected() const { return _selected; }
    void setSelected(bool s) { _selected = s; }
    explicit PlayerUnitComponent(Entity* p, const std::shared_ptr<TileGraph>& graph, UnitState* initialState);
    PlayerUnitComponent() = delete;
    void command(const sf::Vector2i& point);
    //void wander();
    void update(const float &dt) override;
};


#endif //CMAKESFMLPROJECT_CMP_PLAYER_UNIT_H