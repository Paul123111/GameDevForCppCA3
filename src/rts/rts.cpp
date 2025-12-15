#include "rts.h"

#include "levelSystem.h"
#include "../../engine/engine.h"
#include "../../engine/system_renderer.h"
#include "../components/selection_box.h"
#include "../eng/cmp_player_movement.h"
#include "../eng/cmp_sprite.h"

std::shared_ptr<Scene> rtsGameScene = std::make_shared<RtsGameScene>();

void RtsGameScene::load() {
    std::shared_ptr<Tile> wall = std::make_shared<Tile>('w', sf::Color::Red, Tile::WALL);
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

    {
        auto select = std::make_shared<Entity>();

        auto s = select->addComponent<SelectionBoxComponent>();

        _ents.list.push_back(select);
        _selectionBox = std::move(select);
    }

    respawn();
}

void RtsGameScene::update(const double &dt) {
    Scene::update(dt);
    if (_clickLock) { // lmb hold
        _selectionBox->GetCompatibleComponent<SelectionBoxComponent>()[0]->
                    continueSelection((sf::Vector2f) Engine::GetMousePosition());
    }
}

void RtsGameScene::render() {
    ls::Render(Renderer::get_window());
    Scene::render();
}

void RtsGameScene::respawn() {
    _clickLock = false;
    player->setPosition(ls::getTilePosition(ls::findTiles(Tile::START)[0])+sf::Vector2f(12.5f, 12.5f));
    std::cout << ls::findTiles(Tile::START)[0] << std::endl;
    player->GetCompatibleComponent<ActorMovementComponent>()[0]->setSpeed(150.f);
}

void RtsGameScene::pollInput(const sf::Event& event) {
    // Source - https://stackoverflow.com/a - for mouse click detection
    // Posted by Nazzel, modified by community. See post 'Timeline' for change history
    // Retrieved 2025-12-15, License - CC BY-SA 4.0

    if (event.type == sf::Event::MouseButtonPressed) //Mouse button Pressed
    {
        if (event.mouseButton.button == sf::Mouse::Left && !_clickLock)
        {
            _clickLock = true;
            _selectionBox->GetCompatibleComponent<SelectionBoxComponent>()[0]->
            startSelection((sf::Vector2f) Engine::GetMousePosition());
        }
    } // (event.type == sf::Event::MouseButtonPressed)

    if (event.type == sf::Event::MouseButtonReleased)
    {
        if (event.mouseButton.button == sf::Mouse::Left)
        {
            _selectionBox->GetCompatibleComponent<SelectionBoxComponent>()[0]->endSelection();
            _clickLock = false; //unlock when the button has been released.
        }
    } // (event.type == sf::Event::MouseButtonReleased)

    Scene::pollInput(event);
}

