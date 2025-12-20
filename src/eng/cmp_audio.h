#ifndef CMAKESFMLPROJECT_CMP_AUDIO_H
#define CMAKESFMLPROJECT_CMP_AUDIO_H
#include "ecm.h"
#include "SFML/Audio/Music.hpp"
#include "SFML/Audio/SoundBuffer.hpp"


class AudioComponent : public Component {
private:
    // std::shared_ptr<sf::SoundBuffer> _buffer;
    std::shared_ptr<sf::Sound> _sound;
public:
    AudioComponent() = delete;
    explicit AudioComponent(Entity* const p, std::string path);
    explicit AudioComponent(Entity* const p, const std::shared_ptr<sf::Sound>& sound, const int& vol);
    void play() const;
    void update(const float &dt) override {}
    void render() override {}
};

class MusicComponent : public Component {
private:
    std::shared_ptr<sf::Music> _music;
public:
    MusicComponent() = delete;
    explicit MusicComponent(Entity* const p, std::string path);
    void play() const;
    void update(const float &dt) override {}
    void render() override {}
};


#endif //CMAKESFMLPROJECT_CMP_AUDIO_H