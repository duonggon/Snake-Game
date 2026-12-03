#include "Core/Map.h"
#include "Player/AppleSpawner.h"
#include "Enemy/RollingBoss.h"
#include "Combat/CombatSystem.h"
#include "Effects/EffectManager.h"
#include "Effects/ScreenShake.h"
#include <algorithm>
#include <iostream>
#include <cmath>
#include <set>
int main(){
    int fails=0;auto check=[&](bool ok,const char* msg){std::cout<<(ok?"PASS ":"FAIL ")<<msg<<'\n';if(!ok)++fails;};
    Map map(17);Snake snake;AppleSpawner spawner(19);
    auto body=snake.getBody();std::vector<sf::Vector2i> items{{15,12}};
    check(map.innerWalls().empty()&&map.isBlocked({0,0}),"Initial map has border only");
    map.update(2.2f,0,body,items);check(!map.pendingWall(),"No early wall");
    map.update(.1f,0,body,items);auto pending=map.pendingWall();check(pending.has_value()&&map.innerWalls().empty(),"Warning non-solid");
    map.update(.5f,0,body,items);check(map.innerWalls().size()==1,"First wall at 2.8s");
    const auto saved=map.innerWalls();map.stopSpawning();map.update(100,10,body,items);check(map.innerWalls()==saved&&!map.pendingWall(),"Boss transition retains walls, stops spawning");
    map.destroyWall(0,0);check(map.isBlocked({0,0}),"Border cannot be destroyed");
    map.reset();map.update(2.3f,0,body,items);pending=map.pendingWall();
    if(pending)map.update(.5f,0,body,{*pending});check(pending&&map.innerWalls().empty(),"Recheck pending wall avoids apple");
    for(int i=0;i<50;++i){map.update(.5f,9,body,items);map.update(.5f,9,body,items);}check(map.innerWalls().size()==30,"Wall cap 30");
    check(snake.getLives()==3&&snake.getLength()==3,"Snake begins with 3 lives and 3 segments");
    snake.setDirection(Direction::LEFT);snake.moveStep();check(snake.getHeadGridPos().x==6,"Reject reverse direction");
    for(int i=0;i<5;++i){auto apple=spawner.createAppleByType(AppleType::NORMAL_APPLE,{10,10});apple->onEat(snake,GamePhase::SURVIVAL_PHASE);}
    check(snake.getEnergy()==100&&snake.getAppleCount()==5,"Five red apples charge energy and count");
    CombatSystem combat;EffectManager effects;ScreenShake shake;const int len=snake.getLength();
    check(combat.canUseWallBreak(snake)&&combat.tryActivateWallBreak(map,snake,effects,shake)>=0&&snake.getEnergy()==0&&snake.getLength()==len,"Actual Snake+Combat energy, no segment loss");
    snake.initBossPhaseAmmo();check(snake.getAmmo()==3,"Boss grants three ammo");
    auto blue=spawner.createAppleByType(AppleType::ENERGY_APPLE,{10,10});blue->onEat(snake,GamePhase::BOSS_PHASE);check(snake.getAmmo()==5&&snake.getEnergy()==60,"Blue apple caps ammo and charges blast in boss phase");
    check(snake.consumeAmmo(1)&&snake.getAmmo()==4,"Ammo consumption");
    snake.grow(99);check(snake.getLength()==12,"Length cap");
    check(snake.takeDamage(1, map.innerWalls(),{})&&snake.getLives()==2&&snake.isInvincible(),"Collision costs one life and enables invincibility");
    std::set<std::pair<int,int>> unique;bool safe=true;for(auto c:snake.getBody()){unique.emplace(c.x,c.y);safe &= !map.isBlocked(c);}check(safe&&unique.size()==12,"Safe long snake respawn, unique cells");
    check(!snake.takeDamage(),"Invincibility prevents duplicate damage");
    auto yellow=spawner.createAppleByType(AppleType::HEALTH_APPLE,{10,10});yellow->onEat(snake,GamePhase::BOSS_PHASE);check(snake.getLives()==3,"Yellow restores life");
    auto a=spawner.spawnApple(snake,map.innerWalls(),{{18,12}});check(a&&!snake.isOccupying(a->getGridPosition())&&!map.isBlocked(a->getGridPosition())&&a->getGridPosition()!=sf::Vector2i{18,12},"Actual apple spawns at safe cell");
    RollingBoss boss(sf::IntRect({1,1},{22,16}),21);boss.setOccupiedCells(snake.getBody(),items,map.innerWalls());boss.update(.01f);
    check(boss.hasPosition()&&boss.getHealth()==100&&boss.getState()==BossState::WARNING,"Actual boss initializes at safe location");
    bool avoided=true;for(int i=0;i<1000;++i){boss.update(.025f);for(auto c:map.innerWalls())if(boss.occupiesCell(c))avoided=false;}check(avoided,"Boss avoids retained walls while rolling and teleporting");
    boss.takeDamage(50);check(boss.isEnraged(),"Boss enrages at 50 HP");boss.takeDamage(50);check(!boss.isAlive()&&boss.getState()==BossState::DEAD,"Boss death state");
    combat.setGameStage(GameStage::Stage2_BossFight);check(std::abs(Config::SLOW_MOTION_FACTOR-.05f)<.00001f,"Slow motion stays 5 percent");
    return fails?1:0;
}
