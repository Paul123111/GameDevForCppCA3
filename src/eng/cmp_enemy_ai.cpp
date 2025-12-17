// #include "cmp_enemy_ai.h"
//
// #include "levelSystem.h"
//
// using namespace sf;
//
// static const Vector2i directions[] = {{1, 0}, {0, 1}, {0, -1}, {-1, 0}};
// EnemyAIComponent::EnemyAIComponent(Entity* p)
//     : ActorMovementComponent(p) {
//     _direction = Vector2f(directions[(rand() % 4)]);
// }
//
// void EnemyAIComponent::update(const float &dt) {
//     //amount to move
//     const auto mva = (float)(dt * _speed);
//     //current position
//     const Vector2f pos = _parent->getPosition();
//     //next position
//     const Vector2f newpos = pos + _direction * mva;
//     //Inverse of our current direction
//     const Vector2i baddir = -1 * Vector2i(_direction);
//     //random new direction
//     Vector2i newdir = directions[(rand() % 4)];
//
//     switch(_state) {
//         case ROAMING:
//             if (ls::getTileAt(pos).getType() == Tile::WAYPOINT || ls::getTileAt(newpos).getType() == Tile::WALL) { //wall in front or at waypoint
//                 _state = ROTATING;
//             } else {
//                 move(_direction*mva);
//             }
//             break;
//
//         case ROTATING:
//             while (
//                 // Don't reverse
//                 newdir == baddir ||
//                 // and Don't pick a direction that will lead to a wall
//                 ls::getTile(Vector2ul(pos / 25.f + Vector2f(newdir))).getType() == Tile::WALL
//                 ) {
//                 newdir = directions[(rand() % 4)];
//             }
//             _direction = Vector2f(newdir);
//             _state = ROTATED;
//             break;
//
//         case ROTATED:
//             //have we left the waypoint?
//             if (ls::getTileAt(pos).getType() != Tile::WAYPOINT) {
//                 _state = ROAMING; // yes
//             }
//             move(_direction*mva); // no
//             break;
//     }
//     ActorMovementComponent::update(dt);
// }