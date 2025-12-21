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
    // camera
    static void MoveCamera(sf::Vector2f move);
    static void SetBackground(sf::Color color);
    static void SetCameraBounds(const sf::FloatRect& rect) { _cameraBounds = rect; }
    static sf::FloatRect GetCameraBounds() {return _cameraBounds; }
    static sf::Vector2f GetCameraPosition(const sf::Vector2i& point) { return _window->mapPixelToCoords(point, _view); };

private:
    static std::shared_ptr<Scene> _activeScene;
    static std::string _gameName;
    static void Update(sf::RenderWindow& window);
    static void Render();

    static sf::RenderWindow* _window;
    static sf::View _view;
    static sf::Color _backgroundColor;
    static sf::FloatRect _cameraBounds;

    static bool fullscreen;
};


#endif //CMAKESFMLPROJECT_ENGINE_H