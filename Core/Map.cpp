#include "Map.h"
#include "SpawnRules.h"
#include "../UI/Draw.h"
#include <algorithm>
#include <cmath>
#include <cstdint>

Map::Map(unsigned seed):m_rng(seed){ reset(); }
void Map::reset(){
    m_walls.clear(); m_pending.reset(); m_timer=m_warning=0; m_spawning=true;
    for(int y=0;y<config::MAP_HEIGHT;++y) for(int x=0;x<config::MAP_WIDTH;++x)
        if(config::isBorderWall({x,y})) m_walls.emplace_back(sf::Vector2i{x,y},false);
}
bool Map::isInsideBounds(int col,int row) const {
    return col>=0 && row>=0 && col<config::MAP_WIDTH && row<config::MAP_HEIGHT;
}
bool Map::isBlocked(sf::Vector2i pos) const {
    return !isInsideBounds(pos.x,pos.y) || std::any_of(m_walls.begin(),m_walls.end(),[&](const Wall& w){return w.getGridPosition()==pos;});
}
bool Map::isDestructibleWall(int col,int row) const {
    return std::any_of(m_walls.begin(),m_walls.end(),[&](const Wall& w){return w.isDestructible() && w.getGridPosition()==sf::Vector2i{col,row};});
}
void Map::destroyWall(int col,int row){
    m_walls.erase(std::remove_if(m_walls.begin(),m_walls.end(),[&](const Wall& w){return w.isDestructible() && w.getGridPosition()==sf::Vector2i{col,row};}),m_walls.end());
}
sf::Vector2f Map::gridToWorldCenter(int col,int row) const {
    return config::gridToPixel({col,row})+sf::Vector2f{Config::TILE_SIZE/2,Config::TILE_SIZE/2};
}
std::vector<sf::Vector2i> Map::innerWalls() const {
    std::vector<sf::Vector2i> result; for(const auto& w:m_walls) if(w.isDestructible()) result.push_back(w.getGridPosition()); return result;
}
bool Map::canSpawn(sf::Vector2i pos,const std::vector<sf::Vector2i>& snake,const std::vector<sf::Vector2i>& items) const {
    if(!config::isInsideInnerMap(pos)||isBlocked(pos)) return false;
    if(std::find(snake.begin(),snake.end(),pos)!=snake.end()||std::find(items.begin(),items.end(),pos)!=items.end()) return false;
    return snake.empty()||std::max(std::abs(pos.x-snake.front().x),std::abs(pos.y-snake.front().y))>Config::WALL_SAFE_HEAD_DISTANCE;
}
void Map::update(float dt,int apples,const std::vector<sf::Vector2i>& snake,const std::vector<sf::Vector2i>& items){
    if(!m_spawning||dt<=0) return;
    if(innerWalls().size()>=Config::MAX_INNER_WALLS){m_pending.reset();m_timer=m_warning=0;return;}
    if(m_pending){
        m_warning+=dt;
        if(m_warning+0.0001f>=Config::WALL_SPAWN_WARNING_DURATION){
            if(canSpawn(*m_pending,snake,items)) m_walls.emplace_back(*m_pending,true);
            m_pending.reset();m_timer=m_warning=0;
        }
        return;
    }
    m_timer+=dt;
    if(m_timer+0.0001f<SpawnRules::computeWallSpawnInterval(apples)-Config::WALL_SPAWN_WARNING_DURATION) return;
    std::vector<sf::Vector2i> choices;
    for(int y=1;y<config::MAP_HEIGHT-1;++y) for(int x=1;x<config::MAP_WIDTH-1;++x) if(canSpawn({x,y},snake,items)) choices.push_back({x,y});
    if(choices.empty()){m_timer=0;return;}
    m_pending=choices[std::uniform_int_distribution<std::size_t>(0,choices.size()-1)(m_rng)];m_warning=0;
}
// Boss incoming: hủy cảnh báo đang chờ, giữ tất cả tường đã sinh.
void Map::stopSpawning(){m_spawning=false;m_pending.reset();m_timer=m_warning=0;}
void Map::loadTheme(const std::filesystem::path& assets){
    const auto path=assets/"Textures/World";
    m_orbitReady=ui::load(m_orbit,path/"orbit.png");
    m_textured=ui::load(m_floor,path/"floor.png") && ui::load(m_stone,path/"stone.png") && ui::load(m_brick,path/"brick.png");
}
void Map::render(sf::RenderWindow& window){
    sf::RectangleShape tile({Config::TILE_SIZE-1,Config::TILE_SIZE-1});
    for(int y=0;y<config::MAP_HEIGHT;++y) for(int x=0;x<config::MAP_WIDTH;++x){
        const auto p=config::gridToPixel({x,y});
        if(m_textured)ui::image(window,m_floor,p,{Config::TILE_SIZE,Config::TILE_SIZE});
        else {tile.setPosition(p);tile.setFillColor((x+y)%2==0?sf::Color(29,47,41):sf::Color(25,40,36));window.draw(tile);}
    }
    if(m_orbitReady){
        const float side=90.f, inset=Config::TILE_SIZE;
        const float right=Config::WINDOW_WIDTH-inset,bottom=Config::WINDOW_HEIGHT-inset;
        const float top=Config::HUD_TOP_HEIGHT+inset;
        const sf::Vector2f points[]={{inset,top},{right,top},{right,bottom},{inset,bottom}};
        for(int i=0;i<4;++i){sf::Sprite mark(m_orbit);const sf::Vector2f size(m_orbit.getSize());mark.setScale({side/size.x,side/size.y});mark.setPosition(points[i]);mark.setRotation(sf::degrees(90.f*i));window.draw(mark);}
    }
    for(auto& wall:m_walls){
        if(m_textured)ui::image(window,wall.isDestructible()?m_brick:m_stone,config::gridToPixel(wall.getGridPosition()),{Config::TILE_SIZE,Config::TILE_SIZE});
        else wall.render(window);
    }
    if(m_pending){tile.setPosition(config::gridToPixel(*m_pending));tile.setFillColor(sf::Color(255,175,38,static_cast<std::uint8_t>(90+65*std::sin(m_warning*25))));tile.setOutlineColor(sf::Color(255,200,80));tile.setOutlineThickness(-2);window.draw(tile);}
}
