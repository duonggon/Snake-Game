#pragma once
#include "../Combat/CombatInterfaces.h"
struct GameStats {
    int apples=0, lives=3;
    float elapsed=0;
    CombatStats combat;
};
