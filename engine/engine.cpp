#include "engine.h"
#include "system_renderer.h"

void Engine::Update(sf::RenderWindow& window) {
    // Reset clock, recalculate deltatime
    static sf::Clock clock;
    float dt = clock.restart().asSeconds();
    for (auto event = sf::Event{}; window.pollEvent(event);)
    {
        if (event.type == sf::Event::Closed)
        {
            window.close();
        }
    }

    _activeScene->update(dt);
}

void Engine::Render() {
    _activeScene->render();
    //ls::Render(window);
    Renderer::render();
}

void Engine::Start(unsigned int width, unsigned int height,
                   const std::string& gameName, Scene* scn) {
    sf::RenderWindow _window(sf::VideoMode(width, height), gameName);
    //window.setVerticalSyncEnabled(true);
    _gameName = gameName;
    Renderer::initialise(_window);
    //Physics::initialise();
    //ChangeScene(scn);
    while (_window.isOpen()) {
        sf::Event event;
        while (_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                _window.close();
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
            _window.close();
        }

        _window.clear();
        Update(_window);
        Render();
        _window.display();
    }
    if (_activeScene != nullptr) {
        _activeScene->UnLoad();
        _activeScene = nullptr;
    }
    _window.close();
    // Physics::shutdown();
    Renderer::shutdown();
}
