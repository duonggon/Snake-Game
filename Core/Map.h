#pragma once
#include "Wall.h"
#include "../Combat/CombatInterfaces.h"
#include <optional>
#include <filesystem>
#include <random>
#include <vector>

// Core: bản đồ sở hữu tường thật, không phụ thuộc trực tiếp Snake hay Boss.
class Map final : public ICombatMap {
public:
    explicit Map(unsigned seed = std::random_device{}());
    void reset();
    void loadTheme(const std::filesystem::path& assets);
    void update(float dt, int apples, const std::vector<sf::Vector2i>& snake,
                const std::vector<sf::Vector2i>& items);
    void stopSpawning();
    bool isInsideBounds(int col,int row) const override;
    bool isDestructibleWall(int col,int row) const override;
    bool isBlocked(sf::Vector2i pos) const;
    void destroyWall(int col,int row) override;
    sf::Vector2f gridToWorldCenter(int col,int row) const override;
    std::vector<sf::Vector2i> innerWalls() const;
    std::optional<sf::Vector2i> pendingWall() const { return m_pending; }
    void render(sf::RenderWindow& window);
private:
    bool canSpawn(sf::Vector2i pos, const std::vector<sf::Vector2i>& snake,
                  const std::vector<sf::Vector2i>& items) const;
    std::vector<Wall> m_walls;
    std::optional<sf::Vector2i> m_pending;
    std::mt19937 m_rng;
    float m_timer=0, m_warning=0;
    bool m_spawning=true;
    sf::Texture m_floor,m_stone,m_brick,m_orbit;
    bool m_textured=false,m_orbitReady=false;
};
