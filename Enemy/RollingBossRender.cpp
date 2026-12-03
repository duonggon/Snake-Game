#include "RollingBoss.h"
#include "../Core/Config.h"
#include <SFML/Graphics.hpp>
#include <filesystem>
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>


namespace {
constexpr sf::Color GRAVITY_WAVE_COLOR{0x8E, 0xDB, 0xD9};

void appendQuad(sf::VertexArray& mesh, sf::Vector2f a, sf::Vector2f b,
                sf::Vector2f c, sf::Vector2f d, sf::Color near, sf::Color far) {
    mesh.append({a, near});
    mesh.append({b, near});
    mesh.append({c, far});
    mesh.append({c, far});
    mesh.append({d, far});
    mesh.append({a, near});
}

void appendCrackSegment(sf::VertexArray& mesh, sf::Vector2f from, sf::Vector2f to,
                        float width, sf::Color color) {
    const auto delta = to - from;
    const float length = delta.length();
    if (length <= 0.f) return;
    const auto edge = delta.perpendicular() * (width / (2.f * length));
    appendQuad(mesh, from - edge, to - edge, to + edge, from + edge, color, color);
}

// Dùng tọa độ cạnh để hai ô kề nhau có thể nối chung một đường nứt.
float edgeVariation(sf::Vector2i cell, unsigned salt) {
    auto value = static_cast<std::uint32_t>(cell.x) * 0x9e3779b9u
               ^ static_cast<std::uint32_t>(cell.y) * 0x85ebca6bu ^ (salt * 0xc2b2ae35u);
    value ^= value >> 16;
    value *= 0x7feb352du;
    value ^= value >> 15;
    return float(value & 255u) / 255.f;
}

std::uint8_t opacity(float value) {
    return static_cast<std::uint8_t>(std::clamp(value, 0.f, 255.f));
}
}

void RollingBoss::renderWaveOnGround(sf::RenderTarget& target, sf::Vector2f boardOrigin, float tileSize) const {
    if (!isAlive() || !m_hasReleasedWave || tileSize <= 0.f) return;

    constexpr float fadeTime = 0.55f;
    constexpr float stepTime = config::WAVE_STEP_TIME;
    constexpr int maxRadius = config::WAVE_MAX_RADIUS;
    const int radius = m_waveRadius > 0 ? m_waveRadius : maxRadius;
    const float newestAge = m_waveTimer + (m_waveRadius > 0 ? 0.f : stepTime);
    if (newestAge >= fadeTime) return;

    sf::VertexArray glow(sf::PrimitiveType::Triangles);
    sf::VertexArray fissures(sf::PrimitiveType::Triangles);
    sf::VertexArray light(sf::PrimitiveType::Triangles);
    for (int y = -radius; y <= radius; ++y) {
        for (int x = -radius; x <= radius; ++x) {
            const int ring = std::max(std::abs(x), std::abs(y));
            if (ring == 0) continue;
            const auto cell = m_waveCenter + sf::Vector2i{x, y};
            if (!m_playableArea.contains(cell) ||
                std::find(m_wallCells.begin(), m_wallCells.end(), cell) != m_wallCells.end()) continue;

            const float age = newestAge + (radius - ring) * stepTime;
            const float fade = std::clamp(1.f - age / fadeTime, 0.f, 1.f);
            if (fade <= 0.f) continue;
            const bool isFront = ring == m_waveRadius;
            const auto corner = boardOrigin + sf::Vector2f(cell) * tileSize;

            // Dải sáng bám cạnh ngoài của vành đang gây sát thương.
            if (isFront) {
                sf::Color bright = GRAVITY_WAVE_COLOR;
                bright.a = opacity(165.f * fade);
                const sf::Color clear{bright.r, bright.g, bright.b, 0};
                const auto band = [&](sf::Vector2f a, sf::Vector2f b, sf::Vector2f inward) {
                    const auto from = corner + a * tileSize;
                    const auto to = corner + b * tileSize;
                    const auto falloff = inward * (0.21f * tileSize);
                    appendQuad(glow, from, to, to + falloff, from + falloff, bright, clear);
                };
                if (x == -ring) band({0, 0}, {0, 1}, {1, 0});
                if (x ==  ring) band({1, 0}, {1, 1}, {-1, 0});
                if (y == -ring) band({0, 0}, {1, 0}, {0, 1});
                if (y ==  ring) band({0, 1}, {1, 1}, {0, -1});
            }

            const auto junction = sf::Vector2f{0.32f + 0.36f * edgeVariation(cell, 3),
                                               0.32f + 0.36f * edgeVariation(cell, 4)};
            const std::array<sf::Vector2f, 4> exits{{
                {0.f, 0.16f + 0.68f * edgeVariation(cell, 1)},
                {1.f, 0.16f + 0.68f * edgeVariation(cell + sf::Vector2i{1, 0}, 1)},
                {0.16f + 0.68f * edgeVariation(cell, 2), 0.f},
                {0.16f + 0.68f * edgeVariation(cell + sf::Vector2i{0, 1}, 2), 1.f}
            }};
            const float growth = std::clamp(age / 0.11f, 0.f, 1.f);
            const sf::Color cut{8, 23, 24, opacity(235.f * fade)};
            sf::Color ember = GRAVITY_WAVE_COLOR;
            ember.a = opacity((isFront ? 245.f : 111.f) * fade);
            const int first = int(4.f * edgeVariation(cell, 5)) % 4;
            for (int branch = 0; branch < 3; ++branch) {
                const auto exit = exits[(first + branch) % exits.size()];
                const auto delta = exit - junction;
                const float bend = (edgeVariation(cell, 6 + branch) - 0.5f) * 0.55f;
                const auto kink = junction + 0.49f * delta + bend * delta.perpendicular();
                const auto start = corner + junction * tileSize;
                const auto middle = corner + kink * tileSize;
                const auto end = corner + exit * tileSize;
                const auto fracture = [&](sf::Vector2f a, sf::Vector2f b, float portion) {
                    const auto tip = a + (b - a) * std::clamp(portion, 0.f, 1.f);
                    appendCrackSegment(fissures, a, tip, tileSize * 0.074f, cut);
                    appendCrackSegment(light, a, tip, tileSize * 0.025f, ember);
                };
                fracture(start, middle, growth * 2.f);
                if (growth > 0.5f) fracture(middle, end, growth * 2.f - 1.f);
            }
        }
    }

    target.draw(glow);
    target.draw(fissures);
    target.draw(light);
}

void RollingBoss::loadSkin(const std::filesystem::path& path) {
    m_shell.emplace(path);
    m_shell->setSmooth(true);
}

void RollingBoss::render(sf::RenderWindow& window) {
    render(window, {0.f,float(config::HUD_HEIGHT)}, config::TILE_SIZE);
}

void RollingBoss::renderDust(sf::RenderTarget& target, sf::Vector2f boardOrigin, float tileSize) const {
    if (m_dust.empty()) return;
    constexpr std::size_t sides = 12;
    static const auto rim = [] {
        std::array<sf::Vector2f, sides> points{};
        for (std::size_t i = 0; i < sides; ++i) {
            const float angle = 6.2831853f * i / sides;
            points[i] = {std::cos(angle), std::sin(angle)};
        }
        return points;
    }();

    sf::VertexArray mist(sf::PrimitiveType::Triangles);
    for (const auto& particle : m_dust) {
        const auto cell = sf::Vector2i{int(std::floor(particle.position.x)),
                                      int(std::floor(particle.position.y))};
        if (!m_playableArea.contains(cell)) continue;

        const float life = particle.age / particle.lifetime;
        const float radius = particle.radius * (1.f + life * 0.8f) * tileSize;
        const auto center = boardOrigin + particle.position * tileSize;
        const auto alpha = static_cast<std::uint8_t>(126.f * (1.f - life) * (1.f - life));
        const sf::Color core{190, 174, 146, alpha};
        const sf::Color edge{core.r, core.g, core.b, 0};
        for (std::size_t i = 0; i < sides; ++i) {
            mist.append({center, core});
            mist.append({center + rim[i] * radius, edge});
            mist.append({center + rim[(i + 1) % sides] * radius, edge});
        }
    }
    target.draw(mist);
}

void RollingBoss::render(sf::RenderTarget& target, sf::Vector2f boardOrigin, float tileSize) const {
    if (!isAlive() || !m_hasPosition || tileSize <= 0) return;
    const float radius = tileSize * config::BOSS_SIZE / 2.f;
    const auto center = boardOrigin + m_gridPosition * tileSize + sf::Vector2f{radius, radius};

    if (!m_shell) return;
    renderDust(target, boardOrigin, tileSize);
    sf::Sprite body(*m_shell);
    const auto size = sf::Vector2f(m_shell->getSize());
    body.setOrigin(size / 2.f);
    body.setPosition(center);
    body.setScale({2.f * radius / size.x, 2.f * radius / size.y});
    if (isEnraged()) body.setColor(sf::Color{255, 125, 112});
    target.draw(body);
    if (m_flashTime > 0 && static_cast<int>(m_flashTime * 24) % 2 == 0) {
        body.setColor(sf::Color::White);
        target.draw(body, sf::BlendAdd);
    }

    if (m_waveRadius == 0) {
        // Lõi sáng dần để báo trước thời điểm phát sóng.
        sf::CircleShape glow(radius * (0.04f + 0.09f * m_waveTimer / config::WAVE_CHARGE_TIME));
        glow.setOrigin({glow.getRadius(), glow.getRadius()});
        glow.setPosition(center + sf::Vector2f{0.f, -0.34f * radius});
        sf::Color charge = GRAVITY_WAVE_COLOR;
        charge.a = opacity(180.f * m_waveTimer / config::WAVE_CHARGE_TIME);
        glow.setFillColor(charge);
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
