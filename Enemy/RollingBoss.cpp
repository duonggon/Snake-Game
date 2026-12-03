#include "RollingBoss.h"
#include "../Core/Config.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>

namespace {
// Khoảng cách Manhattan ngắn nhất từ một ô đến các ô Boss chiếm.
int cellDistance(sf::Vector2i topLeft, sf::Vector2i cell) {
    const int edge = config::BOSS_SIZE - 1;
    return std::max({topLeft.x - cell.x, 0, cell.x - topLeft.x - edge})
         + std::max({topLeft.y - cell.y, 0, cell.y - topLeft.y - edge});
}

bool overlaps(sf::Vector2f from, sf::Vector2f to, sf::Vector2i cell) {
    // Quét cả đoạn di chuyển để không bỏ qua rắn khi frame kéo dài.
    return std::min(from.x, to.x) < cell.x + 1 && std::min(from.y, to.y) < cell.y + 1
        && std::max(from.x, to.x) + config::BOSS_SIZE > cell.x
        && std::max(from.y, to.y) + config::BOSS_SIZE > cell.y;
}
}

RollingBoss::RollingBoss(sf::IntRect playableArea, unsigned seed)
    : Boss(config::BOSS_MAX_HEALTH, config::BOSS_ENRAGED_THRESHOLD),
      m_playableArea(playableArea), m_random(seed) {
    if (playableArea.size.x < config::BOSS_SIZE || playableArea.size.y < config::BOSS_SIZE)
        throw std::invalid_argument("Boss does not fit inside playable area");
}

bool RollingBoss::teleport(const std::vector<sf::Vector2i>& snakeCells,
                           const std::vector<sf::Vector2i>& appleCells) {
    std::vector<sf::Vector2i> candidates;
    const auto end = m_playableArea.position + m_playableArea.size;
    for (int y = m_playableArea.position.y; y <= end.y - config::BOSS_SIZE; ++y) {
        for (int x = m_playableArea.position.x; x <= end.x - config::BOSS_SIZE; ++x) {
            const sf::Vector2i cell{x, y};
            if (m_hasPosition && m_gridPosition == sf::Vector2f(cell)) continue;
            auto nearSnake = [&](auto part) { return cellDistance(cell, part) < config::BOSS_TELEPORT_SAFE_RADIUS; };
            auto coversApple = [&](auto apple) { return cellDistance(cell, apple) == 0; };
            if (std::none_of(snakeCells.begin(), snakeCells.end(), nearSnake) &&
                std::none_of(appleCells.begin(), appleCells.end(), coversApple) &&
                std::none_of(m_wallCells.begin(), m_wallCells.end(), coversApple))
                candidates.push_back(cell);
        }
    }
    if (candidates.empty()) return false;
    std::uniform_int_distribution<std::size_t> pick(0, candidates.size() - 1);
    m_gridPosition = sf::Vector2f(candidates[pick(m_random)]);
    m_hasPosition = true;
    m_teleportTime = 0.25f;
    return true;
}

void RollingBoss::startWarning() {
    constexpr std::array<sf::Vector2i, 4> directions{{{1,0}, {-1,0}, {0,1}, {0,-1}}};
    const auto end = m_playableArea.position + m_playableArea.size;
    auto distance = [&](sf::Vector2i dir) -> float {
        if (dir.x > 0) return end.x - config::BOSS_SIZE - m_gridPosition.x;
        if (dir.x < 0) return m_gridPosition.x - m_playableArea.position.x;
        if (dir.y > 0) return end.y - config::BOSS_SIZE - m_gridPosition.y;
        return m_gridPosition.y - m_playableArea.position.y;
    };
    // Giới hạn quãng lăn bởi tường giữ lại từ giai đoạn sinh tồn.
    auto freeDistance = [&](sf::Vector2i dir) {
        const int maxSteps = int(std::min<float>(distance(dir), config::BOSS_ROLL_DISTANCE));
        int safe = 0;
        for(int step=1;step<=maxSteps;++step) {
            const auto pos=m_gridPosition+sf::Vector2f(dir)*float(step);
            if(std::any_of(m_wallCells.begin(),m_wallCells.end(),[&](auto c){return overlaps(pos,pos,c);})) break;
            safe=step;
        }
        return float(safe);
    };
    auto choices = directions;
    std::shuffle(choices.begin(), choices.end(), m_random);
    m_direction = choices.front();
    for (auto direction : choices) {
        if (freeDistance(direction) > 0) { m_direction = direction; break; }
    }
    m_remainingDistance = freeDistance(m_direction);
    m_warningElapsed = 0;
    m_state = BossState::WARNING;
}

void RollingBoss::setOccupiedCells(const std::vector<sf::Vector2i>& snakeCells,
                                  const std::vector<sf::Vector2i>& appleCells, const std::vector<sf::Vector2i>& wallCells) {
    m_wallCells = wallCells;
    m_snakeCells = snakeCells;
    m_appleCells = appleCells;
}

void RollingBoss::checkWaveHit() {
    if (m_waveRadius == 0 || m_waveHasHit || m_snakeCells.empty()) return;
    const auto offset = m_snakeCells.front() - m_waveCenter;
    if (std::max(std::abs(offset.x), std::abs(offset.y)) == m_waveRadius) {
        m_waveHasHit = true;
        m_events.hasWaveHitHead = true;
    }
}

void RollingBoss::advanceWave(float elapsed, sf::Vector2f from, sf::Vector2f to) {
    if (!m_hasPosition || elapsed <= 0) return;
    checkWaveHit();
    float remaining = elapsed;
    while (remaining > 0) {
        const float duration = m_waveRadius ? config::WAVE_STEP_TIME : config::WAVE_CHARGE_TIME;
        const float needed = duration - m_waveTimer;
        if (remaining < needed) {
            m_waveTimer += remaining;
            break;
        }
        remaining -= needed;
        m_waveTimer = 0;
        if (m_waveRadius == 0) {
            // Giữ tâm tại ô chứa tâm Boss vào đúng thời điểm phát sóng.
            const auto pos = from + (to - from) * (1.f - remaining / elapsed);
            const float half = config::BOSS_SIZE / 2.f;
            m_waveCenter = {int(std::floor(pos.x + half)), int(std::floor(pos.y + half))};
            m_waveHasHit = false;
        }
        m_waveRadius = m_waveRadius == config::WAVE_MAX_RADIUS ? 0 : m_waveRadius + 1;
        checkWaveHit();
    }
}

void RollingBoss::update(float gameDeltaTime) {
    m_events = {};
    if (!isAlive() || !std::isfinite(gameDeltaTime) || gameDeltaTime <= 0) return;
    float remaining = gameDeltaTime;
    while (remaining > 0) {
        if (m_state == BossState::TELEPORT) {
            if (!teleport(m_snakeCells, m_appleCells)) {
                for (auto cell : m_snakeCells)
                    if (occupiesCell(cell)) m_events.hasSnakeContact = true;
                advanceWave(remaining, m_gridPosition, m_gridPosition);
                m_flashTime = std::max(0.f, m_flashTime - remaining);
                m_teleportTime = std::max(0.f, m_teleportTime - remaining);
                break;
            }
            startWarning();
            m_events.hasTeleported = m_events.hasStartedWarning = true;
        }
        const auto previous = m_gridPosition;
        float step;
        if (m_state == BossState::WARNING) {
            const float duration = isEnraged() ? config::BOSS_ENRAGED_WARNING_DURATION : config::BOSS_WARNING_DURATION;
            const float needed = std::max(0.f, duration - m_warningElapsed);
            step = std::min(remaining, needed);
            m_warningElapsed += step;
            if (step >= needed) m_state = BossState::ROLLING;
        } else {
            const float speed = isEnraged() ? config::BOSS_ENRAGED_SPEED : config::BOSS_SPEED;
            const float needed = m_remainingDistance / speed;
            step = std::min(remaining, needed);
            const float travel = step >= needed ? m_remainingDistance : step * speed;
            m_gridPosition += sf::Vector2f(m_direction) * travel;
            m_rotation += travel * 180.f / 3.14159265f * (m_direction.x+m_direction.y);
            m_remainingDistance -= travel;
            if (step >= needed) {
                m_gridPosition = {std::round(m_gridPosition.x), std::round(m_gridPosition.y)};
                m_state = BossState::TELEPORT;
            }
        }
        for (auto cell : m_snakeCells)
            if (overlaps(previous, m_gridPosition, cell)) m_events.hasSnakeContact = true;
        m_flashTime = std::max(0.f, m_flashTime - step);
        m_teleportTime = std::max(0.f, m_teleportTime - step);
        advanceWave(step, previous, m_gridPosition);
        remaining -= step;
    }
    return;
}

bool RollingBoss::occupiesCell(sf::Vector2i cell) const {
    return isAlive() && m_hasPosition && overlaps(m_gridPosition, m_gridPosition, cell);
}

bool RollingBoss::containsAimPoint(sf::Vector2f gridPoint) const {
    const float radius = config::BOSS_SIZE / 2.f;
    const auto offset = gridPoint - m_gridPosition - sf::Vector2f{radius, radius};
    return isAlive() && m_hasPosition && offset.lengthSquared() <= radius * radius;
}

void RollingBoss::takeDamage(int damage) {
    if (!isAlive() || damage <= 0) return;
    Boss::takeDamage(damage);
    m_flashTime = 0.22f;
    if (!isAlive()) m_state = BossState::DEAD;
}
