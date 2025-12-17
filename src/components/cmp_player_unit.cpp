#include "cmp_player_unit.h"

#include <chrono>

#include "levelSystem.h"

PlayerUnitComponent::PlayerUnitComponent(Entity* p, const std::shared_ptr<TileGraph>& graph, UnitState* initialState)
    : UnitComponent(p, graph, initialState) {}

void PlayerUnitComponent::command(const sf::Vector2i &point) {
    if (_selected) {
        _path = std::deque<sf::Vector2i>(); // clear queue
        setPath(point);
    }
}

// void PlayerUnitComponent::wander() {
//     sf::Vector2i newPos = sf::Vector2i(_parent->getPosition())/25+sf::Vector2i(rand()%5-2, rand()%5-2);
//     if (!_selected && _path.empty()) {
//         // auto t1 = std::chrono::high_resolution_clock::now();
//         setPath(sf::Vector2i(newPos));
//         // auto t2 = std::chrono::high_resolution_clock::now();
//         /* Getting number of milliseconds as an integer. */
//         // auto ms_int = std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1);
//
//         /* Getting number of milliseconds as a double. */
//         // std::chrono::duration<double, std::milli> ms_double = t2 - t1;
//
//         // std::cout << ms_int.count() << "ms\n";
//         // std::cout << ms_double.count() << "ms\n";
//     }
// }

void PlayerUnitComponent::update(const float &dt) {
    UnitComponent::update(dt);
    // wanderTimer -= dt;
    // if (wanderTimer <= 0.f) {
    //     wanderTimer = rand()%3;
    //     wander();
    // }
}

