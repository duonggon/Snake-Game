#include "RollingBoss.h"
#include "../Core/Config.h"
#include <SFML/Graphics.hpp>
#include <array>
#include <string_view>

void RollingBoss::render(sf::RenderWindow& window) const {
    render(window, {}, config::TILE_SIZE);
}

void RollingBoss::render(sf::RenderTarget& target, sf::Vector2f boardOrigin, float tileSize) const {
    if (!isAlive() || !m_hasPosition || tileSize <= 0) return;
    const float radius = tileSize * config::BOSS_SIZE / 2.f;
    const auto center = boardOrigin + m_gridPosition * tileSize + sf::Vector2f{radius, radius};

    using Frame = std::array<std::string_view, 8>;
    // # là thân, o là mắt đen, dấu chấm để lộ nền sân.
    static constexpr Frame legsOut{
        "....####....", ".##########.", "############", "###oo##oo###",
        "############", "...##..##...", "..##.##.##..", "##........##"
    };
    static constexpr Frame legsIn{
        "....####....", ".##########.", "############", "###oo##oo###",
        "############", "...##..##...", "....####....", "..##....##.."
    };
    const auto& frame = m_state == BossState::ROLLING && m_crawlDistance >= 0.5f
                      ? legsIn : legsOut;
    const bool isFlashing = m_flashTime > 0 && static_cast<int>(m_flashTime * 24) % 2 == 0;
    const auto color = isFlashing ? sf::Color::White :
                       (isEnraged() ? sf::Color{174, 22, 52} : sf::Color{245, 0, 209});
    const float pixel = radius * 2.f / frame.front().size();
    const auto origin = center - sf::Vector2f{radius, pixel * frame.size() / 2.f};
    sf::RectangleShape strip;
    for (std::size_t y = 0; y < frame.size(); ++y) {
        const auto row = frame[y];
        for (std::size_t x = 0; x < row.size();) {
            const auto start = x;
            const char part = row[x++];
            while (x < row.size() && row[x] == part) ++x;
            if (part == '.') continue;
            strip.setPosition(origin + sf::Vector2f{start * pixel, y * pixel});
            strip.setSize({(x - start) * pixel, pixel});
            strip.setFillColor(part == 'o' ? sf::Color::Black : color);
            target.draw(strip);
        }
    }

    if (m_teleportTime > 0) {
        const float ringRadius = radius * (1.f + 0.45f * (1.f - m_teleportTime / 0.25f));
        sf::CircleShape ring(ringRadius);
        ring.setOrigin({ringRadius, ringRadius});
        ring.setPosition(center);
        ring.setFillColor(sf::Color::Transparent);
        ring.setOutlineThickness(-radius * 0.07f);
        ring.setOutlineColor(sf::Color{120, 235, 245});
        target.draw(ring);
    }
    if (m_state == BossState::WARNING) {
        const sf::Vector2f dir(m_direction);
        sf::ConvexShape arrow(3);
        arrow.setPoint(0, center + dir * radius * 0.95f);
        arrow.setPoint(1, center + dir * radius * 0.38f + dir.perpendicular() * radius * 0.26f);
        arrow.setPoint(2, center + dir * radius * 0.38f - dir.perpendicular() * radius * 0.26f);
        arrow.setFillColor(sf::Color::Yellow);
        target.draw(arrow);
    }
}
