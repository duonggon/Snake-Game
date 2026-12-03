#pragma once
#include <SFML/Graphics.hpp>
#include <filesystem>
#include "GameStats.h"
#include "../Combat/CombatSystem.h"
class HUD {
public:
    explicit HUD(const sf::Font& font):m_font(font){}
    void loadTheme(const std::filesystem::path& assets);
    void render(sf::RenderWindow& window,const GameStats& stats,int energy,int ammo,int hp,
                bool bossStage,const CombatSystem& combat) const;
    static std::string clockText(float seconds);
private:
    const sf::Font& m_font;
    sf::Texture m_frame;
    bool m_ready=false;
};
