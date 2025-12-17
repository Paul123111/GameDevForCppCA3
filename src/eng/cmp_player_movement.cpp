// #include "cmp_player_movement.h"
//
// using namespace sf;
//
// constexpr Keyboard::Key controls[4] = {
//     Keyboard::W, // Player Up
//     Keyboard::A, // Player Left
//     Keyboard::S, // Player Down
//     Keyboard::D, // Player Right
// };
//
// PlayerMovementComponent::PlayerMovementComponent(Entity* p)
//     : ActorMovementComponent(p) {}
//
// void PlayerMovementComponent::update(const float &dt) {
//     if (!_parent->isAlive()) {
//         return;
//     }
//     ActorMovementComponent::update(dt);
//
//     if (!_selected) return;
//     Vector2f direction(0, 0);
//
//     // Move in four directions based on keys
//     if (Keyboard::isKeyPressed(controls[0])) {
//         direction+=Vector2f(0, -1);
//     } else if (Keyboard::isKeyPressed(controls[2])) {
//         direction+=Vector2f(0, 1);
//     }
//
//     if (Keyboard::isKeyPressed(controls[1])) {
//         direction+=Vector2f(-1, 0);
//     } else if (Keyboard::isKeyPressed(controls[3])) {
//         direction+=Vector2f(1, 0);
//     }
//
//     move(direction * _speed * dt);
// }
