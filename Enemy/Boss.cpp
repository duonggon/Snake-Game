#include "Boss.h"

#include <algorithm>
#include <stdexcept>

Boss::Boss(int maxHealth, int enragedHealthThreshold)
    : m_maxHealth(maxHealth),
      m_enragedHealthThreshold(enragedHealthThreshold),
      m_health(maxHealth) {
    if (maxHealth <= 0 || enragedHealthThreshold < 0 ||
        enragedHealthThreshold > maxHealth) {
        throw std::invalid_argument("Invalid boss health configuration");
    }
}

int Boss::getHealth() const {
    return m_health;
}

int Boss::getMaxHealth() const {
    return m_maxHealth;
}

bool Boss::isAlive() const {
    return m_health > 0;
}

bool Boss::isEnraged() const {
    return isAlive() && m_health <= m_enragedHealthThreshold;
}

void Boss::takeDamage(int damage) {
    if (damage > 0) {
        m_health -= std::min(damage, m_health);
    }
}
