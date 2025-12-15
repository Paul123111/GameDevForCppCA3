#include "astar.h"

#include <deque>
#include <float.h>
#include <queue>

std::queue<sf::Vector2f> AStar::FindPath(const TileGraph &graph, const sf::Vector2ul& start, const sf::Vector2ul& goal) {
    std::map<sf::Vector2ul, sf::Vector2ul> cameFrom;
    std::deque<sf::Vector2ul> open;
    std::queue<sf::Vector2f> path;

    const int w = graph.getWidth();
    float distance = FLT_MAX;

    open.push_back(start);
    while (!open.empty()) {
        sf::Vector2ul current = open.front();
        if (current == goal) {
            path.push(static_cast<sf::Vector2f>(current));
            while (cameFrom.count(current)) {
                current = cameFrom[current];
                path.push(static_cast<sf::Vector2f>(current));
            }
            return path;
        }
        open.pop_front();
        std::vector<int> neighbours = graph.getNeighbours(start.x, start.y);
        for (int i : neighbours) {
            sf::Vector2ul node(i%w, i/w);
            float newDistance = TileGraph::EuclidianDistance(node.x, node.y, goal.x, goal.y);
            if (newDistance < distance) {
                distance = newDistance;
                cameFrom.insert({node, current});
                if (std::find(open.begin(), open.end(), node) == open.end()) {
                    open.push_back(node);
                }
            }
        }
    }
    // empty queue
    return path;
}

