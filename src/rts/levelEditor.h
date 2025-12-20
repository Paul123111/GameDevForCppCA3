#ifndef CMAKESFMLPROJECT_LEVELEDITOR_H
#define CMAKESFMLPROJECT_LEVELEDITOR_H
#include "levelSystem.h"
#include "../../engine/scene.h"

extern std::shared_ptr<Scene> levelEditorScene;

class LevelEditorScene : public Scene {
private:
    // Tile::TILE_TYPE* _tiles = new Tile::TILE_TYPE[_width * _height];
    void placeTile(Tile* tile);
    void camera(const double& dt);
    bool _clickLock = false;
    int _cameraSpeed = 1000;
    //bool* _activeTiles = new bool[ls::get * _height]{false};
    //void displayTiles();
    //void setTile(sf::Vector2i pos, bool active);
    void saveLevel();
    std::vector<Tile*> _tiles;
    static std::string _file;
public:
    void update(const double& dt) override;
    void render() override;
    void load() override;
    void pollInput(const sf::Event &event) override;
    void addTiles(std::vector<Tile*> tiles);
    static void setFile(const std::string& file) { _file = file; }
};

#endif //CMAKESFMLPROJECT_LEVELEDITOR_H