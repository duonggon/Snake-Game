#include "AudioManager.h"
#include <algorithm>
void AudioManager::load(const std::filesystem::path& root){
    m_root=root;const char* names[]={"eat.wav","blast.wav","shot.wav","hit.wav","hurt.wav","teleport.wav","warning.wav","victory.wav","defeat.wav"};
    for(std::size_t i=0;i<count;++i){auto p=root/names[i];m_loaded[i]=std::filesystem::exists(p)&&m_buffers[i].loadFromFile(p);}
}
void AudioManager::play(SoundCue cue){
    const auto i=static_cast<std::size_t>(cue);if(i>=count||!m_loaded[i])return;
    if(m_voices.size()>=24)m_voices.erase(m_voices.begin());
    auto s=std::make_unique<sf::Sound>(m_buffers[i]);s->setVolume(55.f);s->play();m_voices.push_back(std::move(s));
}
void AudioManager::music(bool boss){
    m_music.stop();auto p=m_root/(boss?"boss.wav":"survival.wav");m_musicLoaded=std::filesystem::exists(p)&&m_music.openFromFile(p);
    if(m_musicLoaded){m_music.setLooping(true);m_music.setVolume(18.f);m_music.play();}
}
void AudioManager::pause(){if(m_musicLoaded)m_music.pause();for(auto& s:m_voices)s->pause();}
void AudioManager::resume(){if(m_musicLoaded&&m_music.getStatus()==sf::SoundSource::Status::Paused)m_music.play();for(auto& s:m_voices)if(s->getStatus()==sf::SoundSource::Status::Paused)s->play();}
void AudioManager::stop(){m_music.stop();m_musicLoaded=false;m_voices.clear();}
void AudioManager::update(){m_voices.erase(std::remove_if(m_voices.begin(),m_voices.end(),[](const auto& s){return s->getStatus()==sf::SoundSource::Status::Stopped;}),m_voices.end());}
