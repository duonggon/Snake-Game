#pragma once

#include "Boss.h"
#include "BossState.h"
#include <SFML/Graphics/Rect.hpp>
#include <random>
#include <vector>

namespace sf { class RenderTarget; }

// Game chuyển tiếp các sự kiện cho Snake và Audio sau mỗi lần update.
struct BossEvents {
    bool hasWaveHitHead = false;
    bool hasSnakeContact = false;
    bool hasTeleported = false;
    bool hasStartedWarning = false;
};

class RollingBoss final : public Boss {
public:
    // playableArea tính theo ô và đã loại tường viền.
    explicit RollingBoss(sf::IntRect playableArea, unsigned seed = std::random_device{}());
    // Sao chép các ô trước update để dữ liệu vẫn hợp lệ khi rắn di chuyển.
    void setOccupiedCells(const std::vector<sf::Vector2i>& snakeCells,
                          const std::vector<sf::Vector2i>& appleCells,
                          const std::vector<sf::Vector2i>& wallCells = {});
    void update(float gameDeltaTime) override;
    const BossEvents& getEvents() const { return m_events; }
    void render(sf::RenderWindow& window) override;
    void takeDamage(int damage) override;
    void render(sf::RenderTarget& target, sf::Vector2f boardOrigin, float tileSize) const;

    BossState getState() const { return m_state; }
    // Tọa độ theo ô, có phần lẻ trong lúc lăn.
    sf::Vector2f getGridPosition() const { return m_gridPosition; }
    bool hasPosition() const { return m_hasPosition; }
    bool occupiesCell(sf::Vector2i cell) const;
    bool containsAimPoint(sf::Vector2f gridPoint) const;

private:
    bool teleport(const std::vector<sf::Vector2i>& snakeCells,
                  const std::vector<sf::Vector2i>& appleCells);
    void startWarning();
    void advanceWave(float elapsed, sf::Vector2f from, sf::Vector2f to);
    void checkWaveHit();
    sf::Vector2i m_waveCenter{};
    int m_waveRadius = 0; // 0 trong khi tích năng lượng.
    float m_waveTimer = 0;
    bool m_waveHasHit = false;
    std::vector<sf::Vector2i> m_snakeCells, m_appleCells, m_wallCells;
    BossEvents m_events;
    sf::IntRect m_playableArea;
    std::mt19937 m_random;
    BossState m_state = BossState::TELEPORT;
    bool m_hasPosition = false;
    sf::Vector2f m_gridPosition{};
    sf::Vector2i m_direction{};
    float m_warningElapsed = 0;
    float m_remainingDistance = 0;
    float m_rotation = 0.f;
    float m_flashTime = 0;
    float m_teleportTime = 0;
};
