#pragma once

#include "manager.h"

namespace Game {

class StartGameManager{
public:
    StartGameManager(Manager::SessionManager& sessions): sessions_(sessions){}
    std::string AddPlayerToSession(const std::string& player_name);

private:
    Manager::SessionManager& sessions_;
};

}//namespace Game
