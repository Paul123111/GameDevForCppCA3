// #include "cmp_actor_movement.h"
// #include <LevelSystem.h>
//
// using namespace sf;
//
// void ActorMovementComponent::update(const float &dt) {
//
// }
//
// ActorMovementComponent::ActorMovementComponent(Entity* p)
//     : _speed(100.0f), Component(p) {}
//
// bool ActorMovementComponent::validMove(const sf::Vector2f& pos) {
//     return (LevelSystem::getTileAt(pos).getType() != Tile::WALL);
// }
//
// void ActorMovementComponent::move(const sf::Vector2f& p) {
//     auto pp = _parent->getPosition() + p;
//     if (validMove(pp)) {
//         _parent->setPosition(pp);
//     }
// }
//
// void ActorMovementComponent::move(float x, float y) {
//     move(Vector2f(x, y));
// }
// float ActorMovementComponent::getSpeed() const {
//     return _speed;
// }
//
// void ActorMovementComponent::setSpeed(float speed) {
//     _speed = speed;
// }
//
// // bool ActorMovementComponent::validMove(const sf::Vector2f& pos) {
// //     // checking multiple vectors to ensure player can't move halfway into wall
// //     // (which would occur if only the origin is checked)
// //     return (ls::getTileAt(pos + sf::Vector2f(r, r)) != ls::WALL) &&
// //         (ls::getTileAt(pos + sf::Vector2f(-r, r)) != ls::WALL)
// //             && (ls::getTileAt(pos + sf::Vector2f(r, -r)) != ls::WALL)
// //                 && (ls::getTileAt(pos + sf::Vector2f(-r, -r)) != ls::WALL);
// // }
