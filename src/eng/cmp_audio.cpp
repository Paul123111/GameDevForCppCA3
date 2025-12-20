#include "cmp_audio.h"

#include "system_resources.h"

AudioComponent::AudioComponent(Entity *const p, std::string path) : Component(p) {
    // _buffer = Resources::get<sf::SoundBuffer>(path);
    // _sound = std::make_shared<sf::Sound>(*_buffer);
    _sound->setVolume(100);
}

AudioComponent::AudioComponent(Entity *const p, const std::shared_ptr<sf::Sound>& sound, const int& vol) : Component(p) {
    _sound = sound;
    _sound->setVolume(vol);
}


void AudioComponent::play() const {
    _sound->play();
}

//////////////////
//// Music
//////////////////

MusicComponent::MusicComponent(Entity *const p, std::string path) : Component(p) {
    _music = Resources::get<sf::Music>(path);
    _music->setVolume(50);
    _music->setLoop(true);
}

void MusicComponent::play() const {
    _music->play();
}
