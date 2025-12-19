#ifndef CMAKESFMLPROJECT_GRAPH_H
#define CMAKESFMLPROJECT_GRAPH_H
#include <cstdint>
#include <functional>

#include "SFML/System/Vector2.hpp"

// implementation details:

// TileGraph is a node graph for a grid
// it assumes every node can only be connected to the
// 4 nodes directly adjacent to it (not diagonal)

// a node is an int
// int stores data as bytes

// byte 1 - x position
// byte 2 - y position
// byte 3 - adjacency matrix

// createNode creates an unconnected node at (x,y)
// connectNodes takes a node coordinate and
// two bools - can find out which node is connected through this

// directions: (like a clock starting at 12, going clockwise 3 hours/step)
// 0 - up
// 1 - right
// 2 - down
// 3 - left

class TileGraph {
private:
    uint8_t* _nodes;
    int _width;
    int _height;
    bool validIndex(const int& x, const int& y) const;
public:
    TileGraph() = default;
    TileGraph(int width, int height);
    // void createNode(int x, int y);
    uint8_t getNode (const int& x, const int& y) const;
    void connectNodes(const int& x, const int& y, const int& direction);
    bool nodeExists(const int& x, const int& y) const;
    bool* connectedNodes(const int& x, const int& y) const;

    static float EuclidianDistance(const int& x1, const int& y1, const int& x2, const int& y2);
    static int ManhattanDistance(const int &x1, const int &y1, const int &x2, const int &y2);

    void connectWithCondition(const std::function<bool(int, int)>& func);
    int* getAdjacentIndexes(const int& x, const int& y) const;
    int getWidth() const { return _width; }
    std::vector<int> getNeighbours(const int& x, const int& y) const;
    static sf::Vector2f indexToCoord(const sf::Vector2i& vec, const float& tileSize);
    static sf::Vector2i coordToIndex(const sf::Vector2f& vec, const float& tileSize);
};

#endif //CMAKESFMLPROJECT_GRAPH_H