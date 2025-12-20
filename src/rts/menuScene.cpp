#include "menuScene.h"

#include "../eng/cmp_text.h"
#include "LevelSystem.h"
#include <iostream>
#include"../eng/cmp_button.h"
#include "engine.h"
#include <SFML/Audio.hpp>
#include <iostream>

#include "levelEditor.h"
#include "rts.h"
#include "system_renderer.h"

// from Drop-Pod


using namespace std;
using namespace sf;

View menuView;

// sf::Music music;

shared_ptr<Entity> btnExit;

shared_ptr<Entity> btnEditorSmall;
shared_ptr<Entity> btnEditorMedium;
shared_ptr<Entity> btnEditorLarge;
shared_ptr<Entity> btnEditorContinue;

shared_ptr<Entity> btnStartCustom;
shared_ptr<Entity> btnStart1;
shared_ptr<Entity> btnStart2;
shared_ptr<Entity> btnStart3;

// Sprite background;

shared_ptr<Scene> rtsMenuScene = make_shared<MenuScene>();

void MenuScene::load() {
    cout << "Menu Load \n";

    menuView.reset(FloatRect(0, 0, 1280, 720));
    // RenderWindow& window = Engine::GetWindow();
    // Vector2u windowSize = window.getSize();

    // set background
    // try {
    //     auto backTexture = Resources::get<Texture>("Space_Background.png");
    //     background.setTexture(*backTexture);
    // }
    // catch (const std::runtime_error& e) {
    //     std::cerr << "Resource error: " << e.what() << std::endl;
    //     // Fallback: Use a default texture or skip rendering
    //     // e.g., `background.setTexture(defaultTexture);`
    // }
    Engine::SetBackground(sf::Color(37, 19, 26));

    auto txt = make_shared<Entity>();
    auto pos = Vector2f(menuView.getSize().x / 2.0f, menuView.getSize().y / 5.0f);
    auto t = txt->addComponent<TextComponent>(menuView.getSize().x / 2.0f, menuView.getSize().y / 5.0f, "Away from the Grave");
    _ents.list.push_back(txt);

    btnExit = make_shared<Entity>();
    auto btnPos = Vector2f(menuView.getSize().x / 2.0f, menuView.getSize().y / 1.5f);
    auto button = btnExit->addComponent<Button>(btnPos, "Exit", sf::Color::White, sf::Color::Green, sf::Color::Red);
    _ents.list.push_back(btnExit);

    btnEditorSmall = make_shared<Entity>();
    auto btn2Pos = Vector2f(menuView.getSize().x / 5.0f, menuView.getSize().y / 2.f);
    auto button2 = btnEditorSmall->addComponent<Button>(btn2Pos, "Editor(small)", sf::Color::White, sf::Color::Green, sf::Color::Red);
    _ents.list.push_back(btnEditorSmall);

    btnEditorMedium = make_shared<Entity>();
    auto btn4Pos = Vector2f(menuView.getSize().x*2 / 5.0f, menuView.getSize().y / 2.f);
    auto button4 = btnEditorMedium->addComponent<Button>(btn4Pos, "Editor(medium)", sf::Color::White, sf::Color::Green, sf::Color::Red);
    _ents.list.push_back(btnEditorMedium);

    btnEditorLarge = make_shared<Entity>();
    auto btn5Pos = Vector2f(menuView.getSize().x*3.f / 5.0f, menuView.getSize().y / 2.f);
    auto button5 = btnEditorLarge->addComponent<Button>(btn5Pos, "Editor(large)", sf::Color::White, sf::Color::Green, sf::Color::Red);
    _ents.list.push_back(btnEditorLarge);

    btnStart1 = make_shared<Entity>();
    auto btn3Pos = Vector2f(menuView.getSize().x*1.f / 5.0f, menuView.getSize().y / 3.f);
    auto button3 = btnStart1->addComponent<Button>(btn3Pos, "Level 1", sf::Color::White, sf::Color::Green, sf::Color::Red);
    _ents.list.push_back(btnStart1);

    btnStart2 = make_shared<Entity>();
    auto btn8Pos = Vector2f(menuView.getSize().x*2.f / 5.0f, menuView.getSize().y / 3.f);
    auto button8 = btnStart2->addComponent<Button>(btn8Pos, "Level 2", sf::Color::White, sf::Color::Green, sf::Color::Red);
    _ents.list.push_back(btnStart2);

    btnStart3 = make_shared<Entity>();
    auto btn9Pos = Vector2f(menuView.getSize().x*3.f / 5.0f, menuView.getSize().y / 3.f);
    auto button9 = btnStart3->addComponent<Button>(btn9Pos, "Level 3", sf::Color::White, sf::Color::Green, sf::Color::Red);
    _ents.list.push_back(btnStart3);

    btnStartCustom = make_shared<Entity>();
    auto btn6Pos = Vector2f(menuView.getSize().x *4 / 5.0f, menuView.getSize().y / 3.f);
    auto button6 = btnStartCustom->addComponent<Button>(btn6Pos, "Play(Custom)", sf::Color::White, sf::Color::Green, sf::Color::Red);
    _ents.list.push_back(btnStartCustom);

    btnEditorContinue = make_shared<Entity>();
    auto btn7Pos = Vector2f(menuView.getSize().x *4 / 5.0f, menuView.getSize().y / 2.f);
    auto button7 = btnEditorContinue->addComponent<Button>(btn7Pos, "Editor(Custom)", sf::Color::White, sf::Color::Green, sf::Color::Red);
    _ents.list.push_back(btnEditorContinue);

    // auto musicstatus = music.getStatus();
    // if (musicstatus == SoundSource::Stopped || musicstatus == SoundSource::Paused)
    // {
    //     //A more typical and better approach to just simply print an error message might be to use a try-catch block.
    //     if (!music.openFromFile("res/sound/Cold-Moon.ogg")) //How can We Ensure that we alway load the correct asset without having to recompile?? DF.
    //         std::cerr << "music broken" <<std::endl; // DF. error message logging is preferred
    //     music.setVolume(volume);
    //     // music.setLoop(true);
    //     music.play();
    // }

    // setLoaded(true);
}

void MenuScene::update(const double& dt) {
    if (btnStart1->GetCompatibleComponent<Button>()[0]->isPressed())
    {
        ls::clearTiles();
        RtsGameScene::setFile("res/levels/level1.txt");
        Engine::ChangeScene(rtsGameScene);
    }
    else if (btnStart2->GetCompatibleComponent<Button>()[0]->isPressed())
    {
        ls::clearTiles();
        RtsGameScene::setFile("res/levels/level2.txt");
        Engine::ChangeScene(rtsGameScene);
    }
    else if (btnStart3->GetCompatibleComponent<Button>()[0]->isPressed())
    {
        ls::clearTiles();
        RtsGameScene::setFile("res/levels/level3.txt");
        Engine::ChangeScene(rtsGameScene);
    }
    else if (btnStartCustom->GetCompatibleComponent<Button>()[0]->isPressed())
    {
        ls::clearTiles();
        RtsGameScene::setFile("res/levels/customlevel.txt");
        Engine::ChangeScene(rtsGameScene);

    }
    else if (btnEditorSmall->GetCompatibleComponent<Button>()[0]->isPressed())
    {
        ls::clearTiles();
        LevelEditorScene::setFile("res/levels/smalllevel.txt");
        Engine::ChangeScene(levelEditorScene);
    }
    else if (btnEditorMedium->GetCompatibleComponent<Button>()[0]->isPressed())
    {
        ls::clearTiles();
        LevelEditorScene::setFile("res/levels/mediumlevel.txt");
        Engine::ChangeScene(levelEditorScene);
    }
    else if (btnEditorLarge->GetCompatibleComponent<Button>()[0]->isPressed())
    {
        ls::clearTiles();
        LevelEditorScene::setFile("res/levels/largelevel.txt");
        Engine::ChangeScene(levelEditorScene);
    }
    else if (btnEditorContinue->GetCompatibleComponent<Button>()[0]->isPressed())
    {
        ls::clearTiles();
        LevelEditorScene::setFile("res/levels/customlevel.txt");
        Engine::ChangeScene(levelEditorScene);
    }
    else if (btnExit->GetCompatibleComponent<Button>()[0]->isPressed())
    {
        Engine::GetWindow()->close();
    }

    if (!sf::Mouse::isButtonPressed(Mouse::Button::Left))
        Button::_mouseState = BUTTON_IDLE;

    Scene::update(dt);
}

void MenuScene::render()
{
    // Renderer::queue(&background);
    Engine::GetWindow()->setView(menuView);
    Scene::render();
}
