#ifndef CMAKESFMLPROJECT_CMP_PLAYER_UNIT_H
#define CMAKESFMLPROJECT_CMP_PLAYER_UNIT_H
#include "cmp_unit.h"
#include "maths.h"


class LineComponent;

class PlayerUnitComponent : public UnitComponent {
protected:
    bool _selected = false;
    std::shared_ptr<LineComponent> _lines;
public:
    bool isSelected() const { return _selected; }
    void setSelected(bool s) { _selected = s; }
    void setLines(const std::shared_ptr<LineComponent>& l) { _lines = l; }
    std::shared_ptr<LineComponent> getLines() { return _lines; }
    explicit PlayerUnitComponent(Entity* p, const std::shared_ptr<TileGraph>& graph, const std::shared_ptr<TileGraph>& chunk,
        UnitState* initialState, const std::vector<std::shared_ptr<Entity>>* units);
    PlayerUnitComponent() = delete;
    void command(const sf::Vector2i& point);
    void update(const float &dt) override;
};


#endif //CMAKESFMLPROJECT_CMP_PLAYER_UNIT_H