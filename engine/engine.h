#ifndef CMAKESFMLPROJECT_ENGINE_H
#define CMAKESFMLPROJECT_ENGINE_H

#include "scene.h"

class Engine {
public:
    Engine() = delete;
    static void start(unsigned int width, unsigned int height,
        const std::string& gameName, Scene* scn);
    static void changeScene(Scene* scn);
    static sf::RenderWindow* getWindow();
    static sf::Vector2u* getWindowSize();

private:
    static Scene* _activeScene;
    static std::string _gameName;
    static void Update(sf::RenderWindow& window);
    static void Render();

    sf::RenderWindow *_window;
};


#endif //CMAKESFMLPROJECT_ENGINE_H