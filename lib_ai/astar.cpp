#include "astar.h"

#include <deque>
#include <cfloat>

std::deque<sf::Vector2i> AStar::FindPath(const TileGraph &graph, const sf::Vector2i& start, const sf::Vector2i& goal,
    const int& distance, const int& max_depth) {
    std::map<sf::Vector2i, sf::Vector2i> cameFrom;
    std::deque<sf::Vector2i> open;
    std::deque<sf::Vector2i> closed;
    std::deque<sf::Vector2i> path;

    std::map<sf::Vector2i, float> gScore;
    gScore[start] = 0;

    std::map<sf::Vector2i, float> fScore;
    fScore[start] = TileGraph::ManhattanDistance(start.x, start.y, goal.x, goal.y);

    const int w = graph.getWidth();
    // std::cout << "GOAL" << goal << ": ";

    int depthCount = 0;

    open.push_back(start);
    while (!open.empty() && depthCount < max_depth) {
        sf::Vector2i current = open.front();
        for (sf::Vector2i c : open) {
            if (fScore[c] < fScore[current]) {
                current = c;
            }
        }
        depthCount++;
        // std::cout << "CURRENT" << current << fScore[current] << ": ";

        if (current == goal) {
            path.push_back(current);
            while (cameFrom.count(current)) {
                current = cameFrom[current];
                path.push_back(current);
            }
            return path;
        }
        open.erase(std::remove(open.begin(), open.end(), current), open.end());
        closed.push_back(current);
        std::vector<int> neighbours = graph.getNeighbours(current.x, current.y);

        for (int i : neighbours) {
            sf::Vector2i node(i%w, i/w);
            if (std::find(closed.begin(), closed.end(), node) != closed.end()) {
                // std::cout << node << "reject,";
                continue;
            }
            gScore.try_emplace(node, FLT_MAX);
            fScore.try_emplace(node, FLT_MAX);
            float newGScore = gScore[current] + distance;
            float newDistance = TileGraph::ManhattanDistance(node.x, node.y, goal.x, goal.y);

            if (newGScore < gScore[node]) {
                cameFrom.insert({node, current});
                gScore[node] = newGScore;
                fScore[node] = newDistance + newGScore;
                if (std::find(open.begin(), open.end(), node) == open.end()) {
                    open.push_front(node);
                }
            }

            //std::cout << node << ", ";
        }
    }
    // empty queue
    // std::cout << ": path failed" << std::endl;
    return path;
}

