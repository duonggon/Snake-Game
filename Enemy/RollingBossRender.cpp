#include "RollingBoss.h"
#include "../Core/Config.h"
#include <SFML/Graphics.hpp>
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string_view>

void RollingBoss::render(sf::RenderWindow& window) {
    render(window, {0.f,float(config::HUD_HEIGHT)}, config::TILE_SIZE);
}

void RollingBoss::render(sf::RenderTarget& target, sf::Vector2f boardOrigin, float tileSize) const {
    if (!isAlive() || !m_hasPosition || tileSize <= 0) return;
    const float radius = tileSize * config::BOSS_SIZE / 2.f;
    const auto center = boardOrigin + m_gridPosition * tileSize + sf::Vector2f{radius, radius};

    // Giáp xám (g), đường ghép đen (#), lõi đỏ (+) và nền trong suốt (.).
    static constexpr std::array<std::string_view, 27> frame{{
        ".........#######.........",
        ".......##ggggggg##.......",
        ".....##ggggggggggg##.....",
        "....#ggggggggggggggg#....",
        "...#ggggggggggggggggg#...",
        "..#ggggggggggggggggggg#..",
        "..#ggggggggggggggggggg#..",
        ".#ggggggggggggggggggggg#.",
        ".#ggggggggggggggggggggg#.",
        "##ggggggggggggggggggggg##",
        "#g#ggggggggggggggggggg#g#",
        "#gg##ggggggggggggggg##gg#",
        "#gggg##ggggg+ggggg##gggg#",
        "#gggggg#ggg+++ggg#gggggg#",
        "#ggggggg#ggg+ggg#ggggggg#",
        "#gggggggg##ggg##gggggggg#",
        "#gggggggggg###gggggggggg#",
        "#ggggggg##gg#gg##ggggggg#",
        ".#gggggg##gg#gg##gggggg#.",
        ".#gggggggggg#gggggggggg#.",
        "..#ggggggg#g#g#ggggggg#..",
        "..#gggggg##g#g##gggggg#..",
        "...#gggggggg#gggggggg#...",
        "....#ggggg#g#g#ggggg#....",
        ".....##ggggg#ggggg##.....",
        ".......##ggg#ggg##.......",
        ".........#######........."
    }};
    const bool isFlashing = m_flashTime > 0 && static_cast<int>(m_flashTime * 24) % 2 == 0;
    const auto color = isFlashing ? sf::Color::White :
                       (isEnraged() ? sf::Color{174, 22, 52} : sf::Color{110, 98, 99});
    const float pixel = radius * 2.f / frame.size();
    const auto origin = center - sf::Vector2f{pixel * frame.front().size() / 2.f, radius};
    sf::RectangleShape strip;
    for (std::size_t y = 0; y < frame.size(); ++y) {
        const auto row = frame[y];
        for (std::size_t x = 0; x < row.size();) {
            const auto start = x;
            const char part = row[x++];
            while (x < row.size() && row[x] == part) ++x;
            if (part == '.') continue;
            const auto local = origin + sf::Vector2f{start * pixel, y * pixel} - center;
            const float a=m_rotation*3.14159265f/180.f;
            strip.setPosition(center+sf::Vector2f{local.x*std::cos(a)-local.y*std::sin(a),local.x*std::sin(a)+local.y*std::cos(a)});
            strip.setRotation(sf::degrees(m_rotation));
            strip.setSize({(x - start) * pixel, pixel});
            if (part == '#') strip.setFillColor(sf::Color{14, 11, 13});
            else if (part == '+') strip.setFillColor(sf::Color{238, 36, 43});
            else strip.setFillColor(color);
            target.draw(strip);
        }
    }

    if (m_waveRadius > 0) {
        sf::RectangleShape tile({tileSize - 1.f, tileSize - 1.f});
        tile.setFillColor(sf::Color{96, 45, 220, 110});
        tile.setOutlineColor(sf::Color{221, 187, 255});
        tile.setOutlineThickness(-2.f);
        for (int y = -m_waveRadius; y <= m_waveRadius; ++y) {
            for (int x = -m_waveRadius; x <= m_waveRadius; ++x) {
                if (std::max(std::abs(x), std::abs(y)) != m_waveRadius) continue;
                const auto cell = m_waveCenter + sf::Vector2i{x, y};
                if (!m_playableArea.contains(cell)) continue;
                tile.setPosition(boardOrigin + sf::Vector2f(cell) * tileSize);
                target.draw(tile);
            }
        }
    } else {
        // Lõi sáng dần để báo trước thời điểm phát sóng.
        sf::CircleShape glow(pixel * (1.f + 2.f * m_waveTimer / config::WAVE_CHARGE_TIME));
        glow.setOrigin({glow.getRadius(), glow.getRadius()});
        glow.setPosition(center);
        glow.setFillColor(sf::Color{225, 130, 255, static_cast<std::uint8_t>(
            180.f * m_waveTimer / config::WAVE_CHARGE_TIME)});
        target.draw(glow);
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
