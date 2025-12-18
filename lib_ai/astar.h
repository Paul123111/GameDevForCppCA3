#ifndef CMAKESFMLPROJECT_ASTAR_H
#define CMAKESFMLPROJECT_ASTAR_H
#include <queue>

#include "../lib-graph/graph.h"
#include "maths.h"
#include <SFML/Graphics.hpp>


class AStar {
public:
    static std::deque<sf::Vector2i> FindPath(const TileGraph& graph, const sf::Vector2i& start, const sf::Vector2i& goal, const int& distance);
};


#endif //CMAKESFMLPROJECT_ASTAR_H