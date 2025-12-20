#ifndef CMAKESFMLPROJECT_LEVELSYSTEM_H
#define CMAKESFMLPROJECT_LEVELSYSTEM_H

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <vector>
#include <map>
#include "maths.h"

#define ls LevelSystem

class Tile {
public:
    enum TILE_TYPE { EMPTY, WALL };
    //Tile(unsigned char name, const sf::Texture& texturePath, const sf::Color& color, const sf::IntRect& rect);
    Tile(unsigned char name, const sf::Vector2i& topleft, const TILE_TYPE& type);
    unsigned char getName() const { return _name; }
    // const sf::Texture& getTexture() const { return _tileTexture; }
    // const sf::Sprite& getSprite() const { return _sprite; }
    const sf::Color& getColor() const { return _color; }
    // const sf::IntRect& getRect() const { return _tileTextureRect; }
    const TILE_TYPE& getType() const { return _type; }
    const sf::Vector2f topleft;
private:
    unsigned char _name;
    // const sf::Texture& _tileTexture;
    // const sf::Sprite& _sprite;
    sf::Color _color;
    TILE_TYPE _type;
};

class LevelSystem {
public:
    //enum TILE { EMPTY, START, END, WALL, ENEMY, WAYPOINT };

    static void addTiles(std::vector<Tile*> tiles);
    static void loadLevelFile(const std::string&, float tileSize=100.f);
    static void Render(sf::RenderWindow &window);
    static sf::Color getColor(const Tile& t);
    // static void setColor(Tile t, sf::Color c);
    // Get Tile at grid coordinate
    static Tile getTile(sf::Vector2ul);
    // Get Screenspace coordinate of tile
    static sf::Vector2f getTilePosition(sf::Vector2ul);
    // get the tile at screenspace pos
    static Tile getTileAt(sf::Vector2f);
    static size_t getWidth();
    static size_t getHeight();
    static float getTileSize();
    // finds the coords of the center of the first tile of a specific tile type
    // mainly for finding start tile for player spawn
    static sf::Vector2f getCenterPosOfTileType(Tile::TILE_TYPE type);
    static std::vector<sf::Vector2ul> findTiles(Tile::TILE_TYPE type);
    static std::vector<Tile*> getAllTiles();
    static void createVertices();
    static void setTexture(const sf::Texture& texture) { _texture = texture; }
    static void placeTile(const int& index, Tile* t);
    static void clearTiles();

protected:
    static std::vector<Tile*> _tiles; //Internal array of tiles
    static size_t _width; // how many tiles wide is level
    static size_t _height; // how many tiles high is level
    static sf::Vector2f _offset; // Screenspace offset of level, when rendered
    static float _tileSize; // Screenspace size of each tile, when rendered
    static std::map<Tile, sf::Color> _colors; // colour to render each tile type
    static sf::VertexArray _texturePositions;
    static sf::Texture _texture;
    // static std::vector<Tile*> tileset;


    // array of sfml sprites of each tile
    static std::vector<std::unique_ptr<sf::Sprite>> _sprites;
    // generate the _sprites array
    static void buildSprites();

private:
    LevelSystem() = delete;
    ~LevelSystem() = delete;
};


#endif //CMAKESFMLPROJECT_LEVELSYSTEM_H