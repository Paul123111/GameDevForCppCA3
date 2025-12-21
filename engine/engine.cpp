#include "engine.h"

#include <iostream>

#include "system_physics.h"
#include "system_renderer.h"
#include "system_resources.h"

std::shared_ptr<Scene> Engine::_activeScene = nullptr;
std::string Engine::_gameName;
sf::RenderWindow* Engine::_window = nullptr;
sf::View Engine::_view;
sf::Color Engine::_backgroundColor = sf::Color::Black;
sf::FloatRect Engine::_cameraBounds;
bool Engine::fullscreen = false;

void Engine::Update(sf::RenderWindow& window) {
    // Reset clock, recalculate deltatime
    static sf::Clock clock;
    float dt = clock.restart().asSeconds();
    Physics::update(dt);
    _activeScene->update(dt);
}

void Engine::Render() {
    _activeScene->render();
    Renderer::render();
}

void Engine::Start(unsigned int width, unsigned int height,
                   const std::string& gameName, std::shared_ptr<Scene>& scn) {
    _window = new sf::RenderWindow(sf::VideoMode(width, height), gameName);
    _view = _window->getView();
    //window.setVerticalSyncEnabled(true);
    _gameName = gameName;
    Renderer::initialise(*_window);
    Physics::initialise();
    ChangeScene(scn);
    while (_window->isOpen()) {
        sf::Event event;
        while (_window->pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                _window->close();
            }
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::M) {
                fullscreen = !fullscreen;
                if (fullscreen) {
                    _window->create(sf::VideoMode::getDesktopMode(), gameName, sf::Style::Fullscreen);
                } else {
                    _window->create(sf::VideoMode(width, height), gameName);
                }
            }
            _activeScene->pollInput(event);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
            _window->close();
        }

        _window->clear(_backgroundColor);
        Update(*_window);
        Render();
        _window->display();
    }
    if (_activeScene != nullptr) {
        _activeScene->unload();
        _activeScene = nullptr;
    }
    _window->close();
    //Physics::shutdown(); // cause memory error
    Renderer::shutdown();
}

void Engine::ChangeScene(const std::shared_ptr<Scene>& s) {
    std::cout << "Eng: changing scene: " << s << std::endl;
    auto old = _activeScene;
    _activeScene = s;

    sf::View newView(sf::FloatRect(0, 0, 1280, 720));
    _window->setView(newView);
    _view = newView;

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
        sf::Vector2i pixelPos = sf::Mouse::getPosition(*_window);
        return static_cast<sf::Vector2i>(_window->mapPixelToCoords(pixelPos));
    }
    return {0, 0};
}

void Engine::MoveCamera(sf::Vector2f move) {
    if (_cameraBounds.contains(_view.getCenter()+move)) {
        _view.move(move);
        _window->setView(_view);
    }
}

void Engine::SetBackground(sf::Color color) {
    _backgroundColor = color;
}

