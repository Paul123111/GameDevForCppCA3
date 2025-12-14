// #include "player.h"
// #include "levelSystem.h"
// #include "../eng/system_renderer.h"
// using namespace sf;
// using namespace std;
//
// Vector2f direction(0, 0);
// constexpr Keyboard::Key controls[4] = {
//     Keyboard::W, // Player Up
//     Keyboard::A, // Player Left
//     Keyboard::S, // Player Down
//     Keyboard::D, // Player Right
// };
//
// void Player::Update(const float &dt) {
//     // Move in four directions based on keys
//     // Pacman continues moving when keys not held
//     // and can't move diagonally
//     if (Keyboard::isKeyPressed(controls[0])) {
//         direction=Vector2f(0, -1);
//     }
//     if (Keyboard::isKeyPressed(controls[1])) {
//         direction=Vector2f(-1, 0);
//     }
//     if (Keyboard::isKeyPressed(controls[2])) {
//         direction=Vector2f(0, 1);
//     }
//     if (Keyboard::isKeyPressed(controls[3])) {
//         direction=Vector2f(1, 0);
//     }
//
//     move(direction * _speed * dt);
//
//     Entity::Update(dt);
// }
//
// Player::Player()
//     : _speed(200.0f), Entity(make_unique<CircleShape>(25.f)) {
//     _shape->setFillColor(Color::Yellow);
//     _shape->setOrigin(Vector2f(25.f, 25.f));
//     direction = Vector2f(0, 0);
//     setPosition(ls::getCenterPosOfTileType(LevelSystem::START));
// }
//
// void Player::Render() const {
//     Renderer::queue(_shape.get());
// }
//
// bool Player::AtEnd() {
//     return (ls::getTileAt(getPosition()) == ls::END);
// }