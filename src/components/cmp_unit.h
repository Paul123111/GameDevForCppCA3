#ifndef CMAKESFMLPROJECT_CMP_UNIT_H
#define CMAKESFMLPROJECT_CMP_UNIT_H
#include <queue>
#include <utility>
#include <vector>

#include "cmp_physics.h"
#include "cmp_shooting.h"
#include "ecm.h"
#include "GenericObjectPool.h"
#include "maths.h"
#include "../../lib-graph/graph.h"


class UnitState;

class UnitComponent : public PhysicsComponent {
public:
    void goToPoint(const sf::Vector2i& point, const double& dt);
    std::deque<sf::Vector2i> getPath() { return _path; }
    void setPath(const sf::Vector2i& point, const bool& chunk, const int& scale);
    void appendPath(const sf::Vector2i& point, const bool& chunk, const int& scale);
    explicit UnitComponent(Entity* p, const std::shared_ptr<TileGraph>& graph, const std::shared_ptr<TileGraph>& chunk,
        UnitState* initialState,  const std::vector<std::shared_ptr<Entity>>* units);
    UnitComponent() = delete;
    void update(const float &dt) override;
    void render() override {}
    void move(const sf::Vector2f&);
    void setState(UnitState* unitState) { _state = unitState; }
    float getRange() const { return _range; }
    std::shared_ptr<sf::Vector2f> closestUnit() const;
    sf::Vector2i nearestChunk(sf::Vector2i pos);
    void setBulletPool(std::shared_ptr<GenericObjectPool<Bullet>> bullets) { _bullets = std::move(bullets); }
    std::shared_ptr<GenericObjectPool<Bullet>> getBulletPool() { return _bullets; }
    void fire(const sf::Vector2f& targetPos);
protected:
    std::shared_ptr<TileGraph> _graph;
    std::shared_ptr<TileGraph> _chunk;
    bool validMove(const sf::Vector2f&);
    float _speed = 100.f;
    std::deque<sf::Vector2i> _path;
    UnitState* _state;
    float _range = 200.f;
    std::shared_ptr<GenericObjectPool<Bullet>> _bullets;
    const std::vector<std::shared_ptr<Entity>>* _units;
};


#endif //CMAKESFMLPROJECT_CMP_UNIT_H