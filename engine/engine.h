#ifndef CMAKESFMLPROJECT_ENGINE_H
#define CMAKESFMLPROJECT_ENGINE_H

#include "scene.h"

// note: parts of engine code taken from Drop-Pod sample game

class Engine {
public:
    Engine() = delete;
    static void Start(unsigned int width, unsigned int height,
        const std::string& gameName, std::shared_ptr<Scene>& scn);
    static void ChangeScene(const std::shared_ptr<Scene>& scn);
    static sf::RenderWindow* GetWindow() { return _window; }
    static sf::Vector2u GetWindowSize() { return _window->getSize(); }
    static sf::Vector2i GetMousePosition();

private:
    static std::shared_ptr<Scene> _activeScene;
    static std::string _gameName;
    static void Update(sf::RenderWindow& window);
    static void Render();

    static sf::RenderWindow *_window;
};


#endif //CMAKESFMLPROJECT_ENGINE_H