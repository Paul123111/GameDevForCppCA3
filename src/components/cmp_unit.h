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
#include "../states/unit_state.h"

// state machine for units - more states can added and swapped easily
struct UnitStateMachine {
    UnitState* const initial;
    UnitState* const idle;
    UnitState* const attack;
    const UnitState* current;
};

struct UnitProperties {
    float health;
    float range;
    float speed;
    float size;
    bool isPlayer;
    UnitStateMachine stateMachine;
    sf::IntRect textureRect;
};

class UnitComponent : public Component {
public:
    // movement and pathfinding
    void goToPoint(const sf::Vector2i& point, const double& dt);
    void setPath(const sf::Vector2i &point, const bool &chunk, const int &scale, const int &depth);
    void appendPath(const sf::Vector2i &point, const bool &chunk, const int &scale, const int &depth);
    std::shared_ptr<sf::Vector2f> closestUnit() const;
    sf::Vector2i nearestChunk(sf::Vector2i pos);
    void movement(const float& dt);

    // constructors and component
    explicit UnitComponent(Entity* p, const std::shared_ptr<TileGraph>& graph, const std::shared_ptr<TileGraph>& chunk,
        const std::vector<std::shared_ptr<Entity>>* units, const UnitProperties& prop, const BulletProperties& bProp);
    UnitComponent() = delete;
    void update(const float &dt) override;
    void render() override {}

    // getters and setters
    float getRange() const { return _range; }
    void setBulletPool(std::shared_ptr<GenericObjectPool<Bullet>> bullets) { _bullets = std::move(bullets); }
    std::shared_ptr<GenericObjectPool<Bullet>> getBulletPool() { return _bullets; }
    std::deque<sf::Vector2i> getPath() { return _path; }
    UnitStateMachine stateMachine;
    std::shared_ptr<PhysicsComponent> getBody() { return _body; }

    // attacks
    void fire(const sf::Vector2f& targetPos);
    void updateHitbox();
    const BulletProperties bullet;

    static UnitProperties parseUnitJson(const std::string &path, const std::function<UnitState *(std::string)> &func);
protected:
    // references to objects in game world
    std::shared_ptr<TileGraph> _graph;
    std::shared_ptr<TileGraph> _chunk;
    std::shared_ptr<GenericObjectPool<Bullet>> _bullets;
    const std::vector<std::shared_ptr<Entity>>* _units;
    std::shared_ptr<PhysicsComponent> _body;

    std::deque<sf::Vector2i> _path;
    sf::FloatRect _hitbox;

    // stats
    float _range = 200.f;
    float _speed = 100.f;
    float _health = 100.f;
    bool _player = false;
};


#endif //CMAKESFMLPROJECT_CMP_UNIT_H