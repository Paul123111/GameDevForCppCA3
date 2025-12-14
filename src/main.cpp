//starter code - alter as needed.
#include <iostream>
#include <SFML/Graphics.hpp>
#include "levelSystem.h"
#include "pacman/pacman.h"
#include "eng/system_renderer.h"

auto em = EntityManager();

void Load() {
    // Load Scene-Local Assets
    gameScene.reset(new GameScene());
    menuScene.reset(new MenuScene());
    gameScene->load();
    menuScene->load();
    // Start at main menu
    activeScene = menuScene;
}


void Update(sf::RenderWindow& window) {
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

    activeScene->update(dt);
}

void Render(sf::RenderWindow &window) {
    activeScene->render();
    //ls::Render(window);
    Renderer::render();
}

int main()
{

    auto window = sf::RenderWindow{ { 700u, 750u }, "CMake SFML Project" };
    window.setFramerateLimit(144);
    Renderer::initialise(window);
    Load();
    while (window.isOpen())
    {
        window.clear();
        Update(window);
        Render(window);
        window.display();
    }
}
