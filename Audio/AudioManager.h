#pragma once
#include <SFML/Audio.hpp>
#include <array>
#include <filesystem>
#include <memory>
#include <vector>
enum class SoundCue { Eat, Blast, Shot, BossHit, Hurt, Teleport, Warning, Victory, Defeat, Count };
class AudioManager {
public:
    void load(const std::filesystem::path& root);
    void play(SoundCue cue);
    void music(bool boss);
    void pause();
    void resume();
    void stop();
    void update();
private:
    static constexpr auto count=static_cast<std::size_t>(SoundCue::Count);
    std::array<sf::SoundBuffer,count> m_buffers;
    std::array<bool,count> m_loaded{};
    std::vector<std::unique_ptr<sf::Sound>> m_voices;
    std::filesystem::path m_root;
    sf::Music m_music;
    bool m_musicLoaded=false;
};
