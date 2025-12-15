#ifndef CMAKESFMLPROJECT_CMP_UNIT_H
#define CMAKESFMLPROJECT_CMP_UNIT_H
#include <queue>
#include <vector>

#include "ecm.h"
#include "../../lib-graph/graph.h"


class UnitComponent : public Component {
public:
    void goToPoint(const sf::Vector2f& point, const double& dt);
    void setPath(const TileGraph& graph, const sf::Vector2f& point);
    explicit UnitComponent(Entity* p);
    UnitComponent() = delete;
    void update(const float &dt) override;
    void render() override {}
protected:
    float _speed = 100.f;
    std::queue<sf::Vector2f> _path;
};


#endif //CMAKESFMLPROJECT_CMP_UNIT_H