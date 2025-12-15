#ifndef CMAKESFMLPROJECT_ASTAR_H
#define CMAKESFMLPROJECT_ASTAR_H
#include <queue>

#include "../lib-graph/graph.h"
#include "maths.h"
#include <SFML/Graphics.hpp>


class AStar {
public:
    static std::queue<sf::Vector2f> FindPath(const TileGraph& graph, const sf::Vector2ul& start, const sf::Vector2ul& goal);
};


#endif //CMAKESFMLPROJECT_ASTAR_H