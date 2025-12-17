// #ifndef CMAKESFMLPROJECT_PACMAN_H
// #define CMAKESFMLPROJECT_PACMAN_H
//
// #include <memory>
// #include "../engine/scene.h"
// #include "levelSystem.h"
//
// extern std::shared_ptr<Scene> gameScene;
// extern std::shared_ptr<Scene> menuScene;
//
// class MenuScene : public Scene {
// private:
//     sf::Text text;
//     sf::Font font;
//
// public:
//     MenuScene() = default;
//     void update(const double& dt) override;
//     void render() override;
//     void load() override;
// };
//
// class GameScene : public Scene {
// private:
//     sf::Text text;
//     sf::Text highScoreText;
//     sf::Clock clock;
//     sf::Font font;
//     std::shared_ptr<Entity> player;
//     std::vector<std::shared_ptr<Entity>> ghosts;
//     std::vector<std::shared_ptr<Entity>> nibbles;
//     static float score;
//     static float highScore;
//     void respawn();
//
// public:
//     GameScene() = default;
//     void update(const double& dt) override;
//     void render() override;
//     void load() override;
//     static void increaseScore(float points);
//     std::shared_ptr<Entity> makeNibble(const sf::Vector2ul& nl, bool big);
// };
//
// #endif //CMAKESFMLPROJECT_PACMAN_H