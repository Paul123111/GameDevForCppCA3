#ifndef CMAKESFMLPROJECT_LEVELEDITOR_H
#define CMAKESFMLPROJECT_LEVELEDITOR_H
#include "levelSystem.h"
#include "../../engine/scene.h"

extern std::shared_ptr<Scene> levelEditorScene;

class LevelEditorScene : public Scene {
private:
    int _width = 200;
    int _height = 200;
    Tile::TILE_TYPE* _tiles = new Tile::TILE_TYPE[_width * _height];
    void placeTile(sf::Vector2i pos, Tile::TILE_TYPE tile);
    void camera(const double& dt);
    bool _clickLock = false;
    int _cameraSpeed = 1000;
    bool* _activeTiles = new bool[_width * _height]{false};
    void displayTiles();
    void setTile(sf::Vector2i pos, bool active);
    void saveLevel();
public:
    void update(const double& dt) override;
    void render() override;
    void load() override;
    void pollInput(const sf::Event &event) override;
};

#endif //CMAKESFMLPROJECT_LEVELEDITOR_H