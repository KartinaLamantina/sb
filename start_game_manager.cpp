#include"start_game_manager.h"

namespace Game {

std::string StartGameManager::AddPlayerToSession(const std::string &player_name)
{
    return sessions_.AddSession(player_name);
}

}