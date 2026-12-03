#pragma once
#include "Entity.h"

class Wall final : public Entity {
public:
    Wall(sf::Vector2i gridPosition, bool isDestructible);
    void update(float deltaTime) override;
    void render(sf::RenderWindow& window) override;
    bool isDestructible() const;

private:
    bool m_isDestructible;
};
