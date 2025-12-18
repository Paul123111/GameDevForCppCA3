#include "levelEditor.h"

#include <fstream>

#include "../../engine/engine.h"
#include "../eng/cmp_sprite.h"

std::shared_ptr<Scene> levelEditorScene = std::make_shared<LevelEditorScene>();

constexpr sf::Keyboard::Key cameraControls[4] = {
    sf::Keyboard::W, // Player Up
    sf::Keyboard::A, // Player Left
    sf::Keyboard::S, // Player Down
    sf::Keyboard::D, // Player Right
};

void LevelEditorScene::load() {
    Engine::SetBackground(sf::Color(184, 130, 6));
    Engine::SetCameraBounds({-5000, -5000, 20000, 20000});
}

void LevelEditorScene::render() {
    Scene::render();
}

void LevelEditorScene::update(const double& dt) {
    Scene::update(dt);
    camera(dt);
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
        setTile(Engine::GetMousePosition()/25, true);
        _clickLock = true;
    } else if (sf::Mouse::isButtonPressed(sf::Mouse::Right)) {
        setTile(Engine::GetMousePosition()/25, false);
    }
    displayTiles();
}

void LevelEditorScene::pollInput(const sf::Event &event) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::P)) {
        saveLevel();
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

void LevelEditorScene::displayTiles() {
    _ents.list.clear();
    for (int i = 0; i < _width; i++) {
        for (int j = 0; j < _height; j++) {
            if (_activeTiles[i*_width + j]) {
                placeTile(sf::Vector2i(j, i), Tile::WALL);
            }
        }
    }
}

void LevelEditorScene::setTile(sf::Vector2i pos, bool active) {
    // std::cout << pos << std::endl;
    _activeTiles[pos.x + pos.y*_width] = active;
}

void LevelEditorScene::saveLevel() {
    std::ofstream myfile;
    myfile.open ("level.txt");
    myfile.close();
    myfile.open ("level.txt", std::ios::out | std::ios::app);
    for (int i = 0; i < _width*_height; i++) {
        if (_activeTiles[i]) {
            myfile << "w";
        } else {
            myfile << "s";
        }
        if ((i+1)%_width == 0) {
            myfile << "\n";
        }
    }
    myfile.close();
}


void LevelEditorScene::placeTile(sf::Vector2i pos, Tile::TILE_TYPE tile) {
    auto tilePlace = std::make_shared<Entity>();
    auto s = tilePlace->addComponent<ShapeComponent>();
    s->setShape<sf::RectangleShape>(sf::Vector2f(25.f, 25.f));
    s->getShape().setFillColor(sf::Color::Green);
    s->getShape().setPosition(sf::Vector2f(pos*25));
    _ents.list.push_back(tilePlace);
}
