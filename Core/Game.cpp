#include "Game.h"
#include "Config.h"
#include "../UI/Draw.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
// Adapter: không sửa kiểu trả về takeDamage() của thành viên 3.
class BossCombatAdapter final : public ICombatBoss {
public:
    explicit BossCombatAdapter(RollingBoss* boss):m_boss(boss){}
    bool isActive() const override {return m_boss && m_boss->hasPosition();}
    bool isAlive() const override {return m_boss&&m_boss->isAlive();}
    sf::FloatRect getWorldHitbox() const override {
        if(!m_boss)return {};
        const float size=config::BOSS_SIZE*Config::TILE_SIZE;
        return {m_boss->getGridPosition()*Config::TILE_SIZE+sf::Vector2f{0,Config::HUD_TOP_HEIGHT},{size,size}};
    }
    bool takeDamage(int n) override {if(!m_boss)return false;m_boss->takeDamage(n);return !m_boss->isAlive();}
private:
    RollingBoss* m_boss;
};
}
Game::Game(const std::filesystem::path& assets,bool debugBoss):
    m_window(sf::VideoMode({Config::WINDOW_WIDTH,Config::WINDOW_HEIGHT}),"Snake Breaker"),
    m_view(sf::FloatRect({0,0},{float(Config::WINDOW_WIDTH),float(Config::WINDOW_HEIGHT)})),
    m_menu(m_font),m_hud(m_font),m_debugBoss(debugBoss){
    m_window.setFramerateLimit(Config::TARGET_FPS);m_window.setKeyRepeatEnabled(false);m_window.setView(m_view);
    bool loaded=false;
    for(const auto& path:{assets/"Fonts/game_font.ttf",std::filesystem::path("C:/Windows/Fonts/segoeui.ttf"),std::filesystem::path("C:/Windows/Fonts/arial.ttf"),std::filesystem::path("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")})
        if(std::filesystem::exists(path)&&m_font.openFromFile(path)){loaded=true;break;}
    if(!loaded)throw std::runtime_error("No UI font found. Install a system font or put game_font.ttf in Assets/Fonts.");
    m_bossSkin = assets / "Textures/gravital.png";
    m_menu.loadTheme(assets);m_hud.loadTheme(assets);m_map.loadTheme(assets);
    const std::array<const char*,3> appleNames{"apple_red.png","apple_blue.png","apple_gold.png"};
    for(std::size_t i=0;i<appleNames.size();++i)m_appleArtReady[i]=ui::load(m_appleArt[i],assets/"Textures/World"/appleNames[i]);
    m_snake.loadSkin(assets/"Textures/Snake");m_effects.loadOptionalAssets();m_effects.setSharedFont(&m_font);m_audio.load(assets/"Audio");
}
void Game::run(){
    sf::Clock clock;
    while(m_window.isOpen()){
        const float dt=std::min(0.05f,clock.restart().asSeconds());
        input();if(!m_window.isOpen())break;
        update(dt);render();
    }
}
void Game::restart(){
    m_audio.stop();m_map.reset();m_snake.reset();m_boss.reset();m_apple.reset();
    m_effects.clearAll();m_shake.reset();m_combat.resetAll();m_phase=GamePhase::SURVIVAL_PHASE;
    m_elapsed=0;m_endDelay=0;m_remaining=config::COUNTDOWN_DURATION;m_spaceAim=false;m_instructions=false;
    spawnApple();m_state=GameState::COUNTDOWN;
}
std::vector<sf::Vector2i> Game::appleCells() const {return m_apple?std::vector<sf::Vector2i>{m_apple->getGridPosition()}:std::vector<sf::Vector2i>{};}
std::vector<sf::Vector2i> Game::bossCells() const {
    std::vector<sf::Vector2i> cells;
    if(m_boss)for(int y=1;y<config::MAP_HEIGHT-1;++y)for(int x=1;x<config::MAP_WIDTH-1;++x)if(m_boss->occupiesCell({x,y}))cells.push_back({x,y});
    return cells;
}
void Game::spawnApple(){m_apple=m_spawner.spawnApple(m_snake,m_map.innerWalls(),bossCells());}
GameStats Game::stats() const {return {m_snake.getAppleCount(),m_snake.getLives(),m_elapsed,m_combat.getStats()};}
void Game::enterBoss(){
    if(m_phase==GamePhase::BOSS_PHASE)return;
    // Không xóa tường: giữ nguyên bản đồ mà người chơi vừa xây dựng/phá.
    m_map.stopSpawning();m_phase=GamePhase::BOSS_PHASE;m_snake.initBossPhaseAmmo();
    m_combat.setGameStage(GameStage::Stage2_BossFight,&m_effects);m_remaining=config::BOSS_INCOMING_DURATION;m_state=GameState::BOSS_INCOMING;
    m_audio.play(SoundCue::Warning);
}
void Game::finish(bool won){
    if(m_state!=GameState::PLAYING)return;
    m_state=won?GameState::VICTORY:GameState::GAME_OVER;m_endDelay=0.85f;
    m_effects.setSlowMotionVisualActive(false);m_audio.stop();m_audio.play(won?SoundCue::Victory:SoundCue::Defeat);
}
void Game::pause(){
    if(m_state!=GameState::PLAYING&&m_state!=GameState::COUNTDOWN&&m_state!=GameState::BOSS_INCOMING)return;
    if(m_combat.isAiming()){BossCombatAdapter boss(m_boss.get());m_combat.tryToggleAim(m_snake,&boss,m_effects);}
    m_spaceAim=false;m_beforePause=m_state;m_state=GameState::PAUSED;m_audio.pause();
}
void Game::resume(){if(m_state==GameState::PAUSED){m_state=m_beforePause;m_audio.resume();}}
void Game::action(MenuAction a){
    switch(a){
        case MenuAction::Play:case MenuAction::Restart:restart();break;
        case MenuAction::Instructions:m_instructions=true;break;
        case MenuAction::Back:m_instructions=false;break;
        case MenuAction::Exit:m_window.close();break;
        case MenuAction::Resume:resume();break;
        case MenuAction::MainMenu:m_audio.stop();m_state=GameState::MAIN_MENU;m_instructions=false;break;
        default:break;
    }
}
sf::Vector2f Game::mouseWorld(sf::Vector2i pixel) const {return m_window.mapPixelToCoords(pixel,m_shake.applyToView(m_view));}
void Game::processCombatEvents(){
    const auto flags=m_combat.getLastFrameEvents();
    if(flags.wallBreakActivated)m_audio.play(SoundCue::Blast);
    if(flags.gunShotFired)m_audio.play(SoundCue::Shot);
    if(flags.bossHit)m_audio.play(SoundCue::BossHit);
    m_combat.clearFrameEvents();
    if(flags.bossDefeated)finish(true);
}
void Game::input(){
    while(const auto ev=m_window.pollEvent()){
        if(ev->is<sf::Event::Closed>()){m_window.close();return;}
        if(ev->is<sf::Event::FocusLost>()){pause();continue;}
        if(const auto* key=ev->getIf<sf::Event::KeyPressed>()){
            using K=sf::Keyboard::Key;
            if(key->code==K::Escape){
                if(m_state==GameState::PAUSED)resume();
                else if(m_state==GameState::MAIN_MENU&&m_instructions)m_instructions=false;
                else pause();continue;
            }
            if(key->code==K::Enter&&m_state==GameState::MAIN_MENU&&!m_instructions){restart();continue;}
            if(m_state!=GameState::PLAYING)continue;
            if(m_debugBoss&&key->code==K::Tab){enterBoss();continue;}
            m_snake.handleKeyPress(key->code);
            if(key->code==Config::WALL_BREAK_KEY){m_combat.tryActivateWallBreak(m_map,m_snake,m_effects,m_shake);processCombatEvents();}
            if(key->code==K::Space&&m_phase==GamePhase::BOSS_PHASE&&!m_combat.isAiming()){
                BossCombatAdapter boss(m_boss.get());m_spaceAim=m_combat.tryToggleAim(m_snake,&boss,m_effects)&&m_combat.isAiming();
            }
        }
        if(const auto* key=ev->getIf<sf::Event::KeyReleased>()){
            if(key->code==sf::Keyboard::Key::Space&&m_spaceAim){
                if(m_combat.isAiming()){BossCombatAdapter boss(m_boss.get());m_combat.tryToggleAim(m_snake,&boss,m_effects);}m_spaceAim=false;
            }
        }
        if(const auto* click=ev->getIf<sf::Event::MouseButtonPressed>()){
            if(m_state!=GameState::PLAYING){
                if(click->button==sf::Mouse::Button::Left && m_endDelay<=0)action(m_menu.click(m_state,m_instructions,m_window.mapPixelToCoords(click->position,m_view)));continue;
            }
            BossCombatAdapter boss(m_boss.get());
            if(click->button==sf::Mouse::Button::Right){m_spaceAim=false;m_combat.tryToggleAim(m_snake,&boss,m_effects);}
            if(click->button==sf::Mouse::Button::Left){
                m_combat.tryFireShot(mouseWorld(click->position),m_map,m_snake,&boss,m_effects,m_shake);processCombatEvents();
            }
        }
    }
}
void Game::update(float dt){
    if(m_state==GameState::PAUSED||m_state==GameState::MAIN_MENU)return;
    m_audio.update();
    if(m_state==GameState::VICTORY||m_state==GameState::GAME_OVER){m_endDelay=std::max(0.f,m_endDelay-dt);m_effects.update(dt);m_shake.update(dt);return;}
    if(m_state==GameState::COUNTDOWN||m_state==GameState::BOSS_INCOMING){
        m_remaining-=dt;if(m_remaining>0)return;
        const bool bossStage=m_state==GameState::BOSS_INCOMING;
        if(bossStage){
            m_boss=std::make_unique<RollingBoss>(sf::IntRect({1,1},{config::MAP_WIDTH-2,config::MAP_HEIGHT-2}));
            m_boss->loadSkin(m_bossSkin);
            m_boss->setOccupiedCells(m_snake.getBody(),appleCells(),m_map.innerWalls());m_boss->update(0.001f);
        }
        m_state=GameState::PLAYING;m_audio.music(bossStage);return;
    }
    m_elapsed+=dt;
    BossCombatAdapter boss(m_boss.get());
    m_combat.update(dt,m_snake,&boss,m_effects);
    const float sim=dt*m_combat.getTimeScale();
    auto walls=m_map.innerWalls();auto bossTiles=bossCells();
    const auto oldHead=m_snake.getHeadGridPos();
    m_snake.update(sim);
    bool hurt=m_snake.handleCollisions(walls,bossTiles);
    if(hurt){m_audio.play(SoundCue::Hurt);m_effects.spawnSnakeDeathBurst(m_map.gridToWorldCenter(oldHead.x,oldHead.y));m_shake.trigger();}
    if(!m_snake.isAlive()){finish(false);return;}
    if(m_apple&&m_snake.getHeadGridPos()==m_apple->getGridPosition()){
        m_apple->onEat(m_snake,m_phase);m_apple.reset();m_audio.play(SoundCue::Eat);
        const auto h=m_snake.getHeadGridPos();m_effects.spawnWallSkillPulse(m_map.gridToWorldCenter(h.x,h.y),Config::TILE_SIZE);
        if(m_phase==GamePhase::SURVIVAL_PHASE&&m_snake.hasReachedBossPhaseThreshold()){spawnApple();enterBoss();return;}
    }
    if(m_phase==GamePhase::SURVIVAL_PHASE){
        m_map.update(sim,m_snake.getAppleCount(),m_snake.getBody(),appleCells());
    }else if(m_boss){
        walls=m_map.innerWalls();m_boss->setOccupiedCells(m_snake.getBody(),appleCells(),walls);m_boss->update(sim);
        auto events=m_boss->getEvents();
        if(events.hasTeleported)m_audio.play(SoundCue::Teleport);
        if(events.hasStartedWarning)m_audio.play(SoundCue::Warning);
        if(events.hasSnakeContact||events.hasWaveHitHead){
            const auto h=m_snake.getHeadGridPos();
            if(m_snake.takeDamage(1,walls,bossCells())){m_audio.play(SoundCue::Hurt);m_effects.spawnSnakeDeathBurst(m_map.gridToWorldCenter(h.x,h.y));m_shake.trigger();}
        }
        // Boss lăn qua ô táo: di chuyển táo sang vị trí hợp lệ, không cộng tài nguyên.
        if(m_apple&&m_boss->occupiesCell(m_apple->getGridPosition()))m_apple.reset();
        if(!m_snake.isAlive()){finish(false);return;}
    }
    if(!m_apple)spawnApple();
    if(m_apple)m_apple->update(sim);
    m_effects.update(dt);m_shake.update(dt);
}
void Game::renderApple(){
    if(!m_apple||!m_apple->isActive())return;
    const auto kind=m_apple->getType();
    const std::size_t i=kind==AppleType::NORMAL_APPLE?0:kind==AppleType::ENERGY_APPLE?1:2;
    if(!m_appleArtReady[i]){m_apple->render(m_window);return;}
    const float size=35.f+2.f*std::sin(m_elapsed*5.f);
    const auto p=config::gridToPixel(m_apple->getGridPosition())+sf::Vector2f{(Config::TILE_SIZE-size)/2,(Config::TILE_SIZE-size)/2};
    ui::image(m_window,m_appleArt[i],p,{size,size});
}
void Game::render(){
    m_window.clear(sf::Color(15,30,24));
    const auto pixel=sf::Mouse::getPosition(m_window);
    if(m_state!=GameState::MAIN_MENU){
        m_window.setView(m_shake.applyToView(m_view));m_map.render(m_window);
        if (m_boss) m_boss->renderWaveOnGround(m_window, config::gridToPixel({0, 0}), config::TILE_SIZE);
        renderApple();
        if(m_snake.canBlast()){
            auto h=m_snake.getHeadGridPos();sf::RectangleShape area({120,120});area.setOrigin({60,60});area.setPosition(m_map.gridToWorldCenter(h.x,h.y));area.setFillColor(sf::Color(230,240,100,18));area.setOutlineThickness(-2);area.setOutlineColor(sf::Color(220,245,110,120));m_window.draw(area);
        }
        m_snake.render(m_window);if(m_boss)m_boss->render(m_window);
        BossCombatAdapter boss(m_boss.get());
        if(m_state==GameState::PLAYING)m_combat.renderAimingWorldUI(m_window,mouseWorld(pixel),m_map,m_snake,&boss);
        m_effects.renderWorldEffects(m_window);
        m_window.setView(m_view);m_effects.renderScreenOverlay(m_window,{float(Config::WINDOW_WIDTH),float(Config::WINDOW_HEIGHT)});
        m_hud.render(m_window,stats(),m_snake.getEnergy(),m_snake.getAmmo(),m_boss?m_boss->getHealth():100,m_phase==GamePhase::BOSS_PHASE,m_combat);
    }
    m_window.setView(m_view);
    if(m_endDelay<=0)m_menu.render(m_window,m_state,m_instructions,m_remaining,stats(),m_window.mapPixelToCoords(pixel,m_view));
    m_window.display();
}
