#ifndef CMAKESFMLPROJECT_CMP_UNIT_H
#define CMAKESFMLPROJECT_CMP_UNIT_H
#include <queue>
#include <vector>

#include "ecm.h"
#include "maths.h"
#include "../../lib-graph/graph.h"


class UnitComponent : public Component {
public:
    void goToPoint(const sf::Vector2i& point, const double& dt);
    void setPath(const TileGraph& graph, const sf::Vector2i& point);
    explicit UnitComponent(Entity* p);
    UnitComponent() = delete;
    void update(const float &dt) override;
    void render() override {}
    void move(const sf::Vector2f&);
protected:
    bool validMove(const sf::Vector2f&);
    float _speed = 100.f;
    std::deque<sf::Vector2i> _path;
};


#endif //CMAKESFMLPROJECT_CMP_UNIT_H