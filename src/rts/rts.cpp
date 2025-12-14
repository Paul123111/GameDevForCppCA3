#include "rts.h"

#include "levelSystem.h"
#include "../../engine/system_renderer.h"
#include "../eng/cmp_player_movement.h"
#include "../eng/cmp_sprite.h"

std::shared_ptr<Scene> rtsGameScene = std::make_shared<RtsGameScene>();

void RtsGameScene::load() {
    std::shared_ptr<Tile> wall = std::make_shared<Tile>('w', sf::Color::Blue, Tile::WALL);
    std::shared_ptr<Tile> empty = std::make_shared<Tile>(' ', sf::Color::Transparent, Tile::EMPTY);
    std::shared_ptr<Tile> waypoint = std::make_shared<Tile>('+', sf::Color::Transparent, Tile::WAYPOINT);
    std::shared_ptr<Tile> enemy = std::make_shared<Tile>('n', sf::Color::Transparent, Tile::ENEMY);
    std::shared_ptr<Tile> start = std::make_shared<Tile>('s', sf::Color::Transparent, Tile::START);

    ls::addTiles({wall, empty, start, waypoint, enemy});

    ls::loadLevelFile("res/levels/pacman.txt", 25.f);

    {
        auto pl = std::make_shared<Entity>();

        auto s = pl->addComponent<ShapeComponent>();
        s->setShape<sf::CircleShape>(12.f);
        s->getShape().setFillColor(sf::Color::Yellow);
        s->getShape().setOrigin(12.f, 12.f);

        pl->addComponent<PlayerMovementComponent>();

        _ents.list.push_back(pl);
        player = std::move(pl);
    }

    respawn();
}

void RtsGameScene::update(const double &dt) {
    Scene::update(dt);
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
    {
        // left click...
        std::cout << "hi" << std::endl;
    }
}

void RtsGameScene::render() {
    ls::Render(Renderer::get_window());
    Scene::render();
}

void RtsGameScene::respawn() {
    player->setPosition(ls::getTilePosition(ls::findTiles(Tile::START)[0])+sf::Vector2f(12.5f, 12.5f));
    std::cout << ls::findTiles(Tile::START)[0] << std::endl;
    player->GetCompatibleComponent<ActorMovementComponent>()[0]->setSpeed(150.f);
}

void RtsGameScene::pollInput(const sf::Event& event) {
    Scene::pollInput(event);
    static bool lock_click = false; // Create a bool variable for locking the click.
    if (event.type == sf::Event::MouseButtonPressed) //Mouse button Pressed
    {
        std::cout << "lmb-pressed" << std::endl;
        if (event.mouseButton.button == sf::Mouse::Left && lock_click != true) //specifies
        {
            /* your code here*/
            std::cout << "lmb-pressed" << std::endl; // usually this will show in a  loop because is being pressed;
            lock_click = true; //And now, after all your code, this will lock the loop and not print "lmb" in a x held time.
            /* or here idk */
        }
    }

    if (event.type == sf::Event::MouseButtonReleased) //Mouse button Released now.
    {
        if (event.mouseButton.button == sf::Mouse::Left) //specifies the held button       again. (You can make a variable for that if you want)
        {
            std::cout << "lmb-released" << std::endl;
            lock_click = false; //unlock when the button has been released.
        }
    } //Released Scope
}

