#include "HUD.h"
#include "Draw.h"
#include "../Core/Config.h"
#include <iomanip>
#include <sstream>
#include <cmath>
std::string HUD::clockText(float seconds){int s=static_cast<int>(seconds);std::ostringstream o;o<<std::setfill('0')<<std::setw(2)<<s/60<<':'<<std::setw(2)<<s%60;return o.str();}
void HUD::loadTheme(const std::filesystem::path& assets){m_ready=ui::load(m_frame,assets/"UI/hud_frame.png");}
namespace {
// Tọa độ theo hình trang trí 1408 x 190; HUD thật 960 x 128.
sf::Vector2f at(float x,float y){return {x*Config::WINDOW_WIDTH/1408.f,y*Config::HUD_TOP_HEIGHT/190.f};}
void meter(sf::RenderTarget& w,int value){
    const float amount=std::clamp(value,0,100)/10.f;
    for(int i=0;i<10;++i){
        float f=std::clamp(amount-i,0.f,1.f);if(f<=0)continue;
        const float x=370.f+i*35.f;
        sf::ConvexShape seg(4);seg.setPoint(0,at(x+5,143));seg.setPoint(1,at(x+5+29*f,143));seg.setPoint(2,at(x-1+29*f,158));seg.setPoint(3,at(x-1,158));seg.setFillColor(sf::Color(24,183,154));w.draw(seg);
        sf::ConvexShape shine(4);shine.setPoint(0,at(x+5,143));shine.setPoint(1,at(x+5+29*f,143));shine.setPoint(2,at(x+3+29*f,147));shine.setPoint(3,at(x+3,147));shine.setFillColor(sf::Color(135,255,223));w.draw(shine);
    }
}
}
void HUD::render(sf::RenderWindow& w,const GameStats& s,int energy,int ammo,int hp,bool bossStage,const CombatSystem& combat) const {
    using namespace ui;
    if(m_ready){
        image(w,m_frame,{0,0},{float(Config::WINDOW_WIDTH),Config::HUD_TOP_HEIGHT});
        text(w,m_font,bossStage?"TRẬN BOSS":"SINH TỒN",at(449,86),15,lime,true);
        text(w,m_font,std::to_string(s.lives)+" / 3",at(675,89),17,pale,true);
        text(w,m_font,std::to_string(s.apples)+(bossStage?"":" / 10"),at(874,89),17,pale,true);
        text(w,m_font,std::to_string(ammo)+" / 5",at(1063,89),17,pale,true);
        text(w,m_font,clockText(s.elapsed),at(1274,89),17,pale,true);
        meter(w,energy);text(w,m_font,std::to_string(energy)+"%",at(760,150),16,pale,true);
        if(!bossStage){text(w,m_font,"Ăn đủ 10 táo để gặp Boss  •  ESC: Tạm dừng",at(1063,151),13,pale,true);}
        else {
            text(w,m_font,"Boss HP",at(868,139),12,pale);
            bar(w,at(952,143),at(125,12),hp/100.f,sf::Color(228,88,76));
            text(w,m_font,std::to_string(hp)+"/100",at(1110,149),12,pale,true);
            const std::string status=combat.isAiming()?"SLOW 5%":combat.getCooldownRemaining()>0?"Hồi "+std::to_string(int(std::ceil(combat.getCooldownRemaining())))+"s":"Space: Ngắm";
            text(w,m_font,status,at(1204,150),12,combat.isAiming()?lime:muted,true);
        }
    }else{
        frame(w,{0,0},{960,Config::HUD_TOP_HEIGHT},bg);
        text(w,m_font,bossStage?"TRẬN BOSS":"SINH TỒN",{16,12},22,lime);
        text(w,m_font,"Mạng "+std::to_string(s.lives)+" / 3",{180,15});text(w,m_font,"Táo "+std::to_string(s.apples),{350,15});text(w,m_font,"Đạn "+std::to_string(ammo)+" / 5",{510,15});text(w,m_font,clockText(s.elapsed),{820,15});
        text(w,m_font,"Năng lượng [E]",{16,70});bar(w,{175,73},{220,18},energy/100.f,sf::Color(24,183,154));text(w,m_font,std::to_string(energy)+"%",{405,70});
        if(bossStage){text(w,m_font,"Boss HP "+std::to_string(hp)+"/100",{485,70});bar(w,{660,73},{190,18},hp/100.f,sf::Color(228,88,76));}else text(w,m_font,"Ăn đủ 10 táo để gặp Boss",{485,70});
    }
}
