#pragma once
#include "../Core/Entity.h"

// Lớp cơ sở quản lý máu. Các thông số được truyền từ cấu hình của game.
class Boss : public Entity {
public:
    virtual ~Boss() = default;

    int getHealth() const;
    int getMaxHealth() const;
    bool isAlive() const;
    bool isEnraged() const;
    virtual void takeDamage(int damage);

protected:
    Boss(int maxHealth, int enragedHealthThreshold);

private:
    int m_maxHealth;
    int m_enragedHealthThreshold;
    int m_health;
};
