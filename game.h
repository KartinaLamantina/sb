#pragma once

#include"manager.h"
#include"game_manager.h"
#include"start_game_manager.h"
#include "game_utility.h"

namespace Game {

//Запрос на добавление к новой игре

//Запрос на повторное получения токена в уже существующей игре

//Ход

//Запрос текущего статуса

//Запрос окончания игры

class Game{
public:
    Game() = default;

    game_utility::SessionStatusForPlayer GetStatusForPlayer(const std::string& token) const;
private:
    Manager::SessionManager sessions_;
    StartGameManager start_game_manager_{sessions_};
    GameManager game_manager_{sessions_};
};

}//namespace Game