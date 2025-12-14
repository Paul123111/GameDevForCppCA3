#ifndef CMAKESFMLPROJECT_SCENE_H
#define CMAKESFMLPROJECT_SCENE_H

#include "ecm.h"

struct EntityManager {
    std::vector<std::shared_ptr<Entity>> list;
    void update(double dt) const;
    void render() const;
};

class Scene {
public:
    Scene() = default;
    virtual ~Scene() = default;
    virtual void update(const double& dt);
    virtual void pollInput(const sf::Event& event) {}
    virtual void render();
    virtual void load() = 0;
    virtual void unload();
    std::vector<std::shared_ptr<Entity>> &getEnts();

protected:
    EntityManager _ents;
};

#endif //CMAKESFMLPROJECT_SCENE_H