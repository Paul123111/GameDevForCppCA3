#pragma once

#include "engine.h"
#include "../eng/cmp_button.h"

// from Drop-Pod

extern std::shared_ptr<Scene> rtsMenuScene;

class MenuScene : public Scene {
public:
    MenuScene() = default;
    ~MenuScene() override = default;

    void load() override;
    void update(const double& dt) override;
    void render() override;

    sf::View menuView;

    std::shared_ptr<Entity> btnExit;
    std::shared_ptr<Entity> btnEditorSmall;
    std::shared_ptr<Entity> btnEditorMedium;
    std::shared_ptr<Entity> btnEditorLarge;
    std::shared_ptr<Entity> btnStart;

    // sf::Sprite background;

    // sf::Music music;
    // sf::Texture texture;
};
