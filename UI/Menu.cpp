#include "Menu.h"
#include "Draw.h"
#include "HUD.h"
#include "../Core/Config.h"
#include <cmath>
#include <iomanip>
#include <sstream>
void Menu::loadTheme(const std::filesystem::path& assets){
    m_instructionsReady=ui::load(m_instructions,assets/"UI/instructions_frame.png");
    m_buttonReady=ui::load(m_button,assets/"UI/button.png");
    m_portraitReady=ui::load(m_portrait,assets/"UI/portrait.png");
    const std::array<const char*,3> files{"apple_red.png","apple_blue.png","apple_gold.png"};
    for(std::size_t i=0;i<files.size();++i)m_appleReady[i]=ui::load(m_apples[i],assets/"Textures/World"/files[i]);
}
std::vector<Button> Menu::buttons(GameState state,bool instructions) const {
    using A=MenuAction;
    if(state==GameState::MAIN_MENU){
        if(instructions)return {{{{350,737},{260,57}},"Back",A::Back,true}};
        return {{{{320,340},{320,64}},"Play",A::Play,true},{{{320,422},{320,64}},"Instructions",A::Instructions},{{{320,504},{320,64}},"Exit",A::Exit}};
    }
    if(state==GameState::PAUSED)return {{{{320,330},{320,60}},"Resume",A::Resume,true},{{{320,406},{320,60}},"Restart",A::Restart},{{{320,482},{320,60}},"Main Menu",A::MainMenu}};
    if(state==GameState::VICTORY||state==GameState::GAME_OVER)return {{{{195,620},{270,62}},"Restart",A::Restart,true},{{{495,620},{270,62}},"Main Menu",A::MainMenu}};
    return {};
}
MenuAction Menu::click(GameState state,bool instructions,sf::Vector2f pos) const {for(const auto& b:buttons(state,instructions)) if(b.area.contains(pos)) return b.action;return MenuAction::None;}
void Menu::render(sf::RenderWindow& w,GameState state,bool instructions,float remaining,const GameStats& stats,sf::Vector2f mouse) const {
    using namespace ui;
    if(state==GameState::PLAYING)return;
    if(state==GameState::COUNTDOWN||state==GameState::BOSS_INCOMING){
        rect(w,{0,Config::HUD_TOP_HEIGHT},{960,Config::MAP_ROWS*Config::TILE_SIZE},sf::Color(10,20,15,175));
        frame(w,{230,290},{500,230},bg);
        text(w,m_font,state==GameState::COUNTDOWN?std::to_string(std::max(1,int(std::ceil(remaining)))):"Boss Incoming",{480,380},state==GameState::COUNTDOWN?92:46,lime,true);
        text(w,m_font,state==GameState::COUNTDOWN?"Sẵn sàng":"Chuẩn bị ngắm bắn",{480,465},25,muted,true);return;
    }
    if(state==GameState::MAIN_MENU){
        rect(w,{0,0},{960,float(Config::WINDOW_HEIGHT)},bg);
        for(int y=0;y<22;++y)for(int x=0;x<24;++x)if((x+y)%2==0)rect(w,{float(x*40),float(y*40)},{39,39},sf::Color(13,39,33));
        if(instructions){
            if(m_instructionsReady)image(w,m_instructions,{0,0},{960,float(Config::WINDOW_HEIGHT)});
            else {frame(w,{25,20},{910,808},bg);text(w,m_font,"Hướng dẫn",{480,90},48,lime,true);}
            frame(w,{131,151},{698,524},sf::Color(10,40,35));
            const std::array<std::string,5> keys{"WASD / ↑↓←→","E","Space / chuột phải","Chuột trái","Esc"};
            const std::array<std::string,5> descriptions{"Di chuyển","Phá tường khi năng lượng đủ 100%","Giữ Space hoặc bật/tắt bằng chuột phải để ngắm","Bắn Boss trong bán kính 5 ô (15 HP/phát)","Tạm dừng / tiếp tục"};
            for(std::size_t i=0;i<keys.size();++i){
                const float y=166.f+float(i)*53.f;
                frame(w,{150,y+4},{190,35},sf::Color(19,62,54));text(w,m_font,keys[i],{245,y+21},15,lime,true);
                text(w,m_font,descriptions[i],{355,y+10},17,pale);
                rect(w,{150,y+49},{660,1},sf::Color(94,109,70));
            }
            const std::array<std::string,3> names{"Táo đỏ","Táo xanh dương","Táo vàng"};
            const std::array<std::string,3> info{"+1 đốt, +20% năng lượng; thêm 1 đạn ở màn Boss","+60% năng lượng; thêm 3 đạn ở màn Boss","+1 mạng (tối đa 3 mạng)"};
            for(std::size_t i=0;i<3;++i){
                const float y=438.f+float(i)*52.f;
                if(m_appleReady[i])image(w,m_apples[i],{160,y},{40,40});
                else {sf::CircleShape a(14.f);a.setPosition({170,y+5});a.setFillColor(i==0?sf::Color(220,60,50):i==1?sf::Color(50,140,220):sf::Color(240,190,50));w.draw(a);}
                text(w,m_font,names[i],{218,y+11},17,lime);text(w,m_font,info[i],{370,y+11},16,pale);
                rect(w,{150,y+46},{660,1},sf::Color(94,109,70));
            }
            text(w,m_font,"Ăn đủ 10 táo để gặp Boss  •  Tường được giữ lại",{480,623},19,lime,true);
            text(w,m_font,"Bắn trượt vẫn mất đạn  •  Ngắm làm chậm thời gian còn 5%",{480,651},15,muted,true);
        }else{
            frame(w,{26,25},{908,798},sf::Color(8,28,24));
            if(m_portraitReady)image(w,m_portrait,{54,53},{260,143});
            text(w,m_font,"SNAKE BREAKER",{565,130},51,lime,true);
            text(w,m_font,"SURVIVE  /  BREAK WALLS  /  DEFEAT THE BOSS",{565,190},17,muted,true);
            frame(w,{275,275},{410,325},sf::Color(11,44,37));
            text(w,m_font,"WASD / phím mũi tên để di chuyển",{480,707},20,muted,true);
            text(w,m_font,"SPECULATIVE EVOLUTION  •  OOP GAME PROJECT",{480,768},14,lime,true);
        }
    } else {
        rect(w,{0,0},{960,float(Config::WINDOW_HEIGHT)},sf::Color(5,15,13,225));
        frame(w,{120,115},{720,600},bg);
        const bool pause=state==GameState::PAUSED;
        text(w,m_font,pause?"Pause":state==GameState::VICTORY?"Victory":"Game Over",{480,195},62,state==GameState::GAME_OVER?sf::Color(246,136,126):lime,true);
        if(pause)text(w,m_font,"Đồng hồ dừng khi tạm nghỉ",{480,268},20,muted,true);
        else {
            std::ostringstream acc;acc<<std::fixed<<std::setprecision(1)<<stats.combat.getAccuracyPercent()<<'%';
            const std::vector<std::string> values={"Táo đã ăn: "+std::to_string(stats.apples),"Tường đã phá: "+std::to_string(stats.combat.totalWallsDestroyed),"Lần dùng kỹ năng: "+std::to_string(stats.combat.wallBreakUsedCount),"Đạn đã bắn: "+std::to_string(stats.combat.shotsFired),"Bắn trúng: "+std::to_string(stats.combat.shotsHit),"Chính xác: "+(stats.combat.shotsFired?acc.str():"—"),"Thời gian: "+HUD::clockText(stats.elapsed),"Mạng còn lại: "+std::to_string(stats.lives)};
            for(std::size_t i=0;i<values.size();++i){const float x=160+float(i%2)*320,y=265+float(i/2)*75;frame(w,{x,y},{310,60},panel);text(w,m_font,values[i],{x+16,y+16},20);}
        }
    }
    for(const auto& b:buttons(state,instructions)){
        const bool hover=b.area.contains(mouse);
        if(m_buttonReady){image(w,m_button,b.area.position,b.area.size);if(hover)rect(w,b.area.position+sf::Vector2f{20,8},b.area.size-sf::Vector2f{40,16},sf::Color(80,220,170,32));}
        else frame(w,b.area.position,b.area.size,hover?sf::Color(32,100,82):b.primary?sf::Color(25,73,59):panel);
        text(w,m_font,b.label,b.area.position+b.area.size*0.5f,25,pale,true);
    }
}
