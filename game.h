#pragma once

#include"manager.h"
#include"game_manager.h"
#include"start_game_manager.h"
#include "game_utility.h"

namespace Game {

class Game{
public:
    Game() = default;
private:
    Manager::SessionManager sessions_;
    StartGameManager start_game_manager_{sessions_};
    GameManager game_manager_{sessions_};
};

}//namespace Game