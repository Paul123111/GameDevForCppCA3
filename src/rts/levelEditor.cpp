#include "levelEditor.h"

#include <fstream>

#include "menuScene.h"
#include "system_renderer.h"
#include "system_resources.h"
#include "../../engine/engine.h"
#include "../../lib-graph/graph.h"
#include "../eng/cmp_sprite.h"

std::shared_ptr<Scene> levelEditorScene = std::make_shared<LevelEditorScene>();

int currentTile = 0;

sf::Sprite currentSprite;

std::string LevelEditorScene::_file = "res/levels/smalllevel.txt";

std::unique_ptr<Tile> topWall = std::make_unique<Tile>('w', sf::Vector2i(16, 0), Tile::WALL);
std::unique_ptr<Tile> leftWall = std::make_unique<Tile>('b', sf::Vector2i(0, 16), Tile::WALL);
std::unique_ptr<Tile> rightWall = std::make_unique<Tile>('c', sf::Vector2i(16, 80), Tile::WALL);
std::unique_ptr<Tile> bottomWall = std::make_unique<Tile>('d', sf::Vector2i(80, 32), Tile::WALL);

std::unique_ptr<Tile> topLeftCorner = std::make_unique<Tile>('e', sf::Vector2i(0, 80), Tile::WALL);
std::unique_ptr<Tile> topRightCorner = std::make_unique<Tile>('f', sf::Vector2i(48, 80), Tile::WALL);
std::unique_ptr<Tile> bottomLeftCorner = std::make_unique<Tile>('g', sf::Vector2i(0, 64), Tile::WALL);
std::unique_ptr<Tile> bottomRightCorner = std::make_unique<Tile>('h', sf::Vector2i(80, 64), Tile::WALL);

std::unique_ptr<Tile> skeleton = std::make_unique<Tile>('S', sf::Vector2i(96, 0), Tile::EMPTY);
std::unique_ptr<Tile> bigSkeleton = std::make_unique<Tile>('L', sf::Vector2i(160-32, 0), Tile::EMPTY);
std::unique_ptr<Tile> vampire = std::make_unique<Tile>('V', sf::Vector2i(112, 0), Tile::EMPTY);
std::unique_ptr<Tile> priest = std::make_unique<Tile>('P', sf::Vector2i(96, 16), Tile::EMPTY);
std::unique_ptr<Tile> knight = std::make_unique<Tile>('K', sf::Vector2i(112, 16), Tile::EMPTY);

std::unique_ptr<Tile> wall = std::make_unique<Tile>('i', sf::Vector2i(160-32, 116), Tile::WALL);
std::unique_ptr<Tile> empty = std::make_unique<Tile>(' ', sf::Vector2i(16, 16), Tile::EMPTY);

constexpr sf::Keyboard::Key cameraControls[4] = {
    sf::Keyboard::W, // Player Up
    sf::Keyboard::A, // Player Left
    sf::Keyboard::S, // Player Down
    sf::Keyboard::D, // Player Right
};

auto tileset2 = Resources::get<sf::Texture>("Dungeon_Tileset.png");

void LevelEditorScene::load() {
    Engine::SetBackground(sf::Color(37, 19, 26));
    Engine::SetCameraBounds({-5000, -5000, 20000, 20000});

    ls::setTexture(*tileset2);
    ls::addTiles({topWall.get(), leftWall.get(), rightWall.get(),
        bottomWall.get(), wall.get(), topLeftCorner.get(), topRightCorner.get(),
        bottomRightCorner.get(), bottomLeftCorner.get(), empty.get(), skeleton.get(),
        vampire.get(), priest.get(), knight.get(), bigSkeleton.get()});
    addTiles({topWall.get(), leftWall.get(), rightWall.get(),
        bottomWall.get(), wall.get(), topLeftCorner.get(), topRightCorner.get(),
        bottomRightCorner.get(), bottomLeftCorner.get(), skeleton.get(),
        vampire.get(), priest.get(), knight.get(), bigSkeleton.get()});
    ls::loadLevelFile(_file, 25.f);
}

void LevelEditorScene::render() {
    ls::Render(*Engine::GetWindow());
    Renderer::queue(&currentSprite);
    Scene::render();
}

void LevelEditorScene::update(const double& dt) {
    Scene::update(dt);
    camera(dt);
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
        //setTile(Engine::GetMousePosition()/25, true);
        placeTile(_tiles[currentTile]);
        _clickLock = true;
    } else if (sf::Mouse::isButtonPressed(sf::Mouse::Right)) {
        //setTile(Engine::GetMousePosition()/25, false);
        placeTile(empty.get());
    }
    currentSprite.setPosition(Engine::GetCameraPosition({0, 0}));
}

void LevelEditorScene::pollInput(const sf::Event &event) {
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::P) {
        saveLevel();
    }
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Q) {
        Engine::ChangeScene(rtsMenuScene);
    }
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space) {
        currentTile++;
        if (currentTile >= _tiles.size()) {
            currentTile = 0;
        }
        currentSprite.setTexture(*tileset2);
        sf::Vector2i topleft(_tiles[currentTile]->topleft);
        currentSprite.setTextureRect({topleft.x, topleft.y, 16, 16});
        currentSprite.setScale(4, 4);
    }
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Z) {
        currentTile--;
        if (currentTile < 0) {
            currentTile = _tiles.size()-1;
        }
        currentSprite.setTexture(*tileset2);
        sf::Vector2i topleft(_tiles[currentTile]->topleft);
        currentSprite.setTextureRect({topleft.x, topleft.y, 16, 16});
        currentSprite.setScale(4, 4);
    }
    Scene::pollInput(event);
}

void LevelEditorScene::camera(const double &dt) {
    sf::Vector2f direction(0, 0);

    // Move in four directions based on keys
    if (sf::Keyboard::isKeyPressed(cameraControls[0])) {
        direction+=sf::Vector2f(0, -1);
    } else if (sf::Keyboard::isKeyPressed(cameraControls[2])) {
        direction+=sf::Vector2f(0, 1);
    }

    if (sf::Keyboard::isKeyPressed(cameraControls[1])) {
        direction+=sf::Vector2f(-1, 0);
    } else if (sf::Keyboard::isKeyPressed(cameraControls[3])) {
        direction+=sf::Vector2f(1, 0);
    }

    Engine::MoveCamera(direction * (float) _cameraSpeed * (float) dt);
}

void LevelEditorScene::saveLevel() {
    std::ofstream myfile;
    myfile.open ("res/levels/customlevel.txt");
    myfile.close();
    myfile.open ("res/levels/customlevel.txt", std::ios::out | std::ios::app);
    for (int i = 0; i < ls::getAllTiles().size(); i++) {
        myfile << ls::getAllTiles()[i]->getName();
        if ((i+1)%ls::getWidth() == 0) {
            myfile << "\n";
        }
    }
    myfile.close();
    std::cout << "level saved!" << std::endl;
}


void LevelEditorScene::placeTile(Tile* tile) {
    sf::Vector2i pos = Engine::GetMousePosition()/static_cast<int>(ls::getTileSize());
    if (pos.x + (pos.y*ls::getWidth()) < ls::getAllTiles().size() && pos.x + (pos.y*ls::getWidth()) >= 0) {
        ls::placeTile(pos.x + (pos.y*ls::getWidth()), tile);
        ls::createVertices();
    }
}

void LevelEditorScene::addTiles(std::vector<Tile*> tiles) {
    for (auto t: tiles) {
        _tiles.push_back(t);
    }
}
