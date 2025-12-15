#ifndef CMAKESFMLPROJECT_GRAPH_H
#define CMAKESFMLPROJECT_GRAPH_H
#include <cstdint>
#include <functional>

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
public:
    // enum class CONNECT {ABOVE=0b0001, BELOW=0b0010, RIGHT=0b0100, LEFT=0b1000};
    // enum class DIRECTION {UP=0, RIGHT=1, DOWN=2, LEFT=3};

    TileGraph() = default;
    TileGraph(int width, int height);
    // void createNode(int x, int y);
    uint8_t getNode (const int& x, const int& y) const;
    void connectNodes(const int& x, const int& y, const int& direction);
    bool nodeExists(const int& x, const int& y) const;
    bool* connectedNodes(const int& x, const int& y) const;
    static float EuclidianDistance(const int& x1, const int& y1, const int& x2, const int& y2);
    void connectWithCondition(const std::function<bool(int)>& func);
};

#endif //CMAKESFMLPROJECT_GRAPH_H