#include "rts.h"

#include "levelSystem.h"
#include "menuScene.h"
#include "system_resources.h"
#include "../../engine/engine.h"
#include "../../engine/system_renderer.h"
#include "../components/cmp_physics.h"
#include "../components/cmp_unit.h"
#include "../components/selection_box.h"
#include "../components/cmp_player_unit.h"
#include "../eng/cmp_audio.h"
#include "../eng/cmp_sprite.h"
#include "../states/attack_state.h"
#include "../states/command_state.h"
#include "../states/wander_state.h"

#define UNIT_CAP 300
#define SELECT_CAP 20

std::shared_ptr<Scene> rtsGameScene = std::make_shared<RtsGameScene>();
std::string RtsGameScene::_file = "res/levels/bigbattle.txt";

constexpr sf::Keyboard::Key cameraControls[4] = {
    sf::Keyboard::W, // Player Up
    sf::Keyboard::A, // Player Left
    sf::Keyboard::S, // Player Down
    sf::Keyboard::D, // Player Right
};

auto animations = Resources::get<sf::Texture>("spritesheetCharacters.png");

std::unique_ptr<UnitState> wander = std::make_unique<WanderState>();
std::unique_ptr<UnitState> still = std::make_unique<WanderState>();
std::unique_ptr<UnitState> melee = std::make_unique<MeleeAttackState>();
std::unique_ptr<UnitState> ranged = std::make_unique<RangedAttackState>();
std::unique_ptr<UnitState> explore = std::make_unique<ExploreState>();
std::unique_ptr<UnitState> command = std::make_unique<CommandState>();

std::shared_ptr<sf::SoundBuffer> hurt = Resources::get<sf::SoundBuffer>("hurt.wav");
std::shared_ptr<sf::SoundBuffer> death = Resources::get<sf::SoundBuffer>("death.wav");
std::shared_ptr<sf::Sound> hurtSound = std::make_shared<sf::Sound>(*hurt);
std::shared_ptr<sf::Sound> deathSound = std::make_shared<sf::Sound>(*death);


void RtsGameScene::load() {
    auto characters = Resources::get<sf::Texture>("Dungeon_Character_2.png");
    auto tileset = Resources::get<sf::Texture>("Dungeon_Tileset.png");

    std::unique_ptr<Tile> topWall = std::make_unique<Tile>('w', sf::Vector2i(16, 0), Tile::WALL);
    std::unique_ptr<Tile> leftWall = std::make_unique<Tile>('b', sf::Vector2i(0, 16), Tile::WALL);
    std::unique_ptr<Tile> rightWall = std::make_unique<Tile>('c', sf::Vector2i(16, 80), Tile::WALL);
    std::unique_ptr<Tile> bottomWall = std::make_unique<Tile>('d', sf::Vector2i(80, 32), Tile::WALL);

    std::unique_ptr<Tile> topLeftCorner = std::make_unique<Tile>('e', sf::Vector2i(0, 80), Tile::WALL);
    std::unique_ptr<Tile> topRightCorner = std::make_unique<Tile>('f', sf::Vector2i(48, 80), Tile::WALL);
    std::unique_ptr<Tile> bottomLeftCorner = std::make_unique<Tile>('g', sf::Vector2i(0, 64), Tile::WALL);
    std::unique_ptr<Tile> bottomRightCorner = std::make_unique<Tile>('h', sf::Vector2i(80, 64), Tile::WALL);

    std::unique_ptr<Tile> skeleton = std::make_unique<Tile>('S', sf::Vector2i(16, 16), Tile::EMPTY);
    std::unique_ptr<Tile> bigSkeleton = std::make_unique<Tile>('L', sf::Vector2i(16, 16), Tile::EMPTY);
    std::unique_ptr<Tile> vampire = std::make_unique<Tile>('V', sf::Vector2i(16, 16), Tile::EMPTY);
    std::unique_ptr<Tile> priest = std::make_unique<Tile>('P', sf::Vector2i(16, 16), Tile::EMPTY);
    std::unique_ptr<Tile> knight = std::make_unique<Tile>('K', sf::Vector2i(16, 16), Tile::EMPTY);

    std::unique_ptr<Tile> wall = std::make_unique<Tile>('i', sf::Vector2i(160-32, 116), Tile::WALL);
    std::unique_ptr<Tile> empty = std::make_unique<Tile>(' ', sf::Vector2i(16, 16), Tile::EMPTY);

    ls::setTexture(*tileset);
    ls::addTiles({topWall.get(), leftWall.get(), rightWall.get(),
    bottomWall.get(), wall.get(), topLeftCorner.get(), topRightCorner.get(),
    bottomRightCorner.get(), bottomLeftCorner.get(), empty.get(), skeleton.get(),
    vampire.get(), priest.get(), knight.get(), bigSkeleton.get()});

    ls::loadLevelFile(_file, 25.f);

    Engine::SetBackground(sf::Color(37, 19, 26));
    Engine::SetCameraBounds({-1, -1, ls::getWidth()*25.f, ls::getHeight()*25.f});

    _bullets = std::make_shared<GenericObjectPool<Bullet>>(40);

    auto tiles = ls::getAllTiles();
     _nodes = TileGraph(ls::getWidth(), ls::getHeight());

    auto func = [](int index, int oldIndex) {
        return ls::getAllTiles()[index]->getType() != Tile::WALL;
    };
    _nodes.connectWithCondition(func);

    // graph connecting every 5 x/y tile - 1 "chunk"
    _chunks = TileGraph(ls::getWidth()/5, ls::getHeight()/5);
    auto func2 = [](int i, int oldI) {
        int w = ls::getWidth()/5;
        int diff = i - oldI;
        int dist = 0;
        if (diff < -1) { // up
            dist = w*5; // go 1 down
        } else if (diff == -1) { // left
            dist = 1; // go 1 right
        } else if (diff == 1) { // right
            dist = -1; // go 1 left
        } else { // down
            dist = -w*5; // go 1 up
        }
        for (int j = 0; j < 4; j++) {
            if (ls::getAllTiles()[dist*j + (i%w)*5 + (i/w)*w*5*5]->getType() == Tile::WALL) {
                return false;
            }
        }
        return true;
    };
    std::cout << ls::getAllTiles()[90]->getType() << Tile::WALL;
    _chunks.connectWithCondition(func2);
    //graphVisual(_chunks);

    std::function<UnitState*(std::string)> smFunc = [&](std::string s) {
        if (s == "wander") {return wander.get();}
        if (s == "still") {return still.get();}
        if (s == "melee") {return melee.get();}
        if (s == "ranged") {return ranged.get();}
        if (s == "explore") {return explore.get();}
        if (s == "command") {return command.get();}
        throw std::string("could not find state: " + s);
    };

    UnitProperties priestProp = UnitComponent::parseUnitJson("res/units/priest.json", smFunc);
    UnitProperties knightProp = UnitComponent::parseUnitJson("res/units/knight.json", smFunc);
    UnitProperties vampireProp = UnitComponent::parseUnitJson("res/units/vampire.json", smFunc);
    UnitProperties skeletonProp = UnitComponent::parseUnitJson("res/units/skeleton.json", smFunc);
    UnitProperties bigSkeletonProp = UnitComponent::parseUnitJson("res/units/bigskeleton.json", smFunc);

    BulletProperties priestBullet = Bullet::parseUnitJson("res/units/priest.json");
    BulletProperties knightBullet = Bullet::parseUnitJson("res/units/knight.json");
    BulletProperties vampireBullet = Bullet::parseUnitJson("res/units/vampire.json");
    BulletProperties skeletonBullet = Bullet::parseUnitJson("res/units/skeleton.json");
    BulletProperties bigSkeletonBullet = Bullet::parseUnitJson("res/units/bigskeleton.json");

    // adding units
    for (int i = 0; i < ls::getAllTiles().size(); i++) {
        switch (ls::getAllTiles()[i]->getName()) {
            case 'P': addUnit(priestProp, priestBullet, sf::Vector2f(i%ls::getWidth()*ls::getTileSize(),
                i/ls::getWidth()*ls::getTileSize())); break;
            case 'K': addUnit(knightProp, knightBullet, sf::Vector2f(i%ls::getWidth()*ls::getTileSize(),
                i/ls::getWidth()*ls::getTileSize())); break;
            case 'S': addUnit(skeletonProp, skeletonBullet, sf::Vector2f(i%ls::getWidth()*ls::getTileSize(),
                i/ls::getWidth()*ls::getTileSize())); break;
            case 'V': addUnit(vampireProp, vampireBullet, sf::Vector2f(i%ls::getWidth()*ls::getTileSize(),
                i/ls::getWidth()*ls::getTileSize())); break;
            case 'L': addUnit(bigSkeletonProp, bigSkeletonBullet, sf::Vector2f(i%ls::getWidth()*ls::getTileSize(),
                i/ls::getWidth()*ls::getTileSize())); break;
        }
    }

    {
        auto select = std::make_shared<Entity>();

        auto s = select->addComponent<SelectionBoxComponent>();

        _ents.list.push_back(select);
        _selectionBox = std::move(select);
    }

    // Add physics colliders to level tiles.
    {
        auto walls = ls::findTiles(Tile::WALL);
        for (auto w : walls) {
            auto pos = ls::getTilePosition(w);
            pos += sf::Vector2f(12.5f, 12.5f); //offset to center
            auto e = std::make_shared<Entity>();
            //e->setPosition(pos);
            auto p = e->addComponent<PhysicsComponent>(false, sf::Vector2f(25.f, 25.f));
            p->teleport(pos);
            _ents.list.push_back(e);
        }
    }

    // play music
    {
        auto mus = std::make_shared<Entity>();
        auto m = mus->addComponent<MusicComponent>("music.wav");
        m->play();
    }

    respawn();
}

void RtsGameScene::update(const double &dt) {
    Scene::update(dt);
    if (_clickLock) { // lmb hold
        _selectionBox->GetCompatibleComponent<SelectionBoxComponent>()[0]->
                    continueSelection((sf::Vector2f) Engine::GetMousePosition());
    }
    _bullets->updateObjects(dt);
    camera(dt);

    // if (_enemyUnits.empty() && _file == "res/levels/level1.txt") {
    //     _winWait -= dt;
    //     if (_winWait < 0) {
    //         _winWait = 3.f;
    //         setFile("res/levels/level2.txt");
    //         Engine::ChangeScene(rtsMenuScene);
    //     }
    // }
    // if (_enemyUnits.empty() <= 0 && _file == "res/levels/level2.txt") {
    //     _winWait -= dt;
    //     if (_winWait < 0) {
    //         _winWait = 3.f;
    //         setFile("res/levels/level3.txt");
    //         Engine::ChangeScene(rtsGameScene);
    //         ls::clearTiles();
    //     }
    // }
    // if (_enemyUnits.empty() <= 0 && _file == "res/levels/level3.txt") {
    //     _winWait -= dt;
    //     if (_winWait < 0) {
    //         _winWait = 3.f;
    //         setFile("res/levels/level1.txt");
    //         Engine::ChangeScene(rtsMenuScene);
    //         ls::clearTiles();
    //     }
    // }
}

void RtsGameScene::render() {
    ls::Render(Renderer::get_window());
    _bullets->renderObjects();
    Scene::render();
}

void RtsGameScene::respawn() {
    _clickLock = false;
    // auto tiles = ls::findTiles(Tile::EMPTY);
    // for (auto unit : _playerUnits) {
    //     //unit->setPosition(ls::getTilePosition(ls::findTiles(Tile::EMPTY)[std::rand() % 100])+sf::Vector2f(12.5f, 12.5f));
    //     //unit->GetCompatibleComponent<PlayerUnitComponent>()[0]->setSpeed(150.f);
    //     unit->GetCompatibleComponent<PlayerUnitComponent>()[0]->teleport(ls::getTilePosition(tiles[std::rand() % 100])+sf::Vector2f(12.5f, 12.5f));
    // }
    // for (auto unit : _enemyUnits) {
    //     unit->GetCompatibleComponent<UnitComponent>()[0]->teleport(ls::getTilePosition(tiles[tiles.size()-1-std::rand() % 100])+sf::Vector2f(12.5f, 12.5f));
    // }
}

void RtsGameScene::pollInput(const sf::Event& event) {
    // if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Q) {
    //     Engine::ChangeScene(rtsMenuScene);
    // }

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
        if (event.mouseButton.button == sf::Mouse::Right)
        {
            for (int i = 0; i < _playerUnits.size(); i++) {
                auto unit = _playerUnits[i]->GetCompatibleComponent<PlayerUnitComponent>()[0];
                unit->command(Engine::GetMousePosition()/25);
                _playerUnits[i]->GetCompatibleComponent<LineComponent>()[0]->clear();
                // if (unit->isSelected()) {
                //     _playerUnits[i]->GetCompatibleComponent<LineComponent>()[0]->drawLine(unit->getPath());
                // }
;            }
        }
    } // (event.type == sf::Event::MouseButtonPressed)

    if (event.type == sf::Event::MouseButtonReleased)
    {
        if (event.mouseButton.button == sf::Mouse::Left)
        {
            selectUnits();
            _selectionBox->GetCompatibleComponent<SelectionBoxComponent>()[0]->endSelection();
            _clickLock = false; //unlock when the button has been released.
        }
    } // (event.type == sf::Event::MouseButtonReleased)

    Scene::pollInput(event);
}


void RtsGameScene::selectUnits() {
    auto selection = _selectionBox->GetCompatibleComponent<SelectionBoxComponent>()[0];
    _selectedCount = 0;
    for (auto unit : _playerUnits) {
        if (unit->GetCompatibleComponent<ShapeComponent>()[0]->
            getShape().getGlobalBounds().intersects(selection->getShape().getGlobalBounds()) && _selectedCount < SELECT_CAP) {
            unit->GetCompatibleComponent<PlayerUnitComponent>()[0]->setSelected(true);
            unit->GetCompatibleComponent<ShapeComponent>()[0]->getShape().setOutlineColor(sf::Color::Blue);
            _selectedCount++;
        } else {
            unit->GetCompatibleComponent<PlayerUnitComponent>()[0]->setSelected(false);
            unit->GetCompatibleComponent<ShapeComponent>()[0]->getShape().setOutlineColor(sf::Color::Transparent);
        }
    }
}

void RtsGameScene::camera(const double& dt) {
    sf::Vector2f direction(0, 0);

    // Move in four directions based on keys
    if (sf::Keyboard::isKeyPressed(cameraControls[0])) {
        direction+=sf::Vector2f(0, -1);
    } else if (sf::Keyboard::isKeyPressed(cameraControls[2])) {
        direction+=sf::Vector2f(0, 1);
    }

    if (sf::Keyboard::isKeyPressed(cameraControls[1])) {
        direction+=sf::Vector2f(-1, 0);
    } else if (sf::Keyboard::isKeyPressed(cameraControls[3])) {
        direction+=sf::Vector2f(1, 0);
    }

    Engine::MoveCamera(direction * (float) _cameraSpeed * (float) dt);
}

/////////////////////////////////////////////////////////////
// these two functions are for testing purposes only!
/////////////////////////////////////////////////////////////
void RtsGameScene::nodeLine(int x, int y, sf::Vector2f dir) {
    auto line = std::make_shared<Entity>();
    auto s = line->addComponent<ShapeComponent>();
    s->setShape<sf::RectangleShape>(dir);
    s->getShape().setOutlineColor(sf::Color(0, 0, 120, 255));
    s->getShape().setOutlineThickness(2);
    line->setPosition({x*25.f+12.5f, y*25.f+12.f});
    _ents.list.push_back(line);
}

void RtsGameScene::graphVisual(TileGraph graph) {
    int scale = 5;
    // using two separate nested for loops to have line appear under
    for (int x = 0; x < graph.getWidth(); x++) {
        for (int y = 0; y < graph.getWidth(); y++) {
            bool* matrix = graph.connectedNodes(x, y);
            if (matrix[0]) { // above
                nodeLine(x*scale, y*scale, {0.f, -25.f*scale});
            }
            if (matrix[1]) { // below
                nodeLine(x*scale, y*scale, {0.f, 25.f*scale});
            }
            if (matrix[2]) { // right
                nodeLine(x*scale, y*scale, {25.f*scale, 0.f});
            }
            if (matrix[3]) { // left
                nodeLine(x*scale, y*scale, {-25.f*scale, 0.f});
            }
        }
    }

    for (int x = 0; x < graph.getWidth(); x++) {
        for (int y = 0; y < graph.getWidth(); y++) {
            auto dot = std::make_shared<Entity>();
            auto s = dot->addComponent<ShapeComponent>();
            s->setShape<sf::CircleShape>(4.f);
            s->getShape().setFillColor(sf::Color::Red);
            s->getShape().setOrigin(4.f, 4.f);
            dot->setPosition({x*(25.f*scale)+12.5f, y*(25.f*scale)+12.5f});
            _ents.list.push_back(dot);
        }
    }
}

/////////////////////////////////////////

void RtsGameScene::addUnit(const UnitProperties& prop, const BulletProperties& bProp, const sf::Vector2f& pos) {
    // can't spawn more than x units
    if (_playerUnits.size() + _enemyUnits.size() > UNIT_CAP) return;

    auto pl = std::make_shared<Entity>();

    auto s = pl->addComponent<ShapeComponent>();
    s->setShape<sf::CircleShape>(prop.size);
    s->getShape().setFillColor(prop.isPlayer ? sf::Color::Green : sf::Color::Red);
    s->getShape().setOrigin(prop.size, prop.size);
    s->getShape().setOutlineColor(sf::Color::Transparent);
    s->getShape().setOutlineThickness(6);

    auto a = pl->addComponent<SpriteComponent>();
    a->getSprite().setScale(prop.size/7.5f, prop.size/7.5f);
    a->getSprite().setOrigin(8.f, 8.f);

    auto b = pl->addComponent<AnimationComponent>();
    b->setAnimation(4, 0.5f, animations, prop.textureRect);

    pl->addComponent<AudioComponent>(hurtSound, 30);
    pl->addComponent<AudioComponent>(deathSound, 100);

    if (prop.isPlayer) {
        auto c = pl->addComponent<PlayerUnitComponent>(std::make_shared<TileGraph>(_nodes),
            std::make_shared<TileGraph>(_chunks), &_enemyUnits, prop, bProp, command.get());
        c->setLines(pl->addComponent<LineComponent>());
        c->setBulletPool(_bullets);
        _playerUnits.push_back(pl);
    } else {
        auto c = pl->addComponent<UnitComponent>(std::make_shared<TileGraph>(_nodes),
            std::make_shared<TileGraph>(_chunks), &_playerUnits, prop, bProp);
        c->setBulletPool(_bullets);
        _enemyUnits.push_back(pl);
    }
    pl->GetCompatibleComponent<UnitComponent>()[0]->teleport(pos);

    _ents.list.push_back(pl);
}

