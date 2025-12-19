#include "graph.h"

#include <complex>
#include <iostream>
#define ABOVE 0b0001
#define BELOW 0b0010
#define RIGHT 0b0100
#define LEFT 0b1000


TileGraph::TileGraph(const int width, const int height) : _width(width), _height(height) {
    _nodes = new uint8_t[width * height]{};
}

uint8_t TileGraph::getNode(const int& x, const int& y) const {
    return _nodes[(x + y * _width)];
}

bool TileGraph::nodeExists(const int &x, const int &y) const {
    const int i = x + (y * _width);
    return i >= 0 && i < _width * _height;
}

// TODO add break to switch case
void TileGraph::connectNodes(const int &x, const int &y, const int& direction) {
    int index = x + (y * _width);
    switch (direction) {
        case 0: { // connect to node above
            if (index-_width < 0) return;
            _nodes[index] = _nodes[index] | ABOVE;
            _nodes[index-_width] = _nodes[index-_width] | BELOW;
        }
        case 1: { // connect to node to the right
            if (index+1 > _width * _height) return;
            _nodes[index] = _nodes[index] | RIGHT;
            _nodes[index+1] = _nodes[index+1] | LEFT;
        }
        case 2: { // connect to node below
            if (index+_width > _width * _height) return;
            _nodes[index] = _nodes[index] | BELOW;
            _nodes[index+_width] = _nodes[index+_width] | ABOVE;
        }
        case 3: { // connect to node to the left
            if (index-1 < 0) return;
            _nodes[index] = _nodes[index] | LEFT;
            _nodes[index-1] = _nodes[index-1] | RIGHT;
        }
        default: break;
    }
}

bool* TileGraph::connectedNodes(const int &x, const int &y) const {
    int node = getNode(x, y);
    auto connectedNodes = new bool[4];

    // ABOVE - connection above
    connectedNodes[0] = (node & ABOVE) != 0 && (getNode(x, y-1) & BELOW) != 0;
    // BELOW - connection below
    connectedNodes[1] = (node & BELOW) != 0 && (getNode(x, y+1) & ABOVE) != 0;
    // RIGHT - connection right
    connectedNodes[2] = (node & RIGHT) != 0 && (getNode(x+1, y) & LEFT) != 0;
    // LEFT - connection left
    connectedNodes[3] = (node & LEFT) != 0 && (getNode(x-1, y) & RIGHT) != 0;

    return connectedNodes;
}

float TileGraph::EuclidianDistance(const int &x1, const int &y1, const int &x2, const int &y2) {
    return static_cast<float>(std::sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)));
}

int TileGraph::ManhattanDistance(const int &x1, const int &y1, const int &x2, const int &y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// uses a lambda function to connect nodes together based on if the function is true
// function parameters:
// int index - index of node
// int oldindex - current node being checked
// function output: bool - if true connect nodes
void TileGraph::connectWithCondition(const std::function<bool(int, int)>& func) {
    for (int i = 0; i < _width * _height; i++) {
        if (i-_width >= 0 && func(i-_width, i)) { // connect to node above
            _nodes[i] = _nodes[i] | ABOVE;
        }
        if (i+1 < _width * _height && func(i+1, i)) { // connect to node to the right
            _nodes[i] = _nodes[i] | RIGHT;
        }
        if (i+_width < _width * _height && func(i+_width, i)) { // connect to node below
            _nodes[i] = _nodes[i] | BELOW;
        }
        if (i-1 >= 0 && func(i-1, i)) { // connect to node to the left
            _nodes[i] = _nodes[i] | LEFT;
        }
    }
}

int* TileGraph::getAdjacentIndexes(const int &x, const int &y) const {
    int* adj = new int[4];
    // ABOVE - connection above
    adj[0] = x + ((y-1) * _width);
    // BELOW - connection below
    adj[1] = x + ((y+1) * _width);
    // RIGHT - connection right
    adj[2] = x+1 + (y * _width);
    // LEFT - connection left
    adj[3] = x-1 + (y * _width);
    return adj;
}

std::vector<int> TileGraph::getNeighbours(const int& x, const int& y) const {
    std::vector<int> neighbours;
    if (!validIndex(x, y)) {
        return neighbours;
    }
    bool* matrix = connectedNodes(x, y);
    int* adj = getAdjacentIndexes(x, y);
    for (int i = 0; i < 4; i++) {
        if (matrix[i]) {
            neighbours.push_back(adj[i]);
        }
    }
    delete adj;
    delete matrix;
    return neighbours;
}

bool TileGraph::validIndex(const int& x, const int& y) const {
    return x >= 0 && y >= 0 && x < _width && y < _height;
}

sf::Vector2f TileGraph::indexToCoord(const sf::Vector2i &vec, const float& tileSize) {
    return sf::Vector2f((vec.x * tileSize) + tileSize/2.f, (vec.y * tileSize) + tileSize/2.f);
}

sf::Vector2i TileGraph::coordToIndex(const sf::Vector2f &vec, const float &tileSize) {
    return sf::Vector2i(vec.x/tileSize, vec.y/tileSize);
}


