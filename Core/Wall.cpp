#include "Wall.h"
#include "Config.h"

Wall::Wall(sf::Vector2i gridPosition, bool isDestructible)
    : Entity(gridPosition), m_isDestructible(isDestructible) {}

void Wall::update(float) {
    // Tường đứng yên, không cần cập nhật chuyển động.
}

void Wall::render(sf::RenderWindow& window) {
    sf::RectangleShape shape({float(config::TILE_SIZE - 2), float(config::TILE_SIZE - 2)});
    shape.setPosition(config::gridToPixel(m_gridPosition)+sf::Vector2f{1.f,1.f});
    shape.setFillColor(m_isDestructible ? sf::Color(157, 100, 61) : sf::Color(78, 91, 110));
    shape.setOutlineThickness(-1.5f);
    shape.setOutlineColor(m_isDestructible ? sf::Color(220,140,82) : sf::Color(113,126,142));
    window.draw(shape);
    if(m_isDestructible){sf::RectangleShape line({32.f,2.f});line.setPosition(config::gridToPixel(m_gridPosition)+sf::Vector2f{4.f,19.f});line.setFillColor(sf::Color(100,54,35));window.draw(line);}
}

bool Wall::isDestructible() const { return m_isDestructible; }
