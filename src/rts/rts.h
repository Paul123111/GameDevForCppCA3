#ifndef CMAKESFMLPROJECT_RTS_H
#define CMAKESFMLPROJECT_RTS_H
#include <memory>

#include "GenericObjectPool.h"
#include "../../lib-graph/graph.h"
#include "../components/cmp_shooting.h"
#include "../engine/scene.h"

struct UnitProperties;
extern std::shared_ptr<Scene> rtsGameScene;

class RtsGameScene : public Scene {
private:
    std::vector<std::shared_ptr<Entity>> _playerUnits;
    std::vector<std::shared_ptr<Entity>> _enemyUnits;
    std::shared_ptr<Entity> _selectionBox;
    int _selectedCount = 0;
    bool _clickLock = false;
    int _cameraSpeed = 200;
    float _winWait = 3.f;
    TileGraph _nodes;
    TileGraph _chunks;
    std::shared_ptr<GenericObjectPool<Bullet>> _bullets;

    static std::string _file;

    void respawn();
    void addUnit(const UnitProperties &prop, const BulletProperties &bProp, const sf::Vector2f &pos);
    void selectUnits();
    void graphVisual(TileGraph graph);
    void nodeLine(int x, int y, sf::Vector2f dir);
    void camera(const double& dt);
public:
    void update(const double& dt) override;
    void render() override;
    void load() override;
    void unload() override;
    void pollInput(const sf::Event &event) override;
    static void setFile(const std::string& file) { _file = file; }
    // virtual void unload() override;
};


#endif //CMAKESFMLPROJECT_RTS_H