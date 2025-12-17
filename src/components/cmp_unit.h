#ifndef CMAKESFMLPROJECT_CMP_UNIT_H
#define CMAKESFMLPROJECT_CMP_UNIT_H
#include <queue>
#include <vector>

#include "cmp_physics.h"
#include "ecm.h"
#include "maths.h"
#include "../../lib-graph/graph.h"


class UnitState;

class UnitComponent : public PhysicsComponent {
public:
    void goToPoint(const sf::Vector2i& point, const double& dt);
    std::deque<sf::Vector2i> getPath() { return _path; }
    void setPath(const sf::Vector2i& point);
    explicit UnitComponent(Entity* p, const std::shared_ptr<TileGraph>& graph, UnitState* initialState,  const std::vector<std::shared_ptr<Entity>>* units);
    UnitComponent() = delete;
    void update(const float &dt) override;
    void render() override {}
    void move(const sf::Vector2f&);
    void setState(UnitState* unitState) { _state = unitState; }
    std::shared_ptr<sf::Vector2f> closestUnit() const;
protected:
    std::shared_ptr<TileGraph> _graph;
    bool validMove(const sf::Vector2f&);
    float _speed = 100.f;
    std::deque<sf::Vector2i> _path;
    UnitState* _state;
    float _range = 100.f;
    const std::vector<std::shared_ptr<Entity>>* _units;
};


#endif //CMAKESFMLPROJECT_CMP_UNIT_H