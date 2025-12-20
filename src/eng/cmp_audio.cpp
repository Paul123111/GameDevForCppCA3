#include "cmp_audio.h"

#include "system_resources.h"

AudioComponent::AudioComponent(Entity *const p, std::string path) : Component(p) {
    _buffer = Resources::get<sf::SoundBuffer>(path);
    _sound = std::make_shared<sf::Sound>(*_buffer);
    _sound->setVolume(100);
}

void AudioComponent::play() const {
    _sound->play();
}

//////////////////
//// Music
//////////////////

MusicComponent::MusicComponent(Entity *const p, std::string path) : Component(p) {
    _music = Resources::get<sf::Music>(path);
    _music->setVolume(100);
    _music->setLoop(true);
}

void MusicComponent::play() const {
    _music->play();
}
