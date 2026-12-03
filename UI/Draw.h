#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <algorithm>
#include <filesystem>
namespace ui {
inline const sf::Color pale{247,232,195}, lime{255,220,130}, muted{178,205,188}, panel{17,55,48}, accent{186,150,75}, bg{8,28,24};
inline void rect(sf::RenderTarget& target,sf::Vector2f pos,sf::Vector2f size,sf::Color color,sf::Color border=sf::Color::Transparent){
    sf::RectangleShape box(size);box.setPosition(pos);box.setFillColor(color);box.setOutlineColor(border);box.setOutlineThickness(-1.f);target.draw(box);
}
inline void frame(sf::RenderTarget& t,sf::Vector2f p,sf::Vector2f s,sf::Color fill=panel){
    rect(t,p,s,fill,accent);rect(t,p+sf::Vector2f{4,4},s-sf::Vector2f{8,8},sf::Color::Transparent,sf::Color(113,104,58));
}
inline void image(sf::RenderTarget& t,const sf::Texture& tex,sf::Vector2f p,sf::Vector2f s){
    sf::Sprite sprite(tex);const sf::Vector2f z(tex.getSize());sprite.setPosition(p);sprite.setScale({s.x/z.x,s.y/z.y});t.draw(sprite);
}
inline bool load(sf::Texture& tex,const std::filesystem::path& p){if(!tex.loadFromFile(p))return false;tex.setSmooth(true);return true;}
inline void text(sf::RenderTarget& target,const sf::Font& font,const std::string& value,sf::Vector2f pos,unsigned size=20,sf::Color color=pale,bool center=false){
    sf::Text label(font,sf::String::fromUtf8(value.begin(),value.end()),size);label.setFillColor(color);
    if(center){auto b=label.getLocalBounds();label.setOrigin({b.position.x+b.size.x/2,b.position.y+b.size.y/2});}
    label.setPosition(pos);target.draw(label);
}
inline void bar(sf::RenderTarget& target,sf::Vector2f pos,sf::Vector2f size,float ratio,sf::Color color){
    rect(target,pos,size,sf::Color(14,29,23));rect(target,pos,{size.x*std::clamp(ratio,0.f,1.f),size.y},color);
}
}
