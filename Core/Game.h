#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <array>
#include <filesystem>
#include "Map.h"
#include "../Player/AppleSpawner.h"
#include "../Enemy/RollingBoss.h"
#include "../Combat/CombatSystem.h"
#include "../Effects/EffectManager.h"
#include "../Effects/ScreenShake.h"
#include "../UI/Menu.h"
#include "../UI/HUD.h"
#include "../Audio/AudioManager.h"

class Game {
public:
    Game(const std::filesystem::path& assets,bool debugBoss=false);
    void run();
private:
    void restart();
    void input();
    void update(float dt);
    void render();
    void renderApple();
    void enterBoss();
    void finish(bool won);
    void pause();
    void resume();
    void action(MenuAction action);
    void spawnApple();
    void processCombatEvents();
    std::vector<sf::Vector2i> appleCells() const;
    std::vector<sf::Vector2i> bossCells() const;
    GameStats stats() const;
    sf::Vector2f mouseWorld(sf::Vector2i pixel) const;
    sf::RenderWindow m_window;
    sf::View m_view;
    sf::Font m_font;
    Menu m_menu;
    HUD m_hud;
    Map m_map;
    Snake m_snake;
    AppleSpawner m_spawner;
    std::unique_ptr<Apple> m_apple;
    std::array<sf::Texture,3> m_appleArt;
    std::array<bool,3> m_appleArtReady{};
    std::filesystem::path m_bossSkin;
    std::unique_ptr<RollingBoss> m_boss;
    CombatSystem m_combat;
    EffectManager m_effects;
    ScreenShake m_shake;
    AudioManager m_audio;
    GameState m_state=GameState::MAIN_MENU,m_beforePause=GameState::PLAYING;
    GamePhase m_phase=GamePhase::SURVIVAL_PHASE;
    bool m_instructions=false,m_debugBoss=false,m_spaceAim=false;
    float m_remaining=0,m_elapsed=0,m_endDelay=0;
};
