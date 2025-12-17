// #ifndef CMAKESFMLPROJECT_CMP_ACTOR_MOVEMENT_H
// #define CMAKESFMLPROJECT_CMP_ACTOR_MOVEMENT_H
//
// #include <ecm.h>
//
// class ActorMovementComponent : public Component {
// protected:
//     bool validMove(const sf::Vector2f&);
//     float _speed;
//
// public:
//     explicit ActorMovementComponent(Entity* p);
//     ActorMovementComponent() = delete;
//
//     float getSpeed() const;
//     void setSpeed(float speed);
//
//     void move(const sf::Vector2f&);
//     void move(float x, float y);
//
//     void render() override {}
//     void update(const float &dt) override;
// };
//
//
// #endif //CMAKESFMLPROJECT_CMP_ACTOR_MOVEMENT_H