#include "engine.h"

#include <iostream>

#include "system_renderer.h"

std::shared_ptr<Scene> Engine::_activeScene = nullptr;
std::string Engine::_gameName;
sf::RenderWindow* Engine::_window = nullptr;

void Engine::Update(sf::RenderWindow& window) {
    // Reset clock, recalculate deltatime
    static sf::Clock clock;
    float dt = clock.restart().asSeconds();
    // for (auto event = sf::Event{}; window.pollEvent(event);)
    // {
    //     if (event.type == sf::Event::Closed)
    //     {
    //         window.close();
    //     }
    //     _activeScene->pollInput(event);
    // }

    _activeScene->update(dt);
}

void Engine::Render() {
    _activeScene->render();
    //ls::Render(window);
    Renderer::render();
}

void Engine::Start(unsigned int width, unsigned int height,
                   const std::string& gameName, std::shared_ptr<Scene>& scn) {
    _window = new sf::RenderWindow(sf::VideoMode(width, height), gameName);
    //window.setVerticalSyncEnabled(true);
    _gameName = gameName;
    Renderer::initialise(*_window);
    //Physics::initialise();
    ChangeScene(scn);
    while (_window->isOpen()) {
        sf::Event event;
        while (_window->pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                _window->close();
            }
            _activeScene->pollInput(event);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
            _window->close();
        }

        _window->clear();
        Update(*_window);
        Render();
        _window->display();
    }
    if (_activeScene != nullptr) {
        _activeScene->unload();
        _activeScene = nullptr;
    }
    _window->close();
    // Physics::shutdown();
    Renderer::shutdown();
}

void Engine::ChangeScene(const std::shared_ptr<Scene>& s) {
    std::cout << "Eng: changing scene: " << s << std::endl;
    auto old = _activeScene;
    _activeScene = s;

    if (old != nullptr) {
        old->unload(); // todo: Unload Async
    }

    // if (!s->isLoaded()) {
    std::cout << "Eng: Entering Loading Screen\n";
        //loadingTime = 0;
        //_activeScene->LoadAsync();
    _activeScene->load();
        // loading = true;
    // }
}

sf::Vector2i Engine::GetMousePosition() {
    if (_window != nullptr) {
        return sf::Mouse::getPosition(*_window);
    }
    return {0, 0};
}

