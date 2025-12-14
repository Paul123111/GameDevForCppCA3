#ifndef CMAKESFMLPROJECT_SCENE_H
#define CMAKESFMLPROJECT_SCENE_H

#include "entity.h"

class Scene {
public:
    Scene() = default;
    virtual ~Scene() = default;
    virtual void update(double dt);
    virtual void render();
    virtual void load() = 0;
    std::vector<std::shared_ptr<Entity>> &getEnts();

protected:
    EntityManager _ents;
};


#endif //CMAKESFMLPROJECT_SCENE_H