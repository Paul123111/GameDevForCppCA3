#include "graph.h"

#include <complex>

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

void TileGraph::connectNodes(const int &x, const int &y, const int& direction) {
    int index = x + (y * _width);

    // 0b0001 - connection above
    // 0b0010 - connection below
    // 0b0100 - connection right
    // 0b1000 - connection left

    switch (direction) {
        case 0: { // connect to node above
            if (index-_width < 0) return;
            _nodes[index] = _nodes[index] | 0b0001;
            _nodes[index-_width] = _nodes[index-_width] | 0b0010;
        }
        case 1: { // connect to node to the right
            if (index+1 > _width * _height) return;
            _nodes[index] = _nodes[index] | 0b0100;
            _nodes[index+1] = _nodes[index+1] | 0b1000;
        }
        case 2: { // connect to node below
            if (index+_width > _width * _height) return;
            _nodes[index] = _nodes[index] | 0b0010;
            _nodes[index+_width] = _nodes[index+_width] | 0b0001;
        }
        case 3: { // connect to node to the left
            if (index-1 < 0) return;
            _nodes[index] = _nodes[index] | 0b1000;
            _nodes[index-1] = _nodes[index-1] | 0b0100;
        }
    }
}

bool* TileGraph::connectedNodes(const int &x, const int &y) const {
    int node = getNode(x, y);
    auto connectedNodes = new bool[4];

    // 0b0001 - connection above
    connectedNodes[0] = (node & 0b0001) != 0;
    // 0b0010 - connection below
    connectedNodes[1] = (node & 0b0010) != 0;
    // 0b0100 - connection right
    connectedNodes[2] = (node & 0b0100) != 0;
    // 0b1000 - connection left
    connectedNodes[3] = (node & 0b1000) != 0;

    return connectedNodes;
}

float TileGraph::EuclidianDistance(const int &x1, const int &y1, const int &x2, const int &y2) {
    return static_cast<float>(std::sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)));
}

// uses a lambda function to connect nodes together based on if the function is true
// function parameters: int index - index of node
// function output: bool - if true connect nodes
void TileGraph::connectWithCondition(const std::function<bool(int)>& func) {
    for (int i = 0; i < _width * _height; i++) {
        if (i-_width >= 0 && func(i-_width)) { // connect to node above
            _nodes[i] = _nodes[i] | 0b0001;
            _nodes[i-_width] = _nodes[i-_width] | 0b0010;
        }
        if (i+1 < _width * _height && func(i+1)) { // connect to node to the right
            _nodes[i] = _nodes[i] | 0b0100;
            _nodes[i+1] = _nodes[i+1] | 0b1000;
        }
        if (i+_width < _width * _height && func(i+_width)) { // connect to node below
            _nodes[i] = _nodes[i] | 0b0010;
            _nodes[i+_width] = _nodes[i+_width] | 0b0001;
        }
        if (i-1 >= 0 && func(i-1)) { // connect to node to the left
            _nodes[i] = _nodes[i] | 0b1000;
            _nodes[i-1] = _nodes[i-1] | 0b0100;
        }
    }
}

