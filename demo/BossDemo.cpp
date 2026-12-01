#include "../Enemy/RollingBoss.h"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <string>

int main() {
    constexpr float tile = 40.f;
    const sf::IntRect arena{{1, 1}, {22, 16}};
    RollingBoss boss(arena);
    sf::RenderWindow window(sf::VideoMode({960, 720}), "Rolling Boss", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
    sf::Clock clock;
    int displayedHealth = -1;
    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            if (auto key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) window.close();
                if (key->code == sf::Keyboard::Key::R) boss = RollingBoss(arena);
            }
            if (auto mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left &&
                    boss.containsAimPoint(window.mapPixelToCoords(mouse->position) / tile))
                    boss.takeDamage(15);
            }
        }
        if (!window.isOpen()) break;
        boss.update(std::min(clock.restart().asSeconds(), 0.1f), {}, {});
        if (displayedHealth != boss.getHealth()) {
            displayedHealth = boss.getHealth();
            window.setTitle("Rolling Boss | HP " + std::to_string(displayedHealth) +
                (boss.isEnraged() ? " | ENRAGED" : "") +
                (boss.isAlive() ? "" : " | VICTORY") + " | Click: shoot | R: restart | Esc: exit");
        }
        window.clear(sf::Color{49, 58, 70});
        sf::RectangleShape cell({tile - 1, tile - 1});
        cell.setFillColor(sf::Color{27, 35, 45});
        for (int y = 1; y <= 16; ++y)
            for (int x = 1; x <= 22; ++x) {
                cell.setPosition({x * tile, y * tile});
                window.draw(cell);
            }
        boss.render(window, {}, tile);
        window.display();
    }
}
