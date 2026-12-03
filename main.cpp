#include "Core/Game.h"
#include <filesystem>
#include <iostream>
#include <string>
#ifndef GAME_ASSET_DIR
#define GAME_ASSET_DIR "Assets"
#endif
int main(int argc,char** argv){
    try {
        auto assets=std::filesystem::absolute(argv[0]).parent_path()/"Assets";
        if(!std::filesystem::exists(assets/"Textures/Snake/snake_head.png"))assets=GAME_ASSET_DIR;
        Game game(assets,argc>1&&std::string(argv[1])=="--boss-test");game.run();return 0;
    }catch(const std::exception& e){std::cerr<<"Snake Breaker: "<<e.what()<<'\n';return 1;}
}
