// #include "../pacman/pacman.h"
// #include "cmp_pickup.h"
//
// #include "cmp_actor_movement.h"
// #include "cmp_player_movement.h"
// #include "maths.h"
//
// PickupComponent::PickupComponent(Entity *p, bool big) : Component(p), _points(big ? 20.f : 2.f) {
//
// }
//
//
// void PickupComponent::update(const float& dt) {
//     if (_parent->is_fordeletion()) {
//         return;
//     }
//     for (auto& e : gameScene->getEnts()) { //every entity in the scene
//         if (sf::length(e->getPosition() - _parent->getPosition()) < 30.f) { //within 30.f unit of me
//             auto c = e->GetCompatibleComponent<ActorMovementComponent>(); //get the entity ActorMovementComponent, if it has one
//             if (c.size() != 0) { //if it has one
//                 // nom nom
//                 if (dynamic_cast<PlayerMovementComponent*>(c[0].get())) {
//                     GameScene::increaseScore(_points);
//                 }
//                 c[0]->setSpeed(c[0]->getSpeed()+_points); //speed the entity up
//                 _parent->setVisible(false);
//                 _parent->setForDelete(); //delete myself
//                 break;                   //stop looking
//             }
//         }
//     }
// }
