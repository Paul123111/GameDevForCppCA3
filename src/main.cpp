#include <SFML/Graphics.hpp>
#include "engine.h"
#include "rts/levelEditor.h"
#include "rts/menuScene.h"
#include "rts/rts.h"

auto em = EntityManager();

// void Load() {
//     // Load Scene-Local Assets
//     rtsgameScene.reset(new GameScene());
//     menuScene.reset(new MenuScene());
//     gameScene->load();
//     menuScene->load();
// }

int main()
{
    sf::Vector2i resolution = sf::Vector2i(1280, 720);
    // Load();
    Engine::Start(resolution.x, resolution.y, "Away from the Grave", rtsMenuScene);
}
