// #include "../ghost.h"
// #include "levelSystem.h"
// #include "../eng/system_renderer.h"
// using namespace sf;
// using namespace std;
//
// void Ghost::Update(const float &dt) {
//     // Move in four directions based on keys
//     // Pacman continues moving when keys not held
//     // and can't move diagonally
//     const int rand = std::rand()%4;
//     switch (rand) {
//         case 0: direction=Vector2f(0, -1); break;
//         case 1: direction=Vector2f(-1, 0); break;
//         case 2: direction=Vector2f(0, 1); break;
//         case 3: direction=Vector2f(1, 0); break;
//     }
//
//     move(direction * _speed * dt);
//
//     Entity::Update(dt);
// }
//
// Ghost::Ghost()
//     : _speed(100.0f), Entity(make_unique<CircleShape>(25.f)) {
//     _shape->setFillColor(Color::Red);
//     _shape->setOrigin(Vector2f(25.f, 25.f));
//     std::srand(time(0));
//     direction = Vector2f(0, 0);
//     setPosition(ls::getCenterPosOfTileType(LevelSystem::START));
// }
//
// void Ghost::Render() const {
//     Renderer::queue(_shape.get());
// }