#include "levelSystem.h"
#include <fstream>
#include <iostream>

using namespace std;
using namespace sf;

std::vector<std::shared_ptr<Tile>> LevelSystem::_tiles;
size_t LevelSystem::_width;
size_t LevelSystem::_height;
Vector2f LevelSystem::_offset(0.0f, 0.0f);

float LevelSystem::_tileSize(100.f);
vector<std::unique_ptr<Sprite>> LevelSystem::_sprites;

vector<std::shared_ptr<Tile>> tileset;
VertexArray LevelSystem::_texturePositions;
Texture LevelSystem::_texture;

void LevelSystem::addTiles(const vector<shared_ptr<Tile>>& tiles) {
    for (const auto& t : tiles) {
        tileset.push_back(t);
    }
}

sf::Color LevelSystem::getColor(const Tile& t) {
    return t.getColor();
}

void LevelSystem::loadLevelFile(const std::string& path, float tileSize) {
    _tileSize = tileSize;
    size_t w = 0, h = 0;
    string buffer;

    // Load in file to buffer
    ifstream f(path);
    if (f.good()) {
        f.seekg(0, std::ios::end);
        buffer.resize(f.tellg());
        f.seekg(0);
        f.read(&buffer[0], buffer.size());
        f.close();
    } else {
        throw string("Couldn't open level file: " + path);
    }

    std::vector<std::shared_ptr<Tile>> temp_tiles;
    int oldI = 0;
    for (int i = 0; i < buffer.size(); ++i) {
        const char c = buffer[i];
        if (c == '\n') {
            if (w == 0) { // if we haven't written width yet
                w = i; // set width
            }
            std::cout << i-oldI << ", ";
            oldI = i;
            h++;
            continue;
        }
        for (auto t : tileset) {
            if (c == t->getName()) {
                temp_tiles.push_back(t);
                break;
            }
        }
    }
    if (temp_tiles.size() != (w * h)) {
        throw string("Can't parse level file: " + path);
    }
    //_tiles = std::make_shared<Tile[]>();
    // std::shared_ptr<Tile> _tiles[w * h];
    _tiles = std::vector<std::shared_ptr<Tile>>(w * h);
    _width = w; // set static class vars
    _height = h;
    std::copy(temp_tiles.begin(), temp_tiles.end(), &_tiles[0]);
    cout << "Level " << path << " Loaded. " << w << "x" << h << endl;
    buildSprites();
    createVertices();
}

void LevelSystem::createVertices() {
    _texturePositions = VertexArray(Quads, _width * _height * 4);
    int texSize = 16;
    float t = _tileSize;
    int w = _width;
    for (int i = 0; i < _width * _height * 4; i += 4) {
        float x = (i/4)%w;
        float y = (i/4)/w;
        switch (_tiles[i/4]->getType()) {
            case Tile::WALL: {
                _texturePositions[i].position = Vector2f(x*t, y*t);
                _texturePositions[i].texCoords = Vector2f(16, 0);

                _texturePositions[i+3].position = Vector2f(x*t+t, y*t);
                _texturePositions[i+3].texCoords = Vector2f(16+texSize, 0);

                _texturePositions[i+1].texCoords = Vector2f(16, texSize);
                _texturePositions[i+1].position = Vector2f(x*t, y*t+t);

                _texturePositions[i+2].texCoords = Vector2f(16+texSize, texSize);
                _texturePositions[i+2].position = Vector2f(x*t+t, y*t+t);
                break;
            }
            case Tile::EMPTY: {
                _texturePositions[i].position = Vector2f(x*t, y*t);
                _texturePositions[i].texCoords = Vector2f(16, 16);

                _texturePositions[i+1].texCoords = Vector2f(16, 16+texSize);
                _texturePositions[i+1].position = Vector2f(x*t, y*t+t);

                _texturePositions[i+2].texCoords = Vector2f(16+texSize, 16+texSize);
                _texturePositions[i+2].position = Vector2f(x*t+t, y*t+t);

                _texturePositions[i+3].position = Vector2f(x*t+t, y*t);
                _texturePositions[i+3].texCoords = Vector2f(16+texSize, 16);
                break;
            }
            default: {break;}
        }
    }
}


void LevelSystem::buildSprites() {
    _sprites.clear();
    for (size_t y = 0; y < LevelSystem::getHeight(); ++y) {
        for (size_t x = 0; x < LevelSystem::getWidth(); ++x) {
            // auto s = make_unique<RectangleShape>();
            // s->setPosition(getTilePosition({x, y}));
            // s->setSize(Vector2f(_tileSize, _tileSize));
            // s->setFillColor(getColor(getTile({x, y})));
            auto a = make_unique<Sprite>(getTile({x, y}).getSprite());
            a->setPosition(getTilePosition({x, y}));
            a->setScale(Vector2f(_tileSize/16.f, _tileSize/16.f));
            _sprites.push_back(std::move(a));
        }
    }
}

size_t LevelSystem::getWidth() {
    return _width;
}

size_t LevelSystem::getHeight() {
    return _height;
}

float LevelSystem::getTileSize() {
    return _tileSize;
}


Vector2f LevelSystem::getTilePosition(sf::Vector2ul p) {
    return (Vector2f(p.x, p.y) * _tileSize);
}

Tile LevelSystem::getTile(sf::Vector2ul p) {
    if (p.x > _width || p.y > _height) {
        throw string("Tile out of range: ") + to_string(p.x) + ", " + to_string(p.y) + ")";
    }
    return *_tiles.at((p.y * _width) + p.x);
}

Tile LevelSystem::getTileAt(Vector2f v) {
    auto a = v - _offset;
    if (a.x < 0 || a.y < 0) {
        throw string("Tile out of range");
    }
    return getTile(Vector2ul((v - _offset) / (_tileSize)));
}

void LevelSystem::Render(sf::RenderWindow &window) {
    // for (size_t i = 0; i < _width * _height; ++i) {
    //     window.draw(*_sprites[i]);
    // }
    window.draw(_texturePositions, &_texture);
}

sf::Vector2f LevelSystem::getCenterPosOfTileType(Tile::TILE_TYPE type) {
    for (int i = 0; i < _width * _height; ++i) {
        const Vector2f pos = getTilePosition(Vector2ul(i%_width, i/_width));
        if (getTileAt(pos).getType() == type) {
            return pos + Vector2f(_tileSize / 2, _tileSize / 2);
        }
    }
    // failsafe if no tile found
    return Vector2f(0.f, 0.f);
}

std::vector<sf::Vector2ul> LevelSystem::findTiles(Tile::TILE_TYPE type) {
    vector<Vector2ul> foundTiles;
    for (int i = 0; i < _width * _height; ++i) {
        const Vector2f pos = getTilePosition(Vector2ul(i%_width, i/_width));
        if (getTileAt(pos).getType() == type) {
            foundTiles.push_back(Vector2ul(pos / _tileSize));
        }
    }
    return foundTiles;
}

std::vector<std::shared_ptr<Tile>>& LevelSystem::getAllTiles() {
    return _tiles;
}

/////////////////////////
// Tile
/////////////////////////

Tile::Tile(unsigned char name, const Sprite& sprite, const TILE_TYPE& type):
    _name(name), _type(type), _sprite(sprite) {
}
