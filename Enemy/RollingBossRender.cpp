#include "RollingBoss.h"
#include "../Core/Config.h"
#include <SFML/Graphics.hpp>
#include <cmath>

void RollingBoss::render(sf::RenderWindow& window) const {
    render(window, {}, config::TILE_SIZE);
}

void RollingBoss::render(sf::RenderTarget& target, sf::Vector2f boardOrigin, float tileSize) const {
    if (!isAlive() || !m_hasPosition || tileSize <= 0) return;
    const float radius = tileSize * config::BOSS_SIZE / 2.f;
    const auto center = boardOrigin + m_gridPosition * tileSize + sf::Vector2f{radius, radius};

    sf::CircleShape body(radius);
    body.setOrigin({radius, radius});
    body.setPosition(center);
    const bool isFlashing = m_flashTime > 0 && static_cast<int>(m_flashTime * 24) % 2 == 0;
    body.setFillColor(isFlashing ? sf::Color::White :
                     (isEnraged() ? sf::Color{147, 28, 38} : sf::Color{78, 99, 150}));
    target.draw(body);

    // Dấu trên bề mặt giúp người chơi nhìn thấy quả cầu đang xoay.
    sf::RectangleShape stripe({radius * 0.78f, radius * 0.14f});
    stripe.setPosition(center);
    stripe.setRotation(sf::degrees(m_rotation));
    stripe.setFillColor(sf::Color{244, 212, 132});
    target.draw(stripe);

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
