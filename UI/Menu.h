#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <array>
#include <filesystem>
#include <vector>
#include "GameStats.h"
#include "../Core/GameState.h"
enum class MenuAction { None, Play, Instructions, Exit, Back, Resume, Restart, MainMenu };
struct Button {
    sf::FloatRect area;
    std::string label;
    MenuAction action;
    bool primary=false;
};
class Menu {
public:
    explicit Menu(const sf::Font& font):m_font(font){}
    void loadTheme(const std::filesystem::path& assets);
    MenuAction click(GameState state,bool instructions,sf::Vector2f pos) const;
    void render(sf::RenderWindow& window,GameState state,bool instructions,float remaining,
                const GameStats& stats,sf::Vector2f mouse) const;
private:
    std::vector<Button> buttons(GameState state,bool instructions) const;
    const sf::Font& m_font;
    sf::Texture m_instructions,m_portrait,m_button;
    std::array<sf::Texture,3> m_apples;
    bool m_instructionsReady=false,m_portraitReady=false,m_buttonReady=false;
    std::array<bool,3> m_appleReady{};
};
