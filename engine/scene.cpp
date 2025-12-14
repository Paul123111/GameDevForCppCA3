#include "scene.h"

void Scene::render() {
    _ents.render();
}

void Scene::update(const double& dt) {
    _ents.update(dt);
}

std::vector<std::shared_ptr<Entity> > &Scene::getEnts() {
    return _ents.list;
}

void Scene::unload() {
    _ents.list.clear();
}