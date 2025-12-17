// #include "ecm.h"
// #include "../engine/scene.h"
// #include "../engine/engine.h"
// #include "levelSystem.h"
// #include "pacman.h"
// #include <memory>
//
// #include "../eng/cmp_player_movement.h"
// #include "../eng/cmp_enemy_ai.h"
// #include "../eng/cmp_pickup.h"
// #include "../eng/cmp_sprite.h"
// #include "../engine/system_renderer.h"
// #define GHOSTS_COUNT 4
//
// class EnemyAIComponent;
// std::shared_ptr<Scene> gameScene = std::make_shared<GameScene>();
// std::shared_ptr<Scene> menuScene = std::make_shared<MenuScene>();
//
// //------------------------
// // MenuScene
// //------------------------
//
// void MenuScene::update(const double& dt) {
//     if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
//         Engine::ChangeScene(gameScene);
//     }
//     Scene::update(dt);
//     text.setString("Almost Pacman!");
// }
//
// void MenuScene::render() {
//     Renderer::queue(&text);
//     Scene::render();
// }
//
// void MenuScene::load() {
//     font.loadFromFile("res/fonts/font.ttf");
//     text.setFont(font);
//     text.setCharacterSize(40);
//     text.setPosition(sf::Vector2f(200, 300));
//     text.setString("Almost Pacman!");
// }
//
// //------------------------
// // GameScene
// //------------------------
//
// float GameScene::score = 0;
// float GameScene::highScore = 0;
//
// void GameScene::update(const double& dt) {
//     if (sf::Keyboard::isKeyPressed(sf::Keyboard::Tab)) {
//         Engine::ChangeScene(menuScene);
//     }
//
//     Scene::update(dt);
//     text.setString("Score: " + std::to_string(score));
//
//     for (auto& g : ghosts) {
//         if (length(g->getPosition() - player->getPosition()) < 30.f) {
//             respawn();
//         }
//     }
// }
//
// void GameScene::render() {
//     ls::Render(Renderer::get_window());
//     Renderer::queue(&text);
//     Renderer::queue(&highScoreText);
//     Scene::render();
// }
//
// void GameScene::load() {
//     std::shared_ptr<Tile> wall = std::make_shared<Tile>('w', sf::Color::Blue, Tile::WALL);
//     std::shared_ptr<Tile> empty = std::make_shared<Tile>(' ', sf::Color::Transparent, Tile::EMPTY);
//     std::shared_ptr<Tile> waypoint = std::make_shared<Tile>('+', sf::Color::Transparent, Tile::WAYPOINT);
//     std::shared_ptr<Tile> enemy = std::make_shared<Tile>('n', sf::Color::Transparent, Tile::ENEMY);
//     std::shared_ptr<Tile> start = std::make_shared<Tile>('s', sf::Color::Transparent, Tile::START);
//
//     ls::addTiles({wall, empty, start, waypoint, enemy});
//
//     ls::loadLevelFile("res/levels/pacman.txt", 25.f);
//
//     font.loadFromFile("res/fonts/font.ttf");
//     text.setFont(font);
//     text.setCharacterSize(25);
//     text.setPosition(sf::Vector2f(25, 724));
//     text.setString("Score: 0");
//     highScoreText.setFont(font);
//     highScoreText.setCharacterSize(25);
//     highScoreText.setPosition(sf::Vector2f(350, 724));
//     highScoreText.setString("High Score: " + std::to_string(highScore));
//
//     {
//         auto pl = std::make_shared<Entity>();
//
//         auto s = pl->addComponent<ShapeComponent>();
//         s->setShape<sf::CircleShape>(12.f);
//         s->getShape().setFillColor(sf::Color::Yellow);
//         s->getShape().setOrigin(12.f, 12.f);
//
//         pl->addComponent<PlayerMovementComponent>();
//
//         _ents.list.push_back(pl);
//         player = std::move(pl);
//     }
//
//     const sf::Color ghost_cols[]{{208, 62, 25},    // red Blinky
//                                {219, 133, 28},   // orange Clyde
//                                {70, 191, 238},   // cyan Inky
//                                {234, 130, 229}}; // pink Pinky
//
//     for (int i = 0; i < GHOSTS_COUNT; i++) {
//         auto ghost = std::make_shared<Entity>();
//
//         auto s = ghost->addComponent<ShapeComponent>();
//         s->setShape<sf::CircleShape>(12.f);
//         s->getShape().setFillColor(ghost_cols[i % 4]);
//         s->getShape().setOrigin(12.f, 12.f);
//
//         ghost->addComponent<EnemyAIComponent>();
//
//         ghosts.push_back(ghost);
//         _ents.list.push_back(ghost);
//     }
//
//     respawn();
// }
//
// void GameScene::respawn() {
//     // clear any remaining nibbles
//     for (auto n : nibbles) {
//         n->setForDelete();
//         n.reset();
//     }
//     nibbles.clear();
//     if (_ents.list.size() > GHOSTS_COUNT+1) {
//         _ents.list.erase(_ents.list.begin()+GHOSTS_COUNT+1, _ents.list.end());
//     }
//
//     //white nibbles
//     auto nibbleLoc = LevelSystem::findTiles(Tile::EMPTY);
//     for (const auto& nl : nibbleLoc) {
//         auto cherry = makeNibble(nl, false);
//         //add to _ents and nibbles list
//         nibbles.push_back(cherry);
//         _ents.list.push_back(cherry);
//     }
//
//     //blue nibbles
//     nibbleLoc = LevelSystem::findTiles(Tile::WAYPOINT);
//     for (const auto& nl : nibbleLoc) {
//         auto cherry = makeNibble(nl, true);
//         //add to _ents and nibbles list
//         nibbles.push_back(cherry);
//         _ents.list.push_back(cherry);
//     }
//
//     player->setPosition(ls::getTilePosition(ls::findTiles(Tile::START)[0])+sf::Vector2f(12.5f, 12.5f));
//     std::cout << ls::findTiles(Tile::START)[0] << std::endl;
//     player->GetCompatibleComponent<ActorMovementComponent>()[0]->setSpeed(150.f);
//
//     auto ghost_spawns = ls::findTiles(Tile::ENEMY);
//     for (auto& g : ghosts) {
//         g->setPosition(
//              ls::getTilePosition(ghost_spawns[rand() % ghost_spawns.size()])
//              +sf::Vector2f(20.f, 20.f));
//         g->GetCompatibleComponent<ActorMovementComponent>()[0]->setSpeed(100.f);
//     }
//     if (highScore < score) {
//         highScore = score;
//         highScoreText.setString("High Score: " + std::to_string(highScore));
//     }
//     score = 0;
// }
//
// std::shared_ptr<Entity> GameScene::makeNibble(const sf::Vector2ul &nl, bool big) {
//     auto cherry = std::make_shared<Entity>();
//
//     auto s = cherry->addComponent<ShapeComponent>();
//     float size = big ? 12.f : 5.f;
//     s->setShape<sf::CircleShape>(size);
//     s->getShape().setFillColor(big ? sf::Color(120, 120, 255) : sf::Color::White);
//     s->getShape().setOrigin(size, size);
//
//     cherry->addComponent<PickupComponent>(big);
//     cherry->setPosition(ls::getTilePosition(nl) + sf::Vector2f(12.f, 12.f));
//     return cherry;
// }
//
// void GameScene::increaseScore(float points) {
//     score += points;
// }
//
//
